/*
 * GPS Driver - NEO-8M GPS Module Interface
 * 
 * Provides hardware abstraction for the NEO-8M GPS module.
 * Handles UART communication, NMEA parsing, and GPS data management.
 */

#ifndef GPS_DRIVER_H
#define GPS_DRIVER_H

#include <Arduino.h>
#include <HardwareSerial.h>
#include <TinyGPS++.h>
#include "../config/hardware_config.h"
#include "../config/system_config.h"

class GPSDriver {
public:
  GPSDriver();
  ~GPSDriver();
  
  // Initialization and configuration
  bool initialize();
  bool isInitialized() const { return initialized; }
  void shutdown();
  
  // GPS data operations
  bool updateGPSData();
  bool getCurrentLocation(GPSData* gpsData);
  bool waitForFix(uint32_t timeout_ms = GPS_TIMEOUT_MS);
  
  // GPS status and diagnostics
  bool hasValidFix() const;
  uint8_t getSatelliteCount() const;
  float getHDOP() const;
  uint32_t getLastUpdateTime() const { return lastUpdateTime; }
  const char* getLastError() const { return lastError; }
  
  // GPS configuration
  bool setBaudRate(uint32_t baudRate);
  bool setUpdateRate(uint16_t rate_ms);
  void enableDebugging(bool enable) { debugEnabled = enable; }
  
  // Performance monitoring
  uint32_t getTotalUpdates() const { return totalUpdates; }
  uint32_t getFailedUpdates() const { return failedUpdates; }
  float getAverageFixTime() const;

private:
  // Internal state
  bool initialized;
  bool debugEnabled;
  HardwareSerial* gpsSerial;
  TinyGPSPlus gps;
  GPSData lastValidLocation;
  uint32_t lastUpdateTime;
  uint32_t totalUpdates;
  uint32_t failedUpdates;
  uint32_t totalFixTime;
  char lastError[MAX_ERROR_MESSAGE];
  
  // Internal methods
  bool configureGPS();
  bool parseNMEAData();
  void updateLocationData(GPSData* gpsData);
  bool validateGPSData(const GPSData* gpsData);
  void updateStatistics(uint32_t fixTime, bool success);
  void setError(const char* error);
  
  // GPS communication
  static const uint32_t GPS_SERIAL_TIMEOUT = 1000;     // 1 second timeout
  static const uint8_t MAX_NMEA_RETRIES = 5;           // Maximum NMEA parsing retries
  static const float MIN_VALID_HDOP = 10.0;            // Maximum acceptable HDOP
  static const uint8_t MIN_SATELLITES = 4;             // Minimum satellites for valid fix
};

#endif // GPS_DRIVER_H