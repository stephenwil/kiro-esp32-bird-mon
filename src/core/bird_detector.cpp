/*
 * Bird Detector Implementation
 */

#include "bird_detector.h"

BirdDetector::BirdDetector() 
  : initialized(false)
  , debugEnabled(false)
  , detectionSensitivity(DEFAULT_SENSITIVITY)
  , minBirdSize(DEFAULT_MIN_BIRD_SIZE)
  , maxBirdSize(DEFAULT_MAX_BIRD_SIZE)
  , lastDetectionTime(0)
  , lastDetectionConfidence(0)
  , totalDetections(0)
  , falsePositives(0)
  , backgroundFrame(nullptr)
  , backgroundInitialized(false)
  , backgroundUpdateTime(0) {
  memset(lastError, 0, sizeof(lastError));
}

BirdDetector::~BirdDetector() {
  shutdown();
}

bool BirdDetector::initialize() {
  if (initialized) {
    return true;
  }
  
  Serial.println("Initializing bird detector...");
  
  // Initialize background model
  if (!initializeBackgroundModel()) {
    setError("Background model initialization failed");
    return false;
  }
  
  initialized = true;
  Serial.println("Bird detector initialized successfully");
  return true;
}

bool BirdDetector::initializeBackgroundModel() {
  // Allocate memory for background frame (simplified grayscale)
  // Assuming QVGA resolution (320x240) for background model
  size_t backgroundSize = 320 * 240;
  backgroundFrame = (uint8_t*)malloc(backgroundSize);
  
  if (!backgroundFrame) {
    setError("Failed to allocate background frame memory");
    return false;
  }
  
  // Initialize background to neutral gray
  memset(backgroundFrame, 128, backgroundSize);
  backgroundInitialized = false;
  backgroundUpdateTime = millis();
  
  return true;
}

void BirdDetector::shutdown() {
  if (initialized) {
    if (backgroundFrame) {
      free(backgroundFrame);
      backgroundFrame = nullptr;
    }
    initialized = false;
    Serial.println("Bird detector shutdown");
  }
}

bool BirdDetector::checkForBirds() {
  if (!initialized) {
    setError("Bird detector not initialized");
    return false;
  }
  
  // This is a simplified implementation that would normally
  // interface with the camera driver to get frames
  // For now, we'll simulate detection logic
  
  uint32_t currentTime = millis();
  
  // Simulate periodic bird detection (for testing)
  // In real implementation, this would analyze camera frames
  if (currentTime - lastDetectionTime > 10000) { // 10 second intervals
    lastDetectionTime = currentTime;
    lastDetectionConfidence = 85; // Simulated confidence
    totalDetections++;
    
    if (debugEnabled) {
      Serial.println("Bird detected (simulated)");
    }
    
    return true;
  }
  
  return false;
}

bool BirdDetector::detectBirdInFrame(CameraFrame* frame) {
  if (!initialized || !frame || !frame->valid) {
    setError("Invalid frame for bird detection");
    return false;
  }
  
  // Update background model if needed
  if (!backgroundInitialized || 
      (millis() - backgroundUpdateTime > BACKGROUND_UPDATE_INTERVAL)) {
    updateBackgroundModel(frame);
  }
  
  // Perform motion detection
  if (!performMotionDetection(frame)) {
    return false;
  }
  
  // Analyze motion regions for bird-like characteristics
  if (!analyzeMotionRegions(frame)) {
    return false;
  }
  
  // Validate detection
  return validateBirdDetection(frame);
}

bool BirdDetector::updateBackgroundModel(CameraFrame* frame) {
  if (!frame || !frame->valid || !backgroundFrame) {
    return false;
  }
  
  // Simplified background update (would need proper image processing)
  // This is a placeholder for actual background subtraction algorithm
  
  backgroundInitialized = true;
  backgroundUpdateTime = millis();
  
  if (debugEnabled) {
    Serial.println("Background model updated");
  }
  
  return true;
}

bool BirdDetector::performMotionDetection(CameraFrame* frame) {
  if (!frame || !frame->valid || !backgroundInitialized) {
    return false;
  }
  
  // Simplified motion detection logic
  // In real implementation, this would:
  // 1. Convert frame to grayscale
  // 2. Compute difference with background
  // 3. Apply threshold to detect motion
  // 4. Find connected components
  
  // For now, simulate motion detection
  uint32_t motionPixels = (frame->width * frame->height) / 20; // Simulate 5% motion
  
  if (motionPixels > (minBirdSize * minBirdSize)) {
    if (debugEnabled) {
      Serial.printf("Motion detected: %d pixels\n", motionPixels);
    }
    return true;
  }
  
  return false;
}

bool BirdDetector::analyzeMotionRegions(CameraFrame* frame) {
  if (!frame || !frame->valid) {
    return false;
  }
  
  // Simplified motion region analysis
  // In real implementation, this would:
  // 1. Find bounding boxes of motion regions
  // 2. Analyze shape characteristics
  // 3. Filter based on size and aspect ratio
  // 4. Check for bird-like movement patterns
  
  // Simulate finding a bird-sized region
  uint16_t regionWidth = 80;  // Simulated bird width
  uint16_t regionHeight = 60; // Simulated bird height
  uint16_t regionX = frame->width / 2;
  uint16_t regionY = frame->height / 2;
  
  return validateBirdShape(regionX, regionY, regionWidth, regionHeight);
}

bool BirdDetector::validateBirdShape(uint16_t x, uint16_t y, uint16_t width, uint16_t height) {
  // Check size constraints
  uint16_t area = width * height;
  if (area < (minBirdSize * minBirdSize) || area > (maxBirdSize * maxBirdSize)) {
    if (debugEnabled) {
      Serial.printf("Object size out of range: %d pixels\n", area);
    }
    return false;
  }
  
  // Check aspect ratio (birds are typically wider than tall)
  float aspectRatio = (float)width / height;
  if (aspectRatio < 0.5 || aspectRatio > 3.0) {
    if (debugEnabled) {
      Serial.printf("Invalid aspect ratio: %.2f\n", aspectRatio);
    }
    return false;
  }
  
  // Additional shape validation would go here
  // (compactness, convexity, etc.)
  
  return true;
}

bool BirdDetector::validateBirdDetection(CameraFrame* frame) {
  if (!frame || !frame->valid) {
    return false;
  }
  
  // Calculate detection confidence based on various factors
  uint8_t confidence = 0;
  
  // Size factor (closer to optimal size = higher confidence)
  uint16_t optimalSize = (minBirdSize + maxBirdSize) / 2;
  uint16_t currentSize = 80; // Simulated detected size
  uint8_t sizeFactor = 100 - abs(currentSize - optimalSize);
  confidence += sizeFactor / 4;
  
  // Motion factor (consistent motion = higher confidence)
  confidence += 30; // Simulated motion consistency
  
  // Shape factor (bird-like shape = higher confidence)
  confidence += 25; // Simulated shape analysis
  
  // Environmental factor (good lighting, etc.)
  confidence += 20; // Simulated environmental conditions
  
  // Ensure confidence is within valid range
  if (confidence > 100) confidence = 100;
  
  lastDetectionConfidence = confidence;
  
  // Check if confidence meets minimum threshold
  bool isValidDetection = (confidence >= (MIN_DETECTION_CONFIDENCE * 100));
  
  updateDetectionStatistics(isValidDetection);
  
  if (debugEnabled) {
    Serial.printf("Detection confidence: %d%%, Valid: %s\n", 
                  confidence, isValidDetection ? "Yes" : "No");
  }
  
  return isValidDetection;
}

void BirdDetector::updateDetectionStatistics(bool isBird) {
  if (isBird) {
    totalDetections++;
  } else {
    falsePositives++;
  }
}

float BirdDetector::getDetectionAccuracy() const {
  uint32_t totalAttempts = totalDetections + falsePositives;
  if (totalAttempts == 0) return 0.0;
  return ((float)totalDetections / totalAttempts) * 100.0;
}

void BirdDetector::setDetectionSensitivity(uint8_t sensitivity) {
  detectionSensitivity = sensitivity;
  if (debugEnabled) {
    Serial.printf("Detection sensitivity set to: %d\n", sensitivity);
  }
}

void BirdDetector::setMinBirdSize(uint16_t minSize) {
  minBirdSize = minSize;
}

void BirdDetector::setMaxBirdSize(uint16_t maxSize) {
  maxBirdSize = maxSize;
}

void BirdDetector::setError(const char* error) {
  strncpy(lastError, error, sizeof(lastError) - 1);
  lastError[sizeof(lastError) - 1] = '\0';
  Serial.print("Bird Detector Error: ");
  Serial.println(error);
}