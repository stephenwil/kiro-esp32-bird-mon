# ESP32 Bird Tracker

An autonomous wildlife monitoring system that uses computer vision to detect birds, identifies species using TensorFlow Lite, and logs encounters with GPS coordinates.

## Hardware Requirements

- **ESP32-CAM module** with OV2640 camera sensor
- **NEO-8M GPS module** with external antenna
- **MicroSD card module** (8GB+ recommended)
- **18650 Li-ion battery pack** (3000mAh minimum)
- **Connecting wires and breadboard** for prototyping
- **Optional: PIR motion sensor** for enhanced detection

For detailed component specifications, part numbers, and sourcing information, see [Component Specifications](docs/component_specifications.md).

## Wiring and Assembly

### Quick Pin Reference

| ESP32-CAM Pin | Function | Connect To |
|---------------|----------|------------|
| GPIO16 | GPS RX | NEO-8M TX |
| GPIO17 | GPS TX | NEO-8M RX |
| GPIO13 | SD CS | SD Card CS |
| GPIO15 | SD MOSI | SD Card MOSI |
| GPIO2 | SD MISO | SD Card MISO |
| GPIO14 | SD SCK | SD Card SCK |
| GPIO33 | Battery ADC | Voltage Divider |
| GPIO12 | External Power | Power Detect |
| GPIO4 | Status LED | LED + 220Ω |

### Complete Wiring Documentation

- **[Wiring Diagram](docs/wiring_diagram.md)** - Comprehensive wiring diagrams and electrical schematics
- **[System Schematic](docs/system_schematic.md)** - Block diagrams and signal flow charts  
- **[Breadboard Guide](docs/breadboard_guide.md)** - Step-by-step breadboard assembly instructions

## Pin Connections

### ESP32-CAM to GPS Module (NEO-8M)
- ESP32 GPIO16 → GPS TX
- ESP32 GPIO17 → GPS RX
- ESP32 3.3V → GPS VCC
- ESP32 GND → GPS GND

### ESP32-CAM to SD Card Module
- ESP32 GPIO13 → SD CS
- ESP32 GPIO15 → SD MOSI
- ESP32 GPIO2 → SD MISO
- ESP32 GPIO14 → SD SCK
- ESP32 3.3V → SD VCC
- ESP32 GND → SD GND

### Power Management
- ESP32 GPIO33 → Battery voltage divider (for monitoring)
- ESP32 GPIO12 → External power detection
- ESP32 GPIO4 → Status LED

## Software Setup

### 1. Arduino IDE Configuration

1. Install Arduino IDE (version 1.8.19 or later)
2. Add ESP32 board package:
   - Go to File → Preferences
   - Add this URL to "Additional Board Manager URLs":
     ```
     https://dl.espressif.com/dl/package_esp32_index.json
     ```
   - Go to Tools → Board → Board Manager
   - Search for "ESP32" and install "ESP32 by Espressif Systems"

### 2. Library Installation

Install the following libraries via Tools → Manage Libraries:

- **TinyGPS++** - GPS NMEA parsing
- **ArduinoJson** - JSON configuration handling

### 3. Board Configuration

Select the following settings in Arduino IDE:
- **Board**: "AI Thinker ESP32-CAM"
- **CPU Frequency**: "240MHz (WiFi/BT)"
- **Flash Frequency**: "80MHz"
- **Flash Mode**: "QIO"
- **Partition Scheme**: "Huge APP (3MB No OTA/1MB SPIFFS)"
- **Core Debug Level**: "None"
- **PSRAM**: "Enabled"

### 4. Upload Instructions

1. Connect ESP32-CAM to computer via USB-to-Serial adapter
2. Hold down the BOOT button on ESP32-CAM while powering on
3. Select the correct COM port in Arduino IDE
4. Upload the sketch
5. Press the RESET button after upload completes

## Project Structure

```
esp32_bird_tracker/
├── esp32_bird_tracker.ino          # Main Arduino sketch
├── src/
│   ├── config/
│   │   ├── hardware_config.h        # Pin definitions and hardware constants
│   │   └── system_config.h          # Data structures and system constants
│   ├── drivers/
│   │   ├── camera_driver.h/.cpp     # ESP32-CAM interface
│   │   ├── gps_driver.h/.cpp        # NEO-8M GPS interface
│   │   ├── sd_driver.h/.cpp         # SD card storage interface
│   │   └── power_manager.h/.cpp     # Battery and power management
│   └── core/
│       ├── bird_detector.h/.cpp     # Motion-based bird detection
│       ├── species_identifier.h/.cpp # TensorFlow Lite species ID
│       ├── data_logger.h/.cpp       # CSV data logging
│       └── location_service.h/.cpp  # GPS location management
├── libraries.txt                    # Required library list
└── README.md                       # This file
```

## Features

### Current Implementation
- ✅ Hardware initialization and configuration
- ✅ Camera frame capture and JPEG compression
- ✅ GPS location tracking with NMEA parsing
- ✅ SD card data storage and file management
- ✅ Battery monitoring and power management
- ✅ Motion-based bird detection (basic implementation)
- ✅ CSV data logging with timestamps
- ✅ Error handling and system recovery

### Planned Features
- 🔄 TensorFlow Lite Micro integration for species identification
- 🔄 Advanced computer vision algorithms for bird detection
- 🔄 Web interface for configuration and monitoring
- 🔄 WiFi connectivity for remote access
- 🔄 Deep sleep power optimization
- 🔄 Solar charging support

## Usage

1. **Initial Setup**
   - Insert formatted microSD card
   - Ensure GPS module has clear sky view
   - Connect battery pack
   - Power on the system

2. **Operation**
   - System automatically initializes all components
   - Begins monitoring for bird activity
   - Captures images and logs data when birds are detected
   - Enters sleep mode during periods of inactivity

3. **Data Retrieval**
   - Remove SD card to access logged data
   - CSV files contain detection records with timestamps and GPS coordinates
   - Images are stored in daily folders with timestamp filenames

## Configuration

System parameters can be modified in `src/config/system_config.h`:

- **Detection sensitivity**: Motion detection threshold
- **Sleep intervals**: Power management timing
- **Image quality**: JPEG compression settings
- **GPS timeout**: Maximum wait time for GPS fix
- **Storage limits**: File size and cleanup thresholds

## Troubleshooting

### Common Issues

1. **Camera initialization fails**
   - Check PSRAM is enabled in board configuration
   - Verify camera module connections
   - Try reducing image quality settings

2. **GPS not getting fix**
   - Ensure antenna has clear sky view
   - Check GPS module connections
   - Wait longer for initial fix (can take several minutes)

3. **SD card errors**
   - Format SD card as FAT32
   - Check SD card module connections
   - Verify SD card is not write-protected

4. **Power issues**
   - Check battery voltage (should be > 3.3V)
   - Verify power connections
   - Monitor for brownout detector triggers

### Serial Monitor Output

Enable serial monitoring at 115200 baud to see:
- System initialization status
- Detection events and confidence scores
- GPS fix status and coordinates
- Error messages and diagnostics

## Development Status

This project implements the basic hardware interfaces and system structure. The core bird detection currently uses simplified motion detection algorithms. For production use, the following enhancements are recommended:

1. **Advanced Computer Vision**: Implement sophisticated bird detection algorithms
2. **Machine Learning**: Add trained TensorFlow Lite models for species identification
3. **Field Testing**: Extensive testing in various environmental conditions
4. **Power Optimization**: Fine-tune sleep modes and power consumption
5. **Weatherproofing**: Design appropriate enclosure for outdoor deployment

## Contributing

This project follows a specification-driven development approach. See the `.kiro/specs/esp32-bird-tracker/` directory for detailed requirements, design documentation, and implementation tasks.

## License

This project is provided as-is for educational and research purposes. Please ensure compliance with local wildlife monitoring regulations when deploying in the field.