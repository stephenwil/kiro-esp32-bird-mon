/*
 * GPS Driver Implementation
 */

#include "gps_driver.h"

GPSDriver::GPSDriver() 
  : initialized(false)
  , debugEnabled(false)
  , gpsSerial(nullptr)
  , lastUpdateTime(0)
  , totalUpdates(0)
  , failedUpdates(0)
  , totalFixTime(0) {
  memset(&lastValidLocation, 0, sizeof(lastValidLocation));
  memset(lastError, 0, sizeof(lastError));
}

GPSDriver::~GPSDriver() {
  shutdown();
}

bool GPSDriver::initialize() {
  if (initialized) {
    return true;
  }
  
  Serial.println("Initializing GPS driver...");
  
  // Initialize hardware serial for GPS communication
  gpsSerial = &Serial2;
  gpsSerial->begin(GPS_BAUD_RATE, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
  
  if (!gpsSerial) {
    setError("Failed to initialize GPS serial communication");
    return false;
  }
  
  // Configure GPS module
  if (!configureGPS()) {
    setError("GPS configuration failed");
    return false;
  }
  
  // Wait for initial GPS data
  delay(1000);
  
  initialized = true;
  Serial.println("GPS driver initialized successfully");
  return true;
}

bool GPSDriver::configureGPS() {
  if (!gpsSerial) {
    return false;
  }
  
  // Send configuration commands to GPS module
  // Set update rate to 1Hz
  gpsSerial->println("$PMTK220,1000*1F");
  delay(100);
  
  // Set NMEA output to include GGA, RMC, and GSA sentences
  gpsSerial->println("$PMTK314,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0*28");
  delay(100);
  
  // Enable SBAS (Satellite Based Augmentation System)
  gpsSerial->println("$PMTK313,1*2E");
  delay(100);
  
  return true;
}

void GPSDriver::shutdown() {
  if (initialized && gpsSerial) {
    gpsSerial->end();
    initialized = false;
    Serial.println("GPS driver shutdown");
  }
}

bool GPSDriver::updateGPSData() {
  if (!initialized) {
    setError("GPS not initialized");
    return false;
  }
  
  uint32_t startTime = millis();
  bool dataReceived = false;
  
  // Read available GPS data
  while (gpsSerial->available() > 0) {
    char c = gpsSerial->read();
    
    if (debugEnabled) {
      Serial.print(c);
    }
    
    if (gps.encode(c)) {
      dataReceived = true;
    }
  }
  
  if (dataReceived && gps.location.isValid()) {
    GPSData newData;
    updateLocationData(&newData);
    
    if (validateGPSData(&newData)) {
      lastValidLocation = newData;
      lastUpdateTime = millis();
      updateStatistics(millis() - startTime, true);
      return true;
    }
  }
  
  updateStatistics(millis() - startTime, false);
  return false;
}

bool GPSDriver::getCurrentLocation(GPSData* gpsData) {
  if (!gpsData) {
    setError("Invalid GPS data pointer");
    return false;
  }
  
  // Try to get fresh GPS data
  updateGPSData();
  
  // Return last valid location if available
  if (lastValidLocation.valid) {
    *gpsData = lastValidLocation;
    return true;
  }
  
  // No valid GPS data available
  memset(gpsData, 0, sizeof(GPSData));
  gpsData->valid = false;
  setError("No valid GPS fix available");
  return false;
}

bool GPSDriver::waitForFix(uint32_t timeout_ms) {
  if (!initialized) {
    return false;
  }
  
  uint32_t startTime = millis();
  
  while (millis() - startTime < timeout_ms) {
    if (updateGPSData() && hasValidFix()) {
      return true;
    }
    delay(100);
  }
  
  setError("GPS fix timeout");
  return false;
}

void GPSDriver::updateLocationData(GPSData* gpsData) {
  if (!gpsData || !gps.location.isValid()) {
    return;
  }
  
  gpsData->latitude = gps.location.lat();
  gpsData->longitude = gps.location.lng();
  gpsData->altitude = gps.altitude.isValid() ? gps.altitude.meters() : 0.0;
  gpsData->satellites = gps.satellites.isValid() ? gps.satellites.value() : 0;
  gpsData->hdop = gps.hdop.isValid() ? gps.hdop.hdop() : 99.99;
  gpsData->timestamp = millis();
  gpsData->last_update = millis();
  
  // Determine fix quality based on satellites and HDOP
  if (gpsData->satellites >= MIN_SATELLITES && gpsData->hdop <= MIN_VALID_HDOP) {
    gpsData->fix_quality = 1; // Standard GPS fix
    gpsData->valid = true;
  } else {
    gpsData->fix_quality = 0; // No fix or poor quality
    gpsData->valid = false;
  }
}

bool GPSDriver::validateGPSData(const GPSData* gpsData) {
  if (!gpsData) return false;
  
  // Check latitude range
  if (gpsData->latitude < -90.0 || gpsData->latitude > 90.0) {
    return false;
  }
  
  // Check longitude range
  if (gpsData->longitude < -180.0 || gpsData->longitude > 180.0) {
    return false;
  }
  
  // Check minimum satellite count
  if (gpsData->satellites < MIN_SATELLITES) {
    return false;
  }
  
  // Check HDOP (Horizontal Dilution of Precision)
  if (gpsData->hdop > MIN_VALID_HDOP) {
    return false;
  }
  
  return true;
}

bool GPSDriver::hasValidFix() const {
  return initialized && lastValidLocation.valid && 
         (millis() - lastUpdateTime < GPS_UPDATE_RATE * 5); // Data not older than 5 update cycles
}

uint8_t GPSDriver::getSatelliteCount() const {
  return gps.satellites.isValid() ? gps.satellites.value() : 0;
}

float GPSDriver::getHDOP() const {
  return gps.hdop.isValid() ? gps.hdop.hdop() : 99.99;
}

void GPSDriver::updateStatistics(uint32_t fixTime, bool success) {
  totalUpdates++;
  if (success) {
    totalFixTime += fixTime;
  } else {
    failedUpdates++;
  }
}

float GPSDriver::getAverageFixTime() const {
  uint32_t successfulUpdates = totalUpdates - failedUpdates;
  if (successfulUpdates == 0) return 0.0;
  return (float)totalFixTime / successfulUpdates;
}

void GPSDriver::setError(const char* error) {
  strncpy(lastError, error, sizeof(lastError) - 1);
  lastError[sizeof(lastError) - 1] = '\0';
  if (debugEnabled) {
    Serial.print("GPS Error: ");
    Serial.println(error);
  }
}

bool GPSDriver::setBaudRate(uint32_t baudRate) {
  if (!initialized || !gpsSerial) {
    return false;
  }
  
  gpsSerial->end();
  delay(100);
  gpsSerial->begin(baudRate, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
  delay(100);
  
  return true;
}

bool GPSDriver::setUpdateRate(uint16_t rate_ms) {
  if (!initialized || !gpsSerial) {
    return false;
  }
  
  // Send PMTK command to set update rate
  char command[32];
  snprintf(command, sizeof(command), "$PMTK220,%d*", rate_ms);
  
  // Calculate checksum
  uint8_t checksum = 0;
  for (int i = 1; i < strlen(command) - 1; i++) {
    checksum ^= command[i];
  }
  
  // Send complete command with checksum
  gpsSerial->printf("%s%02X\r\n", command, checksum);
  
  return true;
}