/*
 * Bird Detector - Motion-based Bird Detection
 * 
 * Implements bird detection using frame differencing and motion analysis.
 * Provides the core detection logic for identifying bird presence in camera frames.
 */

#ifndef BIRD_DETECTOR_H
#define BIRD_DETECTOR_H

#include <Arduino.h>
#include "../config/system_config.h"
#include "../drivers/camera_driver.h"

class BirdDetector {
public:
  BirdDetector();
  ~BirdDetector();
  
  // Initialization and configuration
  bool initialize();
  bool isInitialized() const { return initialized; }
  void shutdown();
  
  // Detection operations
  bool checkForBirds();
  bool detectBirdInFrame(CameraFrame* frame);
  bool validateBirdDetection(CameraFrame* frame);
  
  // Detection configuration
  void setDetectionSensitivity(uint8_t sensitivity);
  void setMinBirdSize(uint16_t minSize);
  void setMaxBirdSize(uint16_t maxSize);
  void enableDebugging(bool enable) { debugEnabled = enable; }
  
  // Status and diagnostics
  uint32_t getLastDetectionTime() const { return lastDetectionTime; }
  uint8_t getDetectionConfidence() const { return lastDetectionConfidence; }
  const char* getLastError() const { return lastError; }
  
  // Performance monitoring
  uint32_t getTotalDetections() const { return totalDetections; }
  uint32_t getFalsePositives() const { return falsePositives; }
  float getDetectionAccuracy() const;

private:
  // Internal state
  bool initialized;
  bool debugEnabled;
  uint8_t detectionSensitivity;
  uint16_t minBirdSize;
  uint16_t maxBirdSize;
  uint32_t lastDetectionTime;
  uint8_t lastDetectionConfidence;
  uint32_t totalDetections;
  uint32_t falsePositives;
  char lastError[MAX_ERROR_MESSAGE];
  
  // Background subtraction
  uint8_t* backgroundFrame;
  bool backgroundInitialized;
  uint32_t backgroundUpdateTime;
  
  // Internal methods
  bool initializeBackgroundModel();
  bool updateBackgroundModel(CameraFrame* frame);
  bool performMotionDetection(CameraFrame* frame);
  bool analyzeMotionRegions(CameraFrame* frame);
  bool validateBirdShape(uint16_t x, uint16_t y, uint16_t width, uint16_t height);
  void updateDetectionStatistics(bool isBird);
  void setError(const char* error);
  
  // Detection constants
  static const uint8_t DEFAULT_SENSITIVITY = 128;
  static const uint16_t DEFAULT_MIN_BIRD_SIZE = 50;    // Minimum bird size in pixels
  static const uint16_t DEFAULT_MAX_BIRD_SIZE = 500;   // Maximum bird size in pixels
  static const uint32_t BACKGROUND_UPDATE_INTERVAL = 30000; // 30 seconds
  static const uint8_t MOTION_THRESHOLD = 30;          // Motion detection threshold
  static const float MIN_DETECTION_CONFIDENCE = 0.7;   // Minimum confidence for valid detection
};

#endif // BIRD_DETECTOR_H