/*
 * Data Logger Implementation
 */

#include "data_logger.h"

// CSV headers
const char* DataLogger::CSV_HEADER = "timestamp,species,confidence,latitude,longitude,image_filename,gps_available,battery_voltage,detection_quality,processing_time_ms\n";
const char* DataLogger::ERROR_LOG_HEADER = "timestamp,level,message\n";

DataLogger::DataLogger() 
  : initialized(false)
  , debugEnabled(false)
  , sdCard(nullptr)
  , currentDate(0)
  , totalDetections(0)
  , todaysDetections(0)
  , maxLogFileSize(DEFAULT_MAX_LOG_SIZE)
  , maxLogFiles(DEFAULT_MAX_LOG_FILES) {
  memset(currentLogFile, 0, sizeof(currentLogFile));
  memset(currentErrorLog, 0, sizeof(currentErrorLog));
  memset(lastError, 0, sizeof(lastError));
}

DataLogger::~DataLogger() {
  shutdown();
}

bool DataLogger::initialize(SDDriver* sdDriver) {
  if (initialized || !sdDriver) {
    setError("Invalid SD driver or already initialized");
    return false;
  }
  
  Serial.println("Initializing data logger...");
  
  sdCard = sdDriver;
  
  if (!sdCard->isInitialized()) {
    setError("SD card not initialized");
    return false;
  }
  
  // Setup log files
  if (!setupLogFiles()) {
    setError("Log file setup failed");
    return false;
  }
  
  initialized = true;
  Serial.printf("Data logger initialized: %s\n", currentLogFile);
  return true;
}

bool DataLogger::setupLogFiles() {
  currentDate = getCurrentDate();
  
  // Generate log file names
  generateLogFileName(currentLogFile, sizeof(currentLogFile), currentDate);
  generateErrorLogFileName(currentErrorLog, sizeof(currentErrorLog), currentDate);
  
  // Create log files if they don't exist
  if (!sdCard->fileExists(currentLogFile)) {
    if (!writeLogHeader(currentLogFile)) {
      return false;
    }
  }
  
  if (!sdCard->fileExists(currentErrorLog)) {
    if (!writeLogHeader(currentErrorLog)) {
      return false;
    }
  }
  
  // Reset daily statistics
  todaysDetections = 0;
  
  return true;
}

void DataLogger::shutdown() {
  if (initialized) {
    // Log shutdown event
    logSystemEvent("Data logger shutdown");
    
    initialized = false;
    sdCard = nullptr;
    Serial.println("Data logger shutdown");
  }
}

bool DataLogger::logDetection(const BirdDetection* detection) {
  if (!initialized || !detection) {
    setError("Invalid detection data or logger not initialized");
    return false;
  }
  
  // Check for log rotation
  if (!checkLogRotation()) {
    setError("Log rotation failed");
    return false;
  }
  
  // Format detection entry
  char logEntry[MAX_LOG_ENTRY_SIZE];
  if (!formatDetectionEntry(detection, logEntry, sizeof(logEntry))) {
    setError("Failed to format detection entry");
    return false;
  }
  
  // Append to log file
  if (!appendToLog(currentLogFile, logEntry)) {
    setError("Failed to write detection to log");
    return false;
  }
  
  // Update statistics
  totalDetections++;
  todaysDetections++;
  
  if (debugEnabled) {
    Serial.printf("Logged detection: %s (confidence: %d%%)\n", 
                  detection->species, detection->confidence);
  }
  
  return true;
}

bool DataLogger::logError(const char* errorMessage) {
  if (!initialized || !errorMessage) {
    return false;
  }
  
  char logEntry[MAX_LOG_ENTRY_SIZE];
  if (!formatErrorEntry(errorMessage, logEntry, sizeof(logEntry))) {
    return false;
  }
  
  return appendToLog(currentErrorLog, logEntry);
}

bool DataLogger::logSystemEvent(const char* eventMessage) {
  if (!initialized || !eventMessage) {
    return false;
  }
  
  char logEntry[MAX_LOG_ENTRY_SIZE];
  if (!formatSystemEntry(eventMessage, logEntry, sizeof(logEntry))) {
    return false;
  }
  
  return appendToLog(currentErrorLog, logEntry);
}

bool DataLogger::formatDetectionEntry(const BirdDetection* detection, char* entry, size_t entrySize) {
  if (!detection || !entry) {
    return false;
  }
  
  // Format: timestamp,species,confidence,latitude,longitude,image_filename,gps_available,battery_voltage,detection_quality,processing_time_ms
  int written = snprintf(entry, entrySize,
    "%lu,%s,%d,%.6f,%.6f,%s,%d,%d,%d,%d\n",
    detection->timestamp,
    detection->species,
    detection->confidence,
    detection->latitude,
    detection->longitude,
    detection->image_filename,
    detection->gps_available,
    detection->battery_voltage,
    detection->detection_quality,
    detection->processing_time_ms
  );
  
  return (written > 0 && written < (int)entrySize);
}

bool DataLogger::formatErrorEntry(const char* errorMessage, char* entry, size_t entrySize) {
  if (!errorMessage || !entry) {
    return false;
  }
  
  uint32_t timestamp = millis();
  int written = snprintf(entry, entrySize, "%lu,ERROR,%s\n", timestamp, errorMessage);
  
  return (written > 0 && written < (int)entrySize);
}

bool DataLogger::formatSystemEntry(const char* eventMessage, char* entry, size_t entrySize) {
  if (!eventMessage || !entry) {
    return false;
  }
  
  uint32_t timestamp = millis();
  int written = snprintf(entry, entrySize, "%lu,INFO,%s\n", timestamp, eventMessage);
  
  return (written > 0 && written < (int)entrySize);
}

bool DataLogger::writeLogHeader(const char* filename) {
  if (!filename) {
    return false;
  }
  
  const char* header;
  if (strstr(filename, "error") != nullptr) {
    header = ERROR_LOG_HEADER;
  } else {
    header = CSV_HEADER;
  }
  
  return sdCard->appendFile(filename, header);
}

bool DataLogger::appendToLog(const char* filename, const char* logEntry) {
  if (!filename || !logEntry) {
    return false;
  }
  
  return sdCard->appendFile(filename, logEntry);
}

bool DataLogger::checkLogRotation() {
  // Check if it's a new day
  if (isNewDay()) {
    Serial.println("New day detected, rotating logs...");
    
    // Create new log files for the new day
    if (!setupLogFiles()) {
      return false;
    }
    
    // Log the rotation event
    logSystemEvent("Log files rotated for new day");
  }
  
  // Check file size limits
  uint64_t currentSize = getLogFileSize();
  if (currentSize > maxLogFileSize) {
    Serial.println("Log file size limit reached, rotating...");
    
    // For simplicity, just create a new file with timestamp suffix
    char rotatedFile[80];
    snprintf(rotatedFile, sizeof(rotatedFile), "%s.%lu", currentLogFile, millis());
    
    // In a full implementation, you would rename the current file
    // and create a new one. For now, just continue with current file.
    logSystemEvent("Log file size limit reached");
  }
  
  return true;
}

uint32_t DataLogger::getCurrentDate() {
  // Simplified date calculation (days since epoch)
  // In real implementation, this would use RTC or GPS time
  return millis() / (24 * 60 * 60 * 1000);
}

bool DataLogger::isNewDay() {
  uint32_t today = getCurrentDate();
  if (today != currentDate) {
    currentDate = today;
    return true;
  }
  return false;
}

void DataLogger::generateLogFileName(char* filename, size_t filenameSize, uint32_t date) {
  snprintf(filename, filenameSize, "/logs/%s%08lu.csv", LOG_FILE_PREFIX, date);
}

void DataLogger::generateErrorLogFileName(char* filename, size_t filenameSize, uint32_t date) {
  snprintf(filename, filenameSize, "/logs/error_log_%08lu.txt", date);
}

uint64_t DataLogger::getLogFileSize() const {
  if (!initialized || !sdCard) {
    return 0;
  }
  
  // Simplified - would need to implement file size checking in SD driver
  return 0; // Placeholder
}

bool DataLogger::cleanupOldLogs(uint32_t maxAge_days) {
  if (!initialized) {
    return false;
  }
  
  Serial.printf("Cleaning up logs older than %d days...\n", maxAge_days);
  
  // Use SD card cleanup function
  bool success = sdCard->cleanupOldFiles("/logs", maxAge_days);
  
  if (success) {
    logSystemEvent("Old log files cleaned up");
  }
  
  return success;
}

void DataLogger::setMaxLogFileSize(uint64_t maxSize) {
  maxLogFileSize = maxSize;
  if (debugEnabled) {
    Serial.printf("Max log file size set to: %llu bytes\n", maxSize);
  }
}

void DataLogger::setMaxLogFiles(uint16_t maxFiles) {
  maxLogFiles = maxFiles;
  if (debugEnabled) {
    Serial.printf("Max log files set to: %d\n", maxFiles);
  }
}

void DataLogger::setError(const char* error) {
  strncpy(lastError, error, sizeof(lastError) - 1);
  lastError[sizeof(lastError) - 1] = '\0';
  Serial.print("Data Logger Error: ");
  Serial.println(error);
}