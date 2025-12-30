/*
 * SD Card Driver Implementation
 */

#include "sd_driver.h"

SDDriver::SDDriver() 
  : initialized(false)
  , cardPresent(false)
  , cardSize(0)
  , totalWrites(0)
  , failedWrites(0)
  , totalReads(0)
  , failedReads(0) {
  memset(cardType, 0, sizeof(cardType));
  memset(lastError, 0, sizeof(lastError));
}

SDDriver::~SDDriver() {
  shutdown();
}

bool SDDriver::initialize() {
  if (initialized) {
    return true;
  }
  
  Serial.println("Initializing SD card driver...");
  
  // Detect and mount SD card
  if (!detectCard()) {
    setError("SD card detection failed");
    return false;
  }
  
  if (!mountFileSystem()) {
    setError("SD card mount failed");
    return false;
  }
  
  // Create required directories
  if (!createDirectory("/images")) {
    Serial.println("Warning: Could not create images directory");
  }
  
  if (!createDirectory("/logs")) {
    Serial.println("Warning: Could not create logs directory");
  }
  
  initialized = true;
  cardPresent = true;
  
  Serial.printf("SD card initialized: %s, Size: %.2f GB\n", 
                cardType, (float)cardSize / (1024 * 1024 * 1024));
  return true;
}

bool SDDriver::detectCard() {
  // Initialize SD_MMC with 1-bit mode for better compatibility
  if (!SD_MMC.begin("/sdcard", true)) {
    return false;
  }
  
  // Get card information
  cardSize = SD_MMC.cardSize();
  
  uint8_t cardTypeValue = SD_MMC.cardType();
  switch (cardTypeValue) {
    case CARD_NONE:
      strcpy(cardType, "No Card");
      return false;
    case CARD_MMC:
      strcpy(cardType, "MMC");
      break;
    case CARD_SD:
      strcpy(cardType, "SDSC");
      break;
    case CARD_SDHC:
      strcpy(cardType, "SDHC");
      break;
    default:
      strcpy(cardType, "Unknown");
      break;
  }
  
  return cardSize > 0;
}

bool SDDriver::mountFileSystem() {
  // File system is already mounted by SD_MMC.begin()
  // Just verify it's working by checking root directory
  File root = SD_MMC.open("/");
  if (!root) {
    return false;
  }
  
  if (!root.isDirectory()) {
    root.close();
    return false;
  }
  
  root.close();
  return true;
}

void SDDriver::shutdown() {
  if (initialized) {
    SD_MMC.end();
    initialized = false;
    cardPresent = false;
    Serial.println("SD card driver shutdown");
  }
}

bool SDDriver::writeFile(const char* path, const uint8_t* data, size_t length) {
  if (!initialized || !validatePath(path) || !data || length == 0) {
    setError("Invalid parameters for file write");
    updateStatistics(true, false);
    return false;
  }
  
  if (length > MAX_FILE_SIZE) {
    setError("File size exceeds maximum limit");
    updateStatistics(true, false);
    return false;
  }
  
  File file = SD_MMC.open(path, FILE_WRITE);
  if (!file) {
    setError("Failed to open file for writing");
    updateStatistics(true, false);
    return false;
  }
  
  size_t written = file.write(data, length);
  file.close();
  
  bool success = (written == length);
  updateStatistics(true, success);
  
  if (!success) {
    setError("Failed to write complete data to file");
  }
  
  return success;
}

bool SDDriver::appendFile(const char* path, const char* data) {
  if (!initialized || !validatePath(path) || !data) {
    setError("Invalid parameters for file append");
    updateStatistics(true, false);
    return false;
  }
  
  File file = SD_MMC.open(path, FILE_APPEND);
  if (!file) {
    setError("Failed to open file for appending");
    updateStatistics(true, false);
    return false;
  }
  
  size_t written = file.print(data);
  file.close();
  
  bool success = (written > 0);
  updateStatistics(true, success);
  
  if (!success) {
    setError("Failed to append data to file");
  }
  
  return success;
}

bool SDDriver::readFile(const char* path, uint8_t* buffer, size_t* length) {
  if (!initialized || !validatePath(path) || !buffer || !length) {
    setError("Invalid parameters for file read");
    updateStatistics(false, false);
    return false;
  }
  
  File file = SD_MMC.open(path, FILE_READ);
  if (!file) {
    setError("Failed to open file for reading");
    updateStatistics(false, false);
    return false;
  }
  
  size_t fileSize = file.size();
  if (fileSize > *length) {
    file.close();
    setError("Buffer too small for file");
    updateStatistics(false, false);
    return false;
  }
  
  size_t bytesRead = file.readBytes((char*)buffer, fileSize);
  file.close();
  
  *length = bytesRead;
  bool success = (bytesRead == fileSize);
  updateStatistics(false, success);
  
  if (!success) {
    setError("Failed to read complete file");
  }
  
  return success;
}

bool SDDriver::deleteFile(const char* path) {
  if (!initialized || !validatePath(path)) {
    setError("Invalid path for file deletion");
    return false;
  }
  
  if (!SD_MMC.remove(path)) {
    setError("Failed to delete file");
    return false;
  }
  
  return true;
}

bool SDDriver::fileExists(const char* path) {
  if (!initialized || !validatePath(path)) {
    return false;
  }
  
  File file = SD_MMC.open(path, FILE_READ);
  if (file) {
    file.close();
    return true;
  }
  
  return false;
}

bool SDDriver::createDirectory(const char* path) {
  if (!initialized || !validatePath(path)) {
    setError("Invalid path for directory creation");
    return false;
  }
  
  if (!SD_MMC.mkdir(path)) {
    // Check if directory already exists
    File dir = SD_MMC.open(path);
    if (dir && dir.isDirectory()) {
      dir.close();
      return true; // Directory already exists
    }
    setError("Failed to create directory");
    return false;
  }
  
  return true;
}

bool SDDriver::removeDirectory(const char* path) {
  if (!initialized || !validatePath(path)) {
    setError("Invalid path for directory removal");
    return false;
  }
  
  if (!SD_MMC.rmdir(path)) {
    setError("Failed to remove directory");
    return false;
  }
  
  return true;
}

uint64_t SDDriver::getTotalSpace() {
  if (!initialized) return 0;
  return cardSize;
}

uint64_t SDDriver::getUsedSpace() {
  if (!initialized) return 0;
  return cardSize - SD_MMC.usedBytes();
}

uint64_t SDDriver::getFreeSpace() {
  if (!initialized) return 0;
  return cardSize - SD_MMC.usedBytes();
}

float SDDriver::getUsagePercentage() {
  if (!initialized || cardSize == 0) return 0.0;
  return ((float)getUsedSpace() / cardSize) * 100.0;
}

bool SDDriver::isCardPresent() {
  return initialized && cardPresent;
}

bool SDDriver::isCardWritable() {
  if (!isCardPresent()) return false;
  
  // Try to create a test file
  const char* testFile = "/test_write.tmp";
  File file = SD_MMC.open(testFile, FILE_WRITE);
  if (!file) return false;
  
  file.print("test");
  file.close();
  
  // Clean up test file
  SD_MMC.remove(testFile);
  
  return true;
}

const char* SDDriver::getCardType() {
  return cardType;
}

uint64_t SDDriver::getCardSize() {
  return cardSize;
}

bool SDDriver::validatePath(const char* path) {
  if (!path || strlen(path) == 0) return false;
  if (path[0] != '/') return false; // Must be absolute path
  if (strlen(path) > 255) return false; // Path too long
  return true;
}

void SDDriver::updateStatistics(bool isWrite, bool success) {
  if (isWrite) {
    totalWrites++;
    if (!success) failedWrites++;
  } else {
    totalReads++;
    if (!success) failedReads++;
  }
}

void SDDriver::setError(const char* error) {
  strncpy(lastError, error, sizeof(lastError) - 1);
  lastError[sizeof(lastError) - 1] = '\0';
  Serial.print("SD Card Error: ");
  Serial.println(error);
}

bool SDDriver::cleanupOldFiles(const char* directory, uint32_t maxAge_days) {
  if (!initialized || !validatePath(directory)) {
    return false;
  }
  
  File dir = SD_MMC.open(directory);
  if (!dir || !dir.isDirectory()) {
    return false;
  }
  
  uint32_t cutoffTime = millis() - (maxAge_days * 24 * 60 * 60 * 1000);
  int filesDeleted = 0;
  
  File file = dir.openNextFile();
  while (file) {
    if (!file.isDirectory()) {
      // Note: ESP32 SD library doesn't provide file timestamps
      // This is a simplified implementation that would need enhancement
      // for production use with actual timestamp checking
      
      String fileName = file.name();
      if (fileName.endsWith(".tmp") || fileName.startsWith("old_")) {
        String fullPath = String(directory) + "/" + fileName;
        file.close();
        if (deleteFile(fullPath.c_str())) {
          filesDeleted++;
        }
        file = dir.openNextFile();
        continue;
      }
    }
    file.close();
    file = dir.openNextFile();
  }
  
  dir.close();
  
  Serial.printf("Cleaned up %d old files from %s\n", filesDeleted, directory);
  return true;
}