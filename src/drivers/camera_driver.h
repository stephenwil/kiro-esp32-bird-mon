/*
 * Camera Driver - ESP32-CAM Interface
 * 
 * Provides hardware abstraction for the ESP32-CAM module with OV2640 sensor.
 * Handles camera initialization, frame capture, and image processing.
 */

#ifndef CAMERA_DRIVER_H
#define CAMERA_DRIVER_H

#include <Arduino.h>
#include "esp_camera.h"
#include "../config/hardware_config.h"
#include "../config/system_config.h"

class CameraDriver {
public:
  CameraDriver();
  ~CameraDriver();
  
  // Initialization and configuration
  bool initialize();
  bool isInitialized() const { return initialized; }
  void shutdown();
  
  // Frame capture operations
  bool captureFrame(CameraFrame* frame);
  bool releaseFrame(CameraFrame* frame);
  
  // Image saving operations
  bool saveScreenshot(char* filename, size_t filename_size);
  bool saveFrameToSD(CameraFrame* frame, const char* filename);
  
  // Camera configuration
  bool setFrameSize(framesize_t size);
  bool setJpegQuality(int quality);
  bool setBrightness(int brightness);
  bool setContrast(int contrast);
  
  // Status and diagnostics
  bool isFrameReady();
  size_t getFrameSize();
  uint32_t getLastCaptureTime() const { return lastCaptureTime; }
  const char* getLastError() const { return lastError; }
  
  // Performance monitoring
  uint32_t getTotalCaptures() const { return totalCaptures; }
  uint32_t getFailedCaptures() const { return failedCaptures; }
  float getAverageCaptureTime() const;

private:
  // Internal state
  bool initialized;
  camera_config_t config;
  uint32_t lastCaptureTime;
  uint32_t totalCaptures;
  uint32_t failedCaptures;
  uint32_t totalCaptureTime;
  char lastError[MAX_ERROR_MESSAGE];
  
  // Internal methods
  bool configureCamera();
  bool validateFrame(camera_fb_t* fb);
  void updateStatistics(uint32_t captureTime, bool success);
  void setError(const char* error);
  
  // Memory management
  static const size_t MAX_FRAME_BUFFER_SIZE = 1024 * 1024; // 1MB max frame size
  static const uint32_t CAPTURE_TIMEOUT_MS = 5000;         // 5 second timeout
  static const uint8_t MAX_RETRY_ATTEMPTS = 3;             // Maximum retry attempts
};

#endif // CAMERA_DRIVER_H