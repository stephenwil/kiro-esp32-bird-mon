/*
 * ESP32 Bird Tracker - Main Application
 * 
 * An autonomous wildlife monitoring system that uses computer vision to detect birds,
 * identifies species using TensorFlow Lite, and logs encounters with GPS coordinates.
 * 
 * Hardware Requirements:
 * - ESP32-CAM module with OV2640 camera
 * - NEO-8M GPS module
 * - MicroSD card module
 * - 18650 Li-ion battery pack
 * 
 * Author: ESP32 Bird Tracker Project
 * Version: 1.0.0
 */

#include "src/config/hardware_config.h"
#include "src/config/system_config.h"
#include "src/drivers/camera_driver.h"
#include "src/drivers/gps_driver.h"
#include "src/drivers/sd_driver.h"
#include "src/drivers/power_manager.h"
#include "src/core/bird_detector.h"
#include "src/core/species_identifier.h"
#include "src/core/data_logger.h"
#include "src/core/location_service.h"

// Global system components
CameraDriver camera;
GPSDriver gps;
SDDriver sdCard;
PowerManager powerMgr;
BirdDetector detector;
SpeciesIdentifier speciesID;
DataLogger logger;
LocationService locationSvc;

// System state variables
SystemState currentState = SYSTEM_INITIALIZING;
unsigned long lastActivityTime = 0;
bool systemInitialized = false;

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 Bird Tracker Starting...");
  
  // Initialize system components
  if (!initializeSystem()) {
    Serial.println("System initialization failed!");
    currentState = SYSTEM_ERROR;
    return;
  }
  
  systemInitialized = true;
  currentState = SYSTEM_ACTIVE;
  lastActivityTime = millis();
  
  Serial.println("ESP32 Bird Tracker initialized successfully");
  Serial.println("Starting bird monitoring...");
}

void loop() {
  if (!systemInitialized) {
    delay(1000);
    return;
  }
  
  // Main system operation loop
  switch (currentState) {
    case SYSTEM_ACTIVE:
      handleActiveMode();
      break;
      
    case SYSTEM_SLEEP:
      handleSleepMode();
      break;
      
    case SYSTEM_ERROR:
      handleErrorMode();
      break;
      
    default:
      currentState = SYSTEM_ERROR;
      break;
  }
  
  // Check for power management transitions
  powerMgr.updatePowerState();
  
  delay(100); // Small delay to prevent watchdog issues
}

bool initializeSystem() {
  Serial.println("Initializing hardware components...");
  
  // Initialize power management first
  if (!powerMgr.initialize()) {
    Serial.println("Power manager initialization failed");
    return false;
  }
  
  // Initialize SD card storage
  if (!sdCard.initialize()) {
    Serial.println("SD card initialization failed");
    return false;
  }
  
  // Initialize camera module
  if (!camera.initialize()) {
    Serial.println("Camera initialization failed");
    return false;
  }
  
  // Initialize GPS module
  if (!gps.initialize()) {
    Serial.println("GPS initialization failed");
    return false;
  }
  
  // Initialize core services
  if (!locationSvc.initialize(&gps)) {
    Serial.println("Location service initialization failed");
    return false;
  }
  
  if (!logger.initialize(&sdCard)) {
    Serial.println("Data logger initialization failed");
    return false;
  }
  
  if (!detector.initialize()) {
    Serial.println("Bird detector initialization failed");
    return false;
  }
  
  if (!speciesID.initialize()) {
    Serial.println("Species identifier initialization failed");
    return false;
  }
  
  Serial.println("All components initialized successfully");
  return true;
}

void handleActiveMode() {
  // Check for bird detection
  if (detector.checkForBirds()) {
    lastActivityTime = millis();
    
    // Capture image for analysis
    CameraFrame frame;
    if (camera.captureFrame(&frame)) {
      // Process bird detection and identification
      processBirdDetection(&frame);
    }
  }
  
  // Check if we should enter sleep mode
  if (millis() - lastActivityTime > SLEEP_TIMEOUT_MS) {
    currentState = SYSTEM_SLEEP;
    powerMgr.enterSleepMode();
  }
}

void handleSleepMode() {
  // Wake up periodically to check for activity
  if (powerMgr.shouldWakeUp()) {
    currentState = SYSTEM_ACTIVE;
    lastActivityTime = millis();
  }
}

void handleErrorMode() {
  // Attempt system recovery
  Serial.println("System in error state, attempting recovery...");
  
  if (initializeSystem()) {
    currentState = SYSTEM_ACTIVE;
    lastActivityTime = millis();
    Serial.println("System recovery successful");
  } else {
    delay(5000); // Wait before next recovery attempt
  }
}

void processBirdDetection(CameraFrame* frame) {
  // Get current location
  GPSData location;
  locationSvc.getCurrentLocation(&location);
  
  // Attempt species identification
  SpeciesResult species;
  speciesID.identifySpecies(frame, &species);
  
  // Create detection record
  BirdDetection detection;
  detection.timestamp = millis();
  strncpy(detection.species, species.name, sizeof(detection.species) - 1);
  detection.confidence = species.confidence;
  detection.latitude = location.latitude;
  detection.longitude = location.longitude;
  detection.gps_available = location.valid;
  detection.battery_voltage = powerMgr.getBatteryVoltage();
  
  // Save screenshot
  char filename[64];
  if (camera.saveScreenshot(filename, sizeof(filename))) {
    strncpy(detection.image_filename, filename, sizeof(detection.image_filename) - 1);
  } else {
    strcpy(detection.image_filename, "capture_failed");
  }
  
  // Log the detection
  logger.logDetection(&detection);
  
  Serial.print("Bird detected: ");
  Serial.print(detection.species);
  Serial.print(" (confidence: ");
  Serial.print(detection.confidence);
  Serial.println("%)");
}