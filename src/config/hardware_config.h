/*
 * Hardware Configuration - Pin Definitions and Hardware Constants
 * 
 * This file contains all hardware-specific pin definitions and constants
 * for the ESP32 Bird Tracker system.
 */

#ifndef HARDWARE_CONFIG_H
#define HARDWARE_CONFIG_H

#include <Arduino.h>

// ===== ESP32-CAM Pin Definitions =====
// Camera module pins (built-in on ESP32-CAM)
#define CAM_PIN_PWDN    32
#define CAM_PIN_RESET   -1  // Not connected
#define CAM_PIN_XCLK    0
#define CAM_PIN_SIOD    26  // SDA
#define CAM_PIN_SIOC    27  // SCL
#define CAM_PIN_D7      35
#define CAM_PIN_D6      34
#define CAM_PIN_D5      39
#define CAM_PIN_D4      36
#define CAM_PIN_D3      21
#define CAM_PIN_D2      19
#define CAM_PIN_D1      18
#define CAM_PIN_D0      5
#define CAM_PIN_VSYNC   25
#define CAM_PIN_HREF    23
#define CAM_PIN_PCLK    22

// ===== GPS Module Pin Definitions =====
#define GPS_RX_PIN      16  // Connect to GPS TX
#define GPS_TX_PIN      17  // Connect to GPS RX
#define GPS_BAUD_RATE   9600

// ===== SD Card Module Pin Definitions =====
#define SD_CS_PIN       13
#define SD_MOSI_PIN     15
#define SD_MISO_PIN     2
#define SD_SCK_PIN      14

// ===== Power Management Pin Definitions =====
#define BATTERY_ADC_PIN 33  // Battery voltage monitoring
#define POWER_LED_PIN   4   // Status LED
#define EXTERNAL_PWR_PIN 12 // External power detection

// ===== Motion Detection Pin (Optional PIR Sensor) =====
#define PIR_SENSOR_PIN  13  // Motion detection input

// ===== Hardware Constants =====
// Camera configuration
#define CAMERA_MODEL_AI_THINKER
#define CAMERA_FRAME_SIZE   FRAMESIZE_UXGA  // 1600x1200
#define CAMERA_JPEG_QUALITY 12              // 0-63, lower is higher quality
#define CAMERA_FB_COUNT     2               // Frame buffer count

// GPS configuration
#define GPS_TIMEOUT_MS      30000   // 30 second timeout for GPS fix
#define GPS_UPDATE_RATE     1000    // Update rate in milliseconds

// SD Card configuration
#define SD_MAX_FILES        1000    // Maximum files per directory
#define SD_CARD_SPEED       4000000 // SPI speed for SD card

// Power management constants
#define BATTERY_MIN_VOLTAGE 3300    // Minimum battery voltage (mV)
#define BATTERY_MAX_VOLTAGE 4200    // Maximum battery voltage (mV)
#define LOW_BATTERY_WARNING 3400    // Low battery warning threshold (mV)

// System timing constants
#define SLEEP_TIMEOUT_MS    30000   // 30 seconds of inactivity before sleep
#define WAKE_INTERVAL_MS    300000  // 5 minutes wake interval during sleep
#define DETECTION_INTERVAL_MS 100   // Bird detection check interval

// Memory allocation constants
#define MAX_FILENAME_LENGTH 64
#define MAX_SPECIES_NAME    32
#define MAX_ERROR_MESSAGE   128

// ===== Hardware Validation Macros =====
#define VALIDATE_PIN(pin) ((pin) >= 0 && (pin) <= 39)
#define IS_VALID_ADC_PIN(pin) ((pin) >= 32 && (pin) <= 39)

// ===== Hardware Feature Flags =====
#define ENABLE_PSRAM        1   // Use PSRAM for camera buffers
#define ENABLE_BROWNOUT     0   // Disable brownout detector
#define ENABLE_WATCHDOG     1   // Enable watchdog timer
#define ENABLE_DEEP_SLEEP   1   // Enable deep sleep mode

#endif // HARDWARE_CONFIG_H