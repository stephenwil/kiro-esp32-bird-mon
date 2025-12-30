/*
 * Data Logger - Bird Detection Data Management
 * 
 * Handles logging of bird detection events to CSV files with timestamp and GPS data.
 * Manages file rotation, storage cleanup, and data persistence.
 */

#ifndef DATA_LOGGER_H
#define DATA_LOGGER_H

#include <Arduino.h>
#include "../config/system_config.h"
#include "../drivers/sd_driver.h"

class DataLogger {
public:
  DataLogger();
  ~DataLogger();
  
  // Initialization and configuration
  bool initialize(SDDriver* sdDriver);
  bool isInitialized() const { return initialized; }
  void shutdown();
  
  // Logging operations
  bool logDetection(const BirdDetection* detection);
  bool logError(const char* errorMessage);
  bool logSystemEvent(const char* eventMessage);
  
  // File management
  bool createDailyLogFile();
  bool rotateLogs();
  bool cleanupOldLogs(uint32_t maxAge_days);
  
  // Data retrieval
  bool getRecentDetections(BirdDetection* detections, uint16_t maxCount, uint16_t* actualCount);
  bool exportData(const char* exportPath, uint32_t startDate, uint32_t endDate);
  
  // Statistics and status
  uint32_t getTotalDetections() const { return totalDetections; }
  uint32_t getTodaysDetections() const { return todaysDetections; }
  uint64_t getLogFileSize() const;
  const char* getCurrentLogFile() const { return currentLogFile; }
  const char* getLastError() const { return lastError; }
  
  // Configuration
  void setMaxLogFileSize(uint64_t maxSize);
  void setMaxLogFiles(uint16_t maxFiles);
  void enableDebugging(bool enable) { debugEnabled = enable; }

private:
  // Internal state
  bool initialized;
  bool debugEnabled;
  SDDriver* sdCard;
  char currentLogFile[64];
  char currentErrorLog[64];
  uint32_t currentDate;
  uint32_t totalDetections;
  uint32_t todaysDetections;
  uint64_t maxLogFileSize;
  uint16_t maxLogFiles;
  char lastError[MAX_ERROR_MESSAGE];
  
  // Internal methods
  bool setupLogFiles();
  bool writeLogHeader(const char* filename);
  bool appendToLog(const char* filename, const char* logEntry);
  bool formatDetectionEntry(const BirdDetection* detection, char* entry, size_t entrySize);
  bool formatErrorEntry(const char* errorMessage, char* entry, size_t entrySize);
  bool formatSystemEntry(const char* eventMessage, char* entry, size_t entrySize);
  bool checkLogRotation();
  void updateDailyStats();
  void setError(const char* error);
  
  // File naming and path management
  void generateLogFileName(char* filename, size_t filenameSize, uint32_t date);
  void generateErrorLogFileName(char* filename, size_t filenameSize, uint32_t date);
  uint32_t getCurrentDate();
  bool isNewDay();
  
  // CSV formatting
  static const char* CSV_HEADER;
  static const char* ERROR_LOG_HEADER;
  static const uint64_t DEFAULT_MAX_LOG_SIZE = 10 * 1024 * 1024; // 10MB
  static const uint16_t DEFAULT_MAX_LOG_FILES = 30;              // 30 days
  static const size_t MAX_LOG_ENTRY_SIZE = 256;
};

#endif // DATA_LOGGER_H