/*
 * System Configuration - Data Structures and System Constants
 * 
 * This file contains all system-level configuration structures, enums,
 * and constants for the ESP32 Bird Tracker system.
 */

#ifndef SYSTEM_CONFIG_H
#define SYSTEM_CONFIG_H

#include <Arduino.h>

// ===== System State Enumeration =====
enum SystemState {
  SYSTEM_INITIALIZING = 0,
  SYSTEM_ACTIVE,
  SYSTEM_SLEEP,
  SYSTEM_ERROR,
  SYSTEM_CONFIGURATION
};

// ===== Power Management States =====
enum PowerState {
  POWER_ACTIVE = 0,
  POWER_SLEEP,
  POWER_DEEP_SLEEP,
  POWER_CRITICAL,
  POWER_EXTERNAL
};

// ===== Detection Confidence Levels =====
enum ConfidenceLevel {
  CONFIDENCE_LOW = 0,     // 0-30%
  CONFIDENCE_MEDIUM,      // 31-70%
  CONFIDENCE_HIGH,        // 71-90%
  CONFIDENCE_VERY_HIGH    // 91-100%
};

// ===== Core Data Structures =====

/**
 * Bird Detection Record Structure
 * Stores all information about a detected bird encounter
 */
struct BirdDetection {
  uint32_t timestamp;           // Unix timestamp in milliseconds
  char species[32];             // Species name or "unidentified"
  uint8_t confidence;           // Confidence percentage (0-100)
  float latitude;               // GPS latitude (-90 to 90)
  float longitude;              // GPS longitude (-180 to 180)
  char image_filename[64];      // Associated image file path
  uint8_t gps_available;        // GPS fix status (0=false, 1=true)
  uint16_t battery_voltage;     // Battery voltage in millivolts
  uint8_t detection_quality;    // Detection quality score (0-100)
  uint16_t processing_time_ms;  // Time taken for detection processing
};

/**
 * System Configuration Structure
 * Stores user-configurable system parameters
 */
struct SystemConfig {
  // Detection parameters
  uint8_t detection_sensitivity;    // Motion detection threshold (0-255)
  uint8_t confidence_threshold;     // Minimum confidence for species ID (0-100)
  uint16_t detection_cooldown_ms;   // Minimum time between detections
  
  // Power management
  uint16_t sleep_interval_sec;      // Sleep duration in seconds
  uint16_t wake_interval_sec;       // Wake check interval in seconds
  uint16_t low_battery_threshold;   // Low battery warning voltage (mV)
  
  // Image capture settings
  uint8_t image_quality;            // JPEG quality (10-100)
  uint8_t capture_mode;             // Single/Multiple capture mode
  uint16_t multi_capture_duration;  // Duration for multiple captures (ms)
  
  // GPS settings
  uint16_t gps_timeout_sec;         // GPS fix timeout in seconds
  uint8_t gps_accuracy_threshold;   // Required GPS accuracy (meters)
  
  // Storage settings
  uint8_t storage_cleanup_threshold; // Storage usage % to trigger cleanup
  uint16_t max_daily_files;         // Maximum files per day
  
  // Network settings
  char wifi_ssid[32];               // WiFi network name
  char wifi_password[64];           // WiFi password
  uint16_t web_server_port;         // Web interface port
  
  // System identification
  char device_id[16];               // Unique device identifier
  uint32_t config_version;          // Configuration version number
};

/**
 * GPS Data Structure
 * Contains GPS location and status information
 */
struct GPSData {
  float latitude;           // Latitude in decimal degrees
  float longitude;          // Longitude in decimal degrees
  float altitude;           // Altitude in meters
  uint8_t satellites;       // Number of satellites in view
  uint8_t fix_quality;      // GPS fix quality (0-9)
  float hdop;              // Horizontal dilution of precision
  uint32_t timestamp;       // GPS timestamp
  bool valid;              // GPS data validity flag
  uint32_t last_update;     // Last successful GPS update (millis)
};

/**
 * Camera Frame Structure
 * Contains camera frame data and metadata
 */
struct CameraFrame {
  uint8_t* buffer;          // Image data buffer
  size_t length;            // Buffer length in bytes
  uint16_t width;           // Image width in pixels
  uint16_t height;          // Image height in pixels
  uint8_t format;           // Image format (JPEG, RGB, etc.)
  uint32_t timestamp;       // Capture timestamp
  bool valid;               // Frame validity flag
};

/**
 * Species Identification Result
 * Contains species classification results
 */
struct SpeciesResult {
  char name[32];            // Species name
  uint8_t confidence;       // Confidence percentage (0-100)
  uint16_t processing_time; // Processing time in milliseconds
  bool valid;               // Result validity flag
  char fallback_reason[64]; // Reason for fallback classification
};

/**
 * System Status Structure
 * Contains current system status information
 */
struct SystemStatus {
  SystemState current_state;        // Current system state
  PowerState power_state;           // Current power state
  uint16_t battery_voltage;         // Battery voltage (mV)
  uint8_t battery_percentage;       // Battery percentage (0-100)
  uint32_t uptime_seconds;          // System uptime in seconds
  uint32_t total_detections;        // Total bird detections
  uint32_t successful_ids;          // Successful species identifications
  uint64_t storage_used_bytes;      // Storage space used
  uint64_t storage_total_bytes;     // Total storage space
  bool gps_active;                  // GPS module status
  bool camera_active;               // Camera module status
  bool sd_card_active;              // SD card status
  uint32_t last_detection_time;     // Last detection timestamp
  char last_error[64];              // Last error message
};

// ===== System Configuration Constants =====

// Default configuration values
#define DEFAULT_DETECTION_SENSITIVITY   128
#define DEFAULT_CONFIDENCE_THRESHOLD    70
#define DEFAULT_DETECTION_COOLDOWN_MS   2000
#define DEFAULT_SLEEP_INTERVAL_SEC      30
#define DEFAULT_WAKE_INTERVAL_SEC       300
#define DEFAULT_IMAGE_QUALITY           85
#define DEFAULT_GPS_TIMEOUT_SEC         30
#define DEFAULT_STORAGE_CLEANUP_THRESHOLD 90
#define DEFAULT_WEB_SERVER_PORT         80

// System limits
#define MAX_DETECTION_RECORDS           10000
#define MAX_ERROR_LOG_ENTRIES          100
#define MAX_CONFIG_STRING_LENGTH       64
#define MIN_FREE_HEAP_BYTES            50000

// File system constants
#define LOG_FILE_PREFIX                "bird_log_"
#define IMAGE_FOLDER_PREFIX            "images_"
#define CONFIG_FILE_NAME               "system_config.json"
#define ERROR_LOG_FILE_NAME            "error_log.txt"

// Network configuration
#define DEFAULT_AP_SSID                "ESP32_BirdTracker"
#define DEFAULT_AP_PASSWORD            "birdwatch123"
#define WEB_SERVER_TIMEOUT_MS          30000

// Timing constants
#define SYSTEM_TICK_INTERVAL_MS        100
#define STATUS_UPDATE_INTERVAL_MS      1000
#define CONFIG_SAVE_INTERVAL_MS        60000
#define ERROR_RETRY_DELAY_MS           5000

#endif // SYSTEM_CONFIG_H