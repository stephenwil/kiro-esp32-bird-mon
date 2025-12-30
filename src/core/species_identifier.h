/*
 * Species Identifier - TensorFlow Lite Bird Classification
 * 
 * Implements bird species identification using TensorFlow Lite Micro.
 * Provides machine learning-based classification of detected birds.
 */

#ifndef SPECIES_IDENTIFIER_H
#define SPECIES_IDENTIFIER_H

#include <Arduino.h>
#include "../config/system_config.h"
#include "../drivers/camera_driver.h"

// TensorFlow Lite Micro includes (placeholder - actual includes depend on installation)
// #include "tensorflow/lite/micro/all_ops_resolver.h"
// #include "tensorflow/lite/micro/micro_error_reporter.h"
// #include "tensorflow/lite/micro/micro_interpreter.h"
// #include "tensorflow/lite/schema/schema_generated.h"

class SpeciesIdentifier {
public:
  SpeciesIdentifier();
  ~SpeciesIdentifier();
  
  // Initialization and configuration
  bool initialize();
  bool isInitialized() const { return initialized; }
  void shutdown();
  
  // Species identification
  bool identifySpecies(CameraFrame* frame, SpeciesResult* result);
  bool preprocessImage(CameraFrame* frame, uint8_t* processedImage);
  bool runInference(uint8_t* inputImage, SpeciesResult* result);
  
  // Model management
  bool loadModel(const uint8_t* modelData, size_t modelSize);
  bool isModelLoaded() const { return modelLoaded; }
  
  // Configuration
  void setConfidenceThreshold(uint8_t threshold);
  void enableDebugging(bool enable) { debugEnabled = enable; }
  
  // Status and diagnostics
  uint32_t getLastInferenceTime() const { return lastInferenceTime; }
  const char* getLastError() const { return lastError; }
  
  // Performance monitoring
  uint32_t getTotalInferences() const { return totalInferences; }
  uint32_t getSuccessfulIdentifications() const { return successfulIdentifications; }
  float getAverageInferenceTime() const;

private:
  // Internal state
  bool initialized;
  bool modelLoaded;
  bool debugEnabled;
  uint8_t confidenceThreshold;
  uint32_t lastInferenceTime;
  uint32_t totalInferences;
  uint32_t successfulIdentifications;
  uint32_t totalInferenceTime;
  char lastError[MAX_ERROR_MESSAGE];
  
  // TensorFlow Lite components (placeholders)
  // tflite::MicroErrorReporter* errorReporter;
  // const tflite::Model* model;
  // tflite::MicroInterpreter* interpreter;
  // tflite::AllOpsResolver* resolver;
  
  // Model data
  const uint8_t* modelData;
  size_t modelSize;
  uint8_t* tensorArena;
  
  // Image preprocessing
  uint8_t* preprocessedImage;
  
  // Internal methods
  bool initializeTensorFlow();
  bool setupModelInterpreter();
  bool allocateMemory();
  void deallocateMemory();
  bool resizeImage(CameraFrame* frame, uint8_t* output, uint16_t targetWidth, uint16_t targetHeight);
  bool normalizeImage(uint8_t* image, size_t imageSize);
  const char* getSpeciesName(uint8_t classIndex);
  void updateInferenceStatistics(uint32_t inferenceTime, bool success);
  void setError(const char* error);
  
  // Model constants
  static const uint16_t MODEL_INPUT_WIDTH = 224;       // Model input image width
  static const uint16_t MODEL_INPUT_HEIGHT = 224;     // Model input image height
  static const uint8_t MODEL_INPUT_CHANNELS = 3;      // RGB channels
  static const size_t TENSOR_ARENA_SIZE = 100 * 1024; // 100KB tensor arena
  static const uint8_t DEFAULT_CONFIDENCE_THRESHOLD = 70;
  static const uint32_t MAX_INFERENCE_TIME_MS = 5000; // 5 second timeout
  static const uint8_t MAX_SPECIES_CLASSES = 50;      // Maximum number of bird species
  
  // Species names (simplified list - would be loaded from model metadata)
  static const char* SPECIES_NAMES[];
};

#endif // SPECIES_IDENTIFIER_H