# Design Document: ESP32 Bird Tracker

## Overview

The ESP32 Bird Tracker is an autonomous wildlife monitoring system that combines computer vision, GPS tracking, and data logging capabilities. The system uses an ESP32-CAM module as the primary processing unit, integrating a camera for bird detection, GPS module for location tracking, and SD card storage for data persistence. The design leverages TensorFlow Lite Micro for on-device bird species identification, ensuring the system can operate independently without network connectivity.

The system architecture follows a modular approach with distinct components for image capture, bird detection, species identification, GPS tracking, data logging, and power management. This design enables reliable field deployment with battery operation and autonomous data collection.

## Architecture

The system follows a layered architecture with hardware abstraction, core processing, and application layers:

```mermaid
graph TB
    subgraph "Hardware Layer"
        ESP32[ESP32-CAM Module]
        Camera[OV2640 Camera]
        GPS[NEO-8M GPS Module]
        SD[SD Card Module]
        Battery[Battery Pack]
    end
    
    subgraph "Hardware Abstraction Layer"
        CamDriver[Camera Driver]
        GPSDriver[GPS Driver]
        SDDriver[SD Card Driver]
        PowerMgmt[Power Management]
    end
    
    subgraph "Core Processing Layer"
        ImageProc[Image Processing]
        MLEngine[TensorFlow Lite Engine]
        LocationSvc[Location Service]
        DataMgmt[Data Management]
    end
    
    subgraph "Application Layer"
        BirdDetector[Bird Detector]
        SpeciesID[Species Identifier]
        Logger[Data Logger]
        WebUI[Web Interface]
    end
    
    Camera --> CamDriver
    GPS --> GPSDriver
    SD --> SDDriver
    Battery --> PowerMgmt
    
    CamDriver --> ImageProc
    GPSDriver --> LocationSvc
    SDDriver --> DataMgmt
    PowerMgmt --> BirdDetector
    
    ImageProc --> BirdDetector
    MLEngine --> SpeciesID
    LocationSvc --> Logger
    DataMgmt --> Logger
    
    BirdDetector --> SpeciesID
    SpeciesID --> Logger
```

## Components and Interfaces

### Camera Module Interface
- **Hardware**: ESP32-CAM with OV2640 camera sensor
- **Resolution**: 1600x1200 pixels for high-quality bird identification
- **Frame Rate**: 2-5 FPS to balance processing load and detection accuracy
- **Image Format**: JPEG compression for storage efficiency
- **Interface**: Uses ESP32 camera library with PSRAM for frame buffering

### Bird Detection Engine
- **Primary Detection**: Motion-based detection using frame differencing
- **Secondary Validation**: Shape and size filtering to distinguish birds from other objects
- **Processing Pipeline**: 
  1. Capture frame and convert to grayscale
  2. Apply background subtraction for motion detection
  3. Morphological operations to reduce noise
  4. Contour analysis for object shape validation
  5. Size filtering based on typical bird dimensions in frame

### Species Identification System
- **ML Framework**: TensorFlow Lite Micro optimized for ESP32
- **Model**: Pre-trained bird classification model converted to TFLite format
- **Input**: 224x224 RGB images normalized to model requirements
- **Output**: Species classification with confidence score (0-100%)
- **Fallback**: Generic "bird" classification when confidence < 70%
- **Model Storage**: Embedded in flash memory or loaded from SD card

### GPS Location Service
- **Hardware**: NEO-8M GPS module with external antenna
- **Communication**: UART interface at 9600 baud
- **Library**: TinyGPS++ for NMEA sentence parsing
- **Accuracy**: Target 5-meter accuracy with satellite fix
- **Timeout**: 30-second maximum wait for GPS fix
- **Fallback**: Log without coordinates if GPS unavailable

### Data Storage System
- **Primary Storage**: MicroSD card (8GB minimum recommended)
- **File System**: FAT32 for cross-platform compatibility
- **Log Format**: CSV files with daily rotation
- **Image Storage**: JPEG files organized in daily folders
- **Backup Strategy**: Duplicate critical data to ESP32 internal flash
- **File Naming**: Timestamp-based naming for chronological organization

### Power Management System
- **Battery**: 18650 Li-ion battery (3000mAh minimum)
- **Sleep Modes**: Deep sleep when no activity detected
- **Wake Triggers**: Motion sensor interrupt or timer-based wake
- **Voltage Monitoring**: ADC monitoring of battery voltage
- **Low Power Optimization**: Disable unnecessary peripherals during sleep
- **Solar Charging**: Optional solar panel integration for extended operation

### Web Configuration Interface
- **Protocol**: HTTP server on ESP32 WiFi access point
- **Interface**: Simple HTML forms for parameter adjustment
- **Configuration Options**:
  - Detection sensitivity thresholds
  - Sleep/wake intervals
  - Image quality settings
  - GPS timeout values
  - Storage management options
- **Status Display**: Battery level, storage usage, recent detections
- **Security**: Basic authentication for configuration access

## Data Models

### Bird Detection Record
```cpp
struct BirdDetection {
    uint32_t timestamp;           // Unix timestamp
    char species[32];             // Species name or "unidentified"
    uint8_t confidence;           // Confidence percentage (0-100)
    float latitude;               // GPS latitude (-90 to 90)
    float longitude;              // GPS longitude (-180 to 180)
    char image_filename[64];      // Associated image file
    uint8_t gps_available;        // GPS fix status (0/1)
    uint16_t battery_voltage;     // Battery voltage in mV
};
```

### System Configuration
```cpp
struct SystemConfig {
    uint8_t detection_sensitivity;    // Motion detection threshold (0-255)
    uint16_t sleep_interval;          // Sleep duration in seconds
    uint8_t image_quality;            // JPEG quality (10-100)
    uint16_t gps_timeout;             // GPS fix timeout in seconds
    uint8_t confidence_threshold;     // Minimum confidence for species ID
    char wifi_ssid[32];               // WiFi network name
    char wifi_password[64];           // WiFi password
};
```

### GPS Data Structure
```cpp
struct GPSData {
    float latitude;
    float longitude;
    float altitude;
    uint8_t satellites;
    uint8_t fix_quality;
    uint32_t timestamp;
    bool valid;
};
```

Now I'll use the prework tool to analyze the acceptance criteria for testability before writing the correctness properties.

## Correctness Properties

*A property is a characteristic or behavior that should hold true across all valid executions of a system—essentially, a formal statement about what the system should do. Properties serve as the bridge between human-readable specifications and machine-verifiable correctness guarantees.*

### Property 1: Detection and Processing Timing
*For any* bird detection or image capture operation, the system should complete the operation within the specified time limits (2 seconds for detection, 1 second for capture)
**Validates: Requirements 1.1, 2.1**

### Property 2: Species Identification Workflow
*For any* detected bird, the species identification process should be triggered and either produce a classification result or fallback to "unidentified bird" based on confidence threshold
**Validates: Requirements 1.2, 1.4**

### Property 3: Successful Detection Workflow
*For any* successful bird identification, both logging and screenshot capture operations should be initiated
**Validates: Requirements 1.3**

### Property 4: File Format and Naming Consistency
*For any* saved file (images or logs), the file should follow the specified format (JPEG for images, CSV for logs) and naming convention (timestamp-based for images, date-based for logs)
**Validates: Requirements 2.2, 3.4, 5.3, 5.4**

### Property 5: Adaptive Image Compression
*For any* screenshot capture when storage is limited, image compression should be applied while maintaining acceptable quality
**Validates: Requirements 2.3**

### Property 6: Continuous Capture Behavior
*For any* bird that remains in view for more than 3 seconds, multiple image captures should occur
**Validates: Requirements 2.4**

### Property 7: Timestamp Precision
*For any* logged bird encounter, the timestamp should be recorded with millisecond precision
**Validates: Requirements 3.1**

### Property 8: GPS Fallback Handling
*For any* bird detection when GPS is unavailable, the encounter should be logged with timestamp only and location marked as "GPS_UNAVAILABLE"
**Validates: Requirements 3.3**

### Property 9: Storage Management
*For any* storage system reaching 90% capacity, the oldest entries should be overwritten to maintain continuous operation
**Validates: Requirements 3.5**

### Property 10: Power Management State Transitions
*For any* power management event (no motion for 30 seconds, low battery, external power connection), the system should transition to the appropriate power state and log the change
**Validates: Requirements 4.1, 4.3, 4.5**

### Property 11: Periodic Wake Behavior
*For any* sleep period, the system should wake every 5 minutes to check for activity
**Validates: Requirements 4.2**

### Property 12: SD Card Resilience
*For any* SD card removal and reinsertion event, the system should detect the change and resume normal operation
**Validates: Requirements 5.2**

### Property 13: Error Handling and Logging
*For any* system error (capture failure, data corruption, general errors), the error should be logged with timestamp and the system should continue operation
**Validates: Requirements 2.5, 5.5, 6.4**

### Property 14: Configuration Interface Functionality
*For any* web interface interaction, users should be able to view system status and modify configuration parameters, with changes persisted across power cycles
**Validates: Requirements 6.2, 6.3, 6.5**

## Error Handling

### Camera Module Errors
- **Frame Capture Failure**: Log error, retry up to 3 times, continue with next detection cycle
- **Memory Allocation Failure**: Free unused buffers, reduce image quality temporarily, log warning
- **Camera Initialization Failure**: Attempt re-initialization, enter safe mode if persistent

### GPS Module Errors
- **No Satellite Fix**: Continue operation with GPS_UNAVAILABLE flag, retry periodically
- **Communication Timeout**: Reset GPS module, log communication error
- **Invalid NMEA Data**: Discard corrupted sentences, continue parsing next data

### Storage System Errors
- **SD Card Full**: Implement circular buffer, overwrite oldest files
- **SD Card Corruption**: Attempt file system repair, create new log files
- **Write Failure**: Retry write operation, fall back to internal flash storage

### Machine Learning Errors
- **Model Loading Failure**: Use fallback generic bird detection, log model error
- **Inference Timeout**: Skip species identification, log as "unidentified bird"
- **Memory Insufficient**: Reduce image resolution, retry inference

### Power Management Errors
- **Battery Critical**: Enter emergency shutdown mode, save critical data
- **Voltage Monitoring Failure**: Use default power management, log sensor error
- **Sleep Mode Failure**: Continue normal operation, increase monitoring frequency

### Network and Configuration Errors
- **WiFi Connection Failure**: Continue offline operation, retry connection periodically
- **Web Server Failure**: Restart web service, maintain core functionality
- **Configuration Corruption**: Load default settings, log configuration reset

## Testing Strategy

### Dual Testing Approach
The ESP32 Bird Tracker will employ both unit testing and property-based testing to ensure comprehensive coverage and correctness validation.

**Unit Tests** will focus on:
- Specific examples of bird detection scenarios
- Edge cases like low light conditions, partial bird visibility
- Error conditions such as SD card removal, GPS signal loss
- Integration points between hardware modules and software components
- Specific configuration parameter validation

**Property-Based Tests** will focus on:
- Universal properties that hold across all system inputs and states
- Comprehensive input coverage through randomized test data generation
- Timing and performance properties under various load conditions
- Data format consistency across different operational scenarios

### Property-Based Testing Configuration
- **Framework**: Custom property testing framework adapted for ESP32 constraints
- **Test Iterations**: Minimum 100 iterations per property test to ensure statistical confidence
- **Test Environment**: Hardware-in-the-loop testing with actual ESP32-CAM modules
- **Test Data Generation**: Synthetic image generation and GPS coordinate simulation
- **Performance Monitoring**: Real-time monitoring of memory usage and execution timing

### Test Tagging Format
Each property-based test will be tagged with a comment referencing its design document property:
```cpp
// Feature: esp32-bird-tracker, Property 1: Detection and Processing Timing
// Feature: esp32-bird-tracker, Property 4: File Format and Naming Consistency
```

### Hardware Testing Requirements
- **Camera Module Testing**: Various lighting conditions, different bird sizes and positions
- **GPS Module Testing**: Indoor/outdoor scenarios, signal obstruction simulation
- **Storage Testing**: Different SD card types, capacity limits, corruption scenarios
- **Power Testing**: Battery discharge curves, solar charging integration
- **Environmental Testing**: Temperature ranges, humidity effects, vibration resistance

### Integration Testing Strategy
- **End-to-End Workflows**: Complete bird detection to data logging cycles
- **Multi-Component Interaction**: Camera + GPS + Storage coordination
- **Long-Duration Testing**: 24-hour continuous operation validation
- **Field Testing**: Real-world deployment scenarios with actual bird encounters
- **Performance Benchmarking**: Memory usage, power consumption, detection accuracy metrics