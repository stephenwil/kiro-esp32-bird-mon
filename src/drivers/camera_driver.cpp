/*
 * Camera Driver Implementation
 */

#include "camera_driver.h"
#include "FS.h"
#include "SD_MMC.h"

CameraDriver::CameraDriver() 
  : initialized(false)
  , lastCaptureTime(0)
  , totalCaptures(0)
  , failedCaptures(0)
  , totalCaptureTime(0) {
  memset(lastError, 0, sizeof(lastError));
}

CameraDriver::~CameraDriver() {
  shutdown();
}

bool CameraDriver::initialize() {
  if (initialized) {
    return true;
  }
  
  Serial.println("Initializing camera driver...");
  
  // Configure camera settings
  if (!configureCamera()) {
    setError("Camera configuration failed");
    return false;
  }
  
  // Initialize camera
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    setError("Camera initialization failed");
    Serial.printf("Camera init failed with error 0x%x\n", err);
    return false;
  }
  
  // Set initial camera parameters
  sensor_t* s = esp_camera_sensor_get();
  if (s != NULL) {
    s->set_brightness(s, 0);     // -2 to 2
    s->set_contrast(s, 0);       // -2 to 2
    s->set_saturation(s, 0);     // -2 to 2
    s->set_special_effect(s, 0); // 0 to 6 (0-No Effect, 1-Negative, 2-Grayscale, 3-Red Tint, 4-Green Tint, 5-Blue Tint, 6-Sepia)
    s->set_whitebal(s, 1);       // 0 = disable , 1 = enable
    s->set_awb_gain(s, 1);       // 0 = disable , 1 = enable
    s->set_wb_mode(s, 0);        // 0 to 4 - if awb_gain enabled (0 - Auto, 1 - Sunny, 2 - Cloudy, 3 - Office, 4 - Home)
    s->set_exposure_ctrl(s, 1);  // 0 = disable , 1 = enable
    s->set_aec2(s, 0);           // 0 = disable , 1 = enable
    s->set_ae_level(s, 0);       // -2 to 2
    s->set_aec_value(s, 300);    // 0 to 1200
    s->set_gain_ctrl(s, 1);      // 0 = disable , 1 = enable
    s->set_agc_gain(s, 0);       // 0 to 30
    s->set_gainceiling(s, (gainceiling_t)0);  // 0 to 6
    s->set_bpc(s, 0);            // 0 = disable , 1 = enable
    s->set_wpc(s, 1);            // 0 = disable , 1 = enable
    s->set_raw_gma(s, 1);        // 0 = disable , 1 = enable
    s->set_lenc(s, 1);           // 0 = disable , 1 = enable
    s->set_hmirror(s, 0);        // 0 = disable , 1 = enable
    s->set_vflip(s, 0);          // 0 = disable , 1 = enable
    s->set_dcw(s, 1);            // 0 = disable , 1 = enable
    s->set_colorbar(s, 0);       // 0 = disable , 1 = enable
  }
  
  initialized = true;
  Serial.println("Camera driver initialized successfully");
  return true;
}

bool CameraDriver::configureCamera() {
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = CAM_PIN_D0;
  config.pin_d1 = CAM_PIN_D1;
  config.pin_d2 = CAM_PIN_D2;
  config.pin_d3 = CAM_PIN_D3;
  config.pin_d4 = CAM_PIN_D4;
  config.pin_d5 = CAM_PIN_D5;
  config.pin_d6 = CAM_PIN_D6;
  config.pin_d7 = CAM_PIN_D7;
  config.pin_xclk = CAM_PIN_XCLK;
  config.pin_pclk = CAM_PIN_PCLK;
  config.pin_vsync = CAM_PIN_VSYNC;
  config.pin_href = CAM_PIN_HREF;
  config.pin_sscb_sda = CAM_PIN_SIOD;
  config.pin_sscb_scl = CAM_PIN_SIOC;
  config.pin_pwdn = CAM_PIN_PWDN;
  config.pin_reset = CAM_PIN_RESET;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  
  // Frame size and quality settings
  config.frame_size = CAMERA_FRAME_SIZE;
  config.jpeg_quality = CAMERA_JPEG_QUALITY;
  config.fb_count = CAMERA_FB_COUNT;
  
  // PSRAM settings
  if (psramFound()) {
    config.fb_location = CAMERA_FB_IN_PSRAM;
    config.grab_mode = CAMERA_GRAB_LATEST;
  } else {
    config.fb_location = CAMERA_FB_IN_DRAM;
    config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;
    // Reduce frame size if no PSRAM
    config.frame_size = FRAMESIZE_SVGA;
    config.fb_count = 1;
  }
  
  return true;
}

void CameraDriver::shutdown() {
  if (initialized) {
    esp_camera_deinit();
    initialized = false;
    Serial.println("Camera driver shutdown");
  }
}

bool CameraDriver::captureFrame(CameraFrame* frame) {
  if (!initialized || frame == NULL) {
    setError("Camera not initialized or invalid frame pointer");
    return false;
  }
  
  uint32_t startTime = millis();
  
  // Capture frame buffer
  camera_fb_t* fb = esp_camera_fb_get();
  if (!fb) {
    setError("Camera capture failed");
    updateStatistics(millis() - startTime, false);
    return false;
  }
  
  // Validate frame
  if (!validateFrame(fb)) {
    esp_camera_fb_return(fb);
    setError("Invalid frame captured");
    updateStatistics(millis() - startTime, false);
    return false;
  }
  
  // Fill frame structure
  frame->buffer = fb->buf;
  frame->length = fb->len;
  frame->width = fb->width;
  frame->height = fb->height;
  frame->format = fb->format;
  frame->timestamp = millis();
  frame->valid = true;
  
  lastCaptureTime = frame->timestamp;
  updateStatistics(millis() - startTime, true);
  
  return true;
}

bool CameraDriver::releaseFrame(CameraFrame* frame) {
  if (!initialized || frame == NULL || !frame->valid) {
    return false;
  }
  
  // Find the camera frame buffer that matches our frame
  camera_fb_t fb;
  fb.buf = frame->buffer;
  fb.len = frame->length;
  
  esp_camera_fb_return(&fb);
  
  // Clear frame structure
  frame->buffer = NULL;
  frame->length = 0;
  frame->valid = false;
  
  return true;
}

bool CameraDriver::saveScreenshot(char* filename, size_t filename_size) {
  if (!initialized) {
    setError("Camera not initialized");
    return false;
  }
  
  // Generate timestamp-based filename
  uint32_t timestamp = millis();
  snprintf(filename, filename_size, "/images/%08lu.jpg", timestamp);
  
  // Capture frame
  CameraFrame frame;
  if (!captureFrame(&frame)) {
    return false;
  }
  
  // Save to SD card
  bool success = saveFrameToSD(&frame, filename);
  
  // Release frame
  releaseFrame(&frame);
  
  return success;
}

bool CameraDriver::saveFrameToSD(CameraFrame* frame, const char* filename) {
  if (!frame || !frame->valid || !filename) {
    setError("Invalid frame or filename");
    return false;
  }
  
  File file = SD_MMC.open(filename, FILE_WRITE);
  if (!file) {
    setError("Failed to open file for writing");
    return false;
  }
  
  size_t written = file.write(frame->buffer, frame->length);
  file.close();
  
  if (written != frame->length) {
    setError("Failed to write complete frame to file");
    return false;
  }
  
  return true;
}

bool CameraDriver::validateFrame(camera_fb_t* fb) {
  if (!fb) return false;
  if (fb->len == 0) return false;
  if (fb->len > MAX_FRAME_BUFFER_SIZE) return false;
  if (!fb->buf) return false;
  
  return true;
}

void CameraDriver::updateStatistics(uint32_t captureTime, bool success) {
  totalCaptures++;
  if (success) {
    totalCaptureTime += captureTime;
  } else {
    failedCaptures++;
  }
}

float CameraDriver::getAverageCaptureTime() const {
  uint32_t successfulCaptures = totalCaptures - failedCaptures;
  if (successfulCaptures == 0) return 0.0;
  return (float)totalCaptureTime / successfulCaptures;
}

void CameraDriver::setError(const char* error) {
  strncpy(lastError, error, sizeof(lastError) - 1);
  lastError[sizeof(lastError) - 1] = '\0';
  Serial.print("Camera Error: ");
  Serial.println(error);
}

bool CameraDriver::setFrameSize(framesize_t size) {
  if (!initialized) return false;
  
  sensor_t* s = esp_camera_sensor_get();
  if (s != NULL) {
    return s->set_framesize(s, size) == 0;
  }
  return false;
}

bool CameraDriver::setJpegQuality(int quality) {
  if (!initialized) return false;
  if (quality < 0 || quality > 63) return false;
  
  sensor_t* s = esp_camera_sensor_get();
  if (s != NULL) {
    return s->set_quality(s, quality) == 0;
  }
  return false;
}

bool CameraDriver::isFrameReady() {
  return initialized && esp_camera_sensor_get() != NULL;
}