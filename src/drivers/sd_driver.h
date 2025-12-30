/*
 * SD Card Driver - Storage Interface
 * 
 * Provides hardware abstraction for SD card storage operations.
 * Handles file system management, directory operations, and storage monitoring.
 */

#ifndef SD_DRIVER_H
#define SD_DRIVER_H

#include <Arduino.h>
#include "FS.h"
#include "SD_MMC.h"
#include "../config/hardware_config.h"
#include "../config/system_config.h"

class SDDriver {
public:
  SDDriver();
  ~SDDriver();
  
  // Initialization and configuration
  bool initialize();
  bool isInitialized() const { return initialized; }
  void shutdown();
  
  // File operations
  bool writeFile(const char* path, const uint8_t* data, size_t length);
  bool appendFile(const char* path, const char* data);
  bool readFile(const char* path, uint8_t* buffer, size_t* length);
  bool deleteFile(const char* path);
  bool fileExists(const char* path);
  
  // Directory operations
  bool createDirectory(const char* path);
  bool removeDirectory(const char* path);
  bool listDirectory(const char* path, char fileList[][64], int maxFiles);
  
  // Storage management
  uint64_t getTotalSpace();
  uint64_t getUsedSpace();
  uint64_t getFreeSpace();
  float getUsagePercentage();
  bool cleanupOldFiles(const char* directory, uint32_t maxAge_days);
  
  // File system operations
  bool formatCard();
  bool checkFileSystem();
  bool repairFileSystem();
  
  // Card detection and status
  bool isCardPresent();
  bool isCardWritable();
  const char* getCardType();
  uint64_t getCardSize();
  const char* getLastError() const { return lastError; }
  
  // Performance monitoring
  uint32_t getTotalWrites() const { return totalWrites; }
  uint32_t getFailedWrites() const { return failedWrites; }
  uint32_t getTotalReads() const { return totalReads; }
  uint32_t getFailedReads() const { return failedReads; }

private:
  // Internal state
  bool initialized;
  bool cardPresent;
  uint64_t cardSize;
  char cardType[16];
  char lastError[MAX_ERROR_MESSAGE];
  uint32_t totalWrites;
  uint32_t failedWrites;
  uint32_t totalReads;
  uint32_t failedReads;
  
  // Internal methods
  bool detectCard();
  bool mountFileSystem();
  void updateStatistics(bool isWrite, bool success);
  void setError(const char* error);
  bool validatePath(const char* path);
  
  // Storage constants
  static const size_t MAX_FILE_SIZE = 100 * 1024 * 1024;  // 100MB max file size
  static const uint16_t MAX_FILES_PER_DIR = 1000;         // Maximum files per directory
  static const uint32_t CARD_DETECT_TIMEOUT = 5000;      // Card detection timeout (ms)
  static const uint32_t FILE_OPERATION_TIMEOUT = 10000;  // File operation timeout (ms)
};

#endif // SD_DRIVER_H