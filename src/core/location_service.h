/*
 * Location Service - GPS Data Management
 * 
 * Provides high-level GPS location services with caching, validation,
 * and fallback handling for the bird tracker system.
 */

#ifndef LOCATION_SERVICE_H
#define LOCATION_SERVICE_H

#include <Arduino.h>
#include "../config/system_config.h"
#include "../drivers/gps_driver.h"

class LocationService {
public:
  LocationService();
  ~LocationService();
  
  // Initialization and configuration
  bool initialize(GPSDriver* gpsDriver);
  bool isInitialized() const { return initialized; }
  void shutdown();
  
  // Location operations
  bool getCurrentLocation(GPSData* location);
  bool getLastKnownLocation(GPSData* location);
  bool waitForValidLocation(uint32_t timeout_ms = 30000);
  
  // Location validation and quality
  bool isLocationValid(const GPSData* location);
  uint8_t getLocationQuality(const GPSData* location);
  float getLocationAccuracy(const GPSData* location);
  
  // Caching and history
  bool cacheLocation(const GPSData* location);
  bool getLocationHistory(GPSData* locations, uint16_t maxCount, uint16_t* actualCount);
  void clearLocationCache();
  
  // Configuration
  void setAccuracyThreshold(float threshold_meters);
  void setCacheSize(uint16_t size);
  void setUpdateInterval(uint32_t interval_ms);
  void enableDebugging(bool enable) { debugEnabled = enable; }
  
  // Status and diagnostics
  bool hasValidFix() const;
  uint32_t getLastUpdateTime() const { return lastUpdateTime; }
  uint32_t getTimeSinceLastFix() const;
  const char* getLastError() const { return lastError; }
  
  // Performance monitoring
  uint32_t getTotalLocationRequests() const { return totalRequests; }
  uint32_t getSuccessfulRequests() const { return successfulRequests; }
  float getLocationSuccessRate() const;

private:
  // Internal state
  bool initialized;
  bool debugEnabled;
  GPSDriver* gps;
  GPSData lastValidLocation;
  GPSData* locationCache;
  uint16_t cacheSize;
  uint16_t cacheIndex;
  uint16_t cachedLocations;
  uint32_t lastUpdateTime;
  uint32_t updateInterval;
  float accuracyThreshold;
  uint32_t totalRequests;
  uint32_t successfulRequests;
  char lastError[MAX_ERROR_MESSAGE];
  
  // Internal methods
  bool updateLocationFromGPS();
  bool validateLocationData(const GPSData* location);
  bool isLocationAccurate(const GPSData* location);
  bool isLocationRecent(const GPSData* location);
  void addToCache(const GPSData* location);
  void updateLocationStatistics(bool success);
  void setError(const char* error);
  
  // Location validation constants
  static const float DEFAULT_ACCURACY_THRESHOLD = 10.0;  // 10 meters
  static const uint32_t DEFAULT_UPDATE_INTERVAL = 5000;  // 5 seconds
  static const uint16_t DEFAULT_CACHE_SIZE = 10;         // 10 locations
  static const uint32_t LOCATION_TIMEOUT_MS = 30000;     // 30 seconds
  static const uint32_t MAX_LOCATION_AGE_MS = 60000;     // 1 minute
  static const float MIN_VALID_LATITUDE = -90.0;
  static const float MAX_VALID_LATITUDE = 90.0;
  static const float MIN_VALID_LONGITUDE = -180.0;
  static const float MAX_VALID_LONGITUDE = 180.0;
  static const float MAX_VALID_HDOP = 5.0;               // Good accuracy
  static const uint8_t MIN_SATELLITES = 4;               // Minimum for good fix
};

#endif // LOCATION_SERVICE_H