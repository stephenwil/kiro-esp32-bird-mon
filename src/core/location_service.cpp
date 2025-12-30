/*
 * Location Service Implementation
 */

#include "location_service.h"

LocationService::LocationService() 
  : initialized(false)
  , debugEnabled(false)
  , gps(nullptr)
  , locationCache(nullptr)
  , cacheSize(DEFAULT_CACHE_SIZE)
  , cacheIndex(0)
  , cachedLocations(0)
  , lastUpdateTime(0)
  , updateInterval(DEFAULT_UPDATE_INTERVAL)
  , accuracyThreshold(DEFAULT_ACCURACY_THRESHOLD)
  , totalRequests(0)
  , successfulRequests(0) {
  memset(&lastValidLocation, 0, sizeof(lastValidLocation));
  memset(lastError, 0, sizeof(lastError));
}

LocationService::~LocationService() {
  shutdown();
}

bool LocationService::initialize(GPSDriver* gpsDriver) {
  if (initialized || !gpsDriver) {
    setError("Invalid GPS driver or already initialized");
    return false;
  }
  
  Serial.println("Initializing location service...");
  
  gps = gpsDriver;
  
  if (!gps->isInitialized()) {
    setError("GPS driver not initialized");
    return false;
  }
  
  // Allocate location cache
  locationCache = (GPSData*)malloc(cacheSize * sizeof(GPSData));
  if (!locationCache) {
    setError("Failed to allocate location cache");
    return false;
  }
  
  // Initialize cache
  memset(locationCache, 0, cacheSize * sizeof(GPSData));
  cacheIndex = 0;
  cachedLocations = 0;
  
  // Initialize last valid location
  lastValidLocation.valid = false;
  lastUpdateTime = millis();
  
  initialized = true;
  Serial.println("Location service initialized successfully");
  return true;
}

void LocationService::shutdown() {
  if (initialized) {
    if (locationCache) {
      free(locationCache);
      locationCache = nullptr;
    }
    
    initialized = false;
    gps = nullptr;
    Serial.println("Location service shutdown");
  }
}

bool LocationService::getCurrentLocation(GPSData* location) {
  if (!initialized || !location) {
    setError("Location service not initialized or invalid location pointer");
    return false;
  }
  
  totalRequests++;
  
  // Try to get fresh GPS data
  if (updateLocationFromGPS()) {
    *location = lastValidLocation;
    updateLocationStatistics(true);
    return true;
  }
  
  // Fall back to cached location if available and recent
  if (lastValidLocation.valid && isLocationRecent(&lastValidLocation)) {
    *location = lastValidLocation;
    
    if (debugEnabled) {
      Serial.println("Using cached location (GPS unavailable)");
    }
    
    updateLocationStatistics(true);
    return true;
  }
  
  // No valid location available
  memset(location, 0, sizeof(GPSData));
  location->valid = false;
  setError("No valid GPS location available");
  updateLocationStatistics(false);
  
  return false;
}

bool LocationService::getLastKnownLocation(GPSData* location) {
  if (!initialized || !location) {
    return false;
  }
  
  if (lastValidLocation.valid) {
    *location = lastValidLocation;
    return true;
  }
  
  // Check cache for last known location
  if (cachedLocations > 0) {
    uint16_t lastIndex = (cacheIndex - 1 + cacheSize) % cacheSize;
    *location = locationCache[lastIndex];
    return location->valid;
  }
  
  return false;
}

bool LocationService::updateLocationFromGPS() {
  if (!gps) {
    return false;
  }
  
  GPSData newLocation;
  if (!gps->getCurrentLocation(&newLocation)) {
    return false;
  }
  
  // Validate the new location
  if (!validateLocationData(&newLocation)) {
    if (debugEnabled) {
      Serial.println("GPS location failed validation");
    }
    return false;
  }
  
  // Check accuracy
  if (!isLocationAccurate(&newLocation)) {
    if (debugEnabled) {
      Serial.printf("GPS accuracy insufficient: HDOP=%.2f\n", newLocation.hdop);
    }
    return false;
  }
  
  // Update last valid location
  lastValidLocation = newLocation;
  lastUpdateTime = millis();
  
  // Add to cache
  addToCache(&newLocation);
  
  if (debugEnabled) {
    Serial.printf("Location updated: %.6f, %.6f (accuracy: %.1fm, satellites: %d)\n",
                  newLocation.latitude, newLocation.longitude,
                  getLocationAccuracy(&newLocation), newLocation.satellites);
  }
  
  return true;
}

bool LocationService::validateLocationData(const GPSData* location) {
  if (!location) {
    return false;
  }
  
  // Check if location is marked as valid
  if (!location->valid) {
    return false;
  }
  
  // Check latitude range
  if (location->latitude < MIN_VALID_LATITUDE || location->latitude > MAX_VALID_LATITUDE) {
    return false;
  }
  
  // Check longitude range
  if (location->longitude < MIN_VALID_LONGITUDE || location->longitude > MAX_VALID_LONGITUDE) {
    return false;
  }
  
  // Check minimum satellite count
  if (location->satellites < MIN_SATELLITES) {
    return false;
  }
  
  // Check HDOP (Horizontal Dilution of Precision)
  if (location->hdop > MAX_VALID_HDOP) {
    return false;
  }
  
  return true;
}

bool LocationService::isLocationAccurate(const GPSData* location) {
  if (!location) {
    return false;
  }
  
  float accuracy = getLocationAccuracy(location);
  return accuracy <= accuracyThreshold;
}

bool LocationService::isLocationRecent(const GPSData* location) {
  if (!location) {
    return false;
  }
  
  uint32_t age = millis() - location->last_update;
  return age <= MAX_LOCATION_AGE_MS;
}

float LocationService::getLocationAccuracy(const GPSData* location) {
  if (!location) {
    return 999.0; // Very poor accuracy
  }
  
  // Estimate accuracy based on HDOP and satellite count
  // This is a simplified calculation
  float baseAccuracy = location->hdop * 2.0; // Rough conversion from HDOP to meters
  
  // Adjust based on satellite count
  if (location->satellites >= 8) {
    baseAccuracy *= 0.8; // Better accuracy with more satellites
  } else if (location->satellites < 6) {
    baseAccuracy *= 1.5; // Worse accuracy with fewer satellites
  }
  
  return baseAccuracy;
}

uint8_t LocationService::getLocationQuality(const GPSData* location) {
  if (!location || !location->valid) {
    return 0; // No quality
  }
  
  uint8_t quality = 0;
  
  // Satellite count factor (0-40 points)
  if (location->satellites >= 8) {
    quality += 40;
  } else if (location->satellites >= 6) {
    quality += 30;
  } else if (location->satellites >= 4) {
    quality += 20;
  } else {
    quality += 10;
  }
  
  // HDOP factor (0-40 points)
  if (location->hdop <= 1.0) {
    quality += 40;
  } else if (location->hdop <= 2.0) {
    quality += 30;
  } else if (location->hdop <= 5.0) {
    quality += 20;
  } else {
    quality += 10;
  }
  
  // Age factor (0-20 points)
  uint32_t age = millis() - location->last_update;
  if (age <= 5000) {        // Less than 5 seconds
    quality += 20;
  } else if (age <= 15000) { // Less than 15 seconds
    quality += 15;
  } else if (age <= 30000) { // Less than 30 seconds
    quality += 10;
  } else {
    quality += 5;
  }
  
  return quality; // 0-100 scale
}

void LocationService::addToCache(const GPSData* location) {
  if (!location || !locationCache) {
    return;
  }
  
  locationCache[cacheIndex] = *location;
  cacheIndex = (cacheIndex + 1) % cacheSize;
  
  if (cachedLocations < cacheSize) {
    cachedLocations++;
  }
}

bool LocationService::waitForValidLocation(uint32_t timeout_ms) {
  if (!initialized) {
    return false;
  }
  
  uint32_t startTime = millis();
  
  while (millis() - startTime < timeout_ms) {
    GPSData location;
    if (getCurrentLocation(&location)) {
      return true;
    }
    
    delay(1000); // Wait 1 second between attempts
  }
  
  setError("Timeout waiting for valid GPS location");
  return false;
}

bool LocationService::hasValidFix() const {
  return initialized && lastValidLocation.valid && 
         isLocationRecent(&lastValidLocation);
}

uint32_t LocationService::getTimeSinceLastFix() const {
  if (!lastValidLocation.valid) {
    return UINT32_MAX; // No fix ever
  }
  
  return millis() - lastValidLocation.last_update;
}

float LocationService::getLocationSuccessRate() const {
  if (totalRequests == 0) return 0.0;
  return ((float)successfulRequests / totalRequests) * 100.0;
}

void LocationService::updateLocationStatistics(bool success) {
  if (success) {
    successfulRequests++;
  }
}

void LocationService::setAccuracyThreshold(float threshold_meters) {
  accuracyThreshold = threshold_meters;
  if (debugEnabled) {
    Serial.printf("Location accuracy threshold set to: %.1f meters\n", threshold_meters);
  }
}

void LocationService::setCacheSize(uint16_t size) {
  if (size > 0 && size <= 100) { // Reasonable limits
    cacheSize = size;
    // Note: Would need to reallocate cache in full implementation
  }
}

void LocationService::setUpdateInterval(uint32_t interval_ms) {
  updateInterval = interval_ms;
}

void LocationService::clearLocationCache() {
  if (locationCache) {
    memset(locationCache, 0, cacheSize * sizeof(GPSData));
    cacheIndex = 0;
    cachedLocations = 0;
  }
}

void LocationService::setError(const char* error) {
  strncpy(lastError, error, sizeof(lastError) - 1);
  lastError[sizeof(lastError) - 1] = '\0';
  if (debugEnabled) {
    Serial.print("Location Service Error: ");
    Serial.println(error);
  }
}