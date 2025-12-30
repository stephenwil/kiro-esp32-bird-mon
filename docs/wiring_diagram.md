# ESP32 Bird Tracker - Wiring Diagram and Electrical Schematic

## Overview

This document provides comprehensive wiring diagrams, electrical schematics, and connection specifications for the ESP32 Bird Tracker system. All pin assignments are based on the hardware configuration defined in `src/config/hardware_config.h`.

## Component List

### Main Components
- **ESP32-CAM Module** (AI Thinker) with OV2640 camera
- **NEO-8M GPS Module** with external antenna
- **MicroSD Card Module** (SPI interface)
- **18650 Li-ion Battery Pack** (3000mAh minimum)
- **Status LED** (optional, for power indication)
- **PIR Motion Sensor** (optional, for enhanced detection)

### Supporting Components
- **Voltage Divider Resistors** (for battery monitoring)
  - R1: 10kΩ (high side)
  - R2: 10kΩ (low side)
- **Pull-up Resistors** (if needed)
  - 4.7kΩ for I2C lines (if using I2C sensors)
- **Decoupling Capacitors**
  - 100µF electrolytic (power supply)
  - 0.1µF ceramic (decoupling)
- **Connecting Wires** (22-26 AWG)
- **Breadboard or PCB** for prototyping

## Pin Assignment Summary

### ESP32-CAM Pin Usage

| GPIO | Function | Connected To | Notes |
|------|----------|--------------|-------|
| GPIO0 | Camera XCLK | OV2640 XCLK | Camera clock |
| GPIO2 | SD MISO | SD Card MISO | SPI data in |
| GPIO4 | Status LED | LED Anode | Power indicator |
| GPIO5 | Camera D0 | OV2640 D0 | Camera data |
| GPIO12 | External Power | Power Detect | External power sense |
| GPIO13 | SD CS / PIR | SD Card CS / PIR Out | Chip select / Motion |
| GPIO14 | SD SCK | SD Card SCK | SPI clock |
| GPIO15 | SD MOSI | SD Card MOSI | SPI data out |
| GPIO16 | GPS RX | NEO-8M TX | UART receive |
| GPIO17 | GPS TX | NEO-8M RX | UART transmit |
| GPIO18 | Camera D1 | OV2640 D1 | Camera data |
| GPIO19 | Camera D2 | OV2640 D2 | Camera data |
| GPIO21 | Camera D3 | OV2640 D3 | Camera data |
| GPIO22 | Camera PCLK | OV2640 PCLK | Pixel clock |
| GPIO23 | Camera HREF | OV2640 HREF | Horizontal reference |
| GPIO25 | Camera VSYNC | OV2640 VSYNC | Vertical sync |
| GPIO26 | Camera SDA | OV2640 SDA | I2C data |
| GPIO27 | Camera SCL | OV2640 SCL | I2C clock |
| GPIO32 | Camera PWDN | OV2640 PWDN | Power down |
| GPIO33 | Battery ADC | Voltage Divider | Battery monitoring |
| GPIO34 | Camera D6 | OV2640 D6 | Camera data |
| GPIO35 | Camera D7 | OV2640 D7 | Camera data |
| GPIO36 | Camera D4 | OV2640 D4 | Camera data |
| GPIO39 | Camera D5 | OV2640 D5 | Camera data |

## Detailed Wiring Diagrams

### 1. ESP32-CAM to GPS Module (NEO-8M)

```
ESP32-CAM                    NEO-8M GPS Module
┌─────────────┐             ┌─────────────────┐
│             │             │                 │
│ GPIO16 (RX) │◄────────────┤ TX              │
│ GPIO17 (TX) │─────────────┤ RX              │
│ 3.3V        │─────────────┤ VCC             │
│ GND         │─────────────┤ GND             │
│             │             │                 │
└─────────────┘             └─────────────────┘
                                    │
                                    │ External GPS Antenna
                                    ▼
                            ┌─────────────────┐
                            │   GPS Antenna   │
                            │    (Ceramic)    │
                            └─────────────────┘
```

**Connection Details:**
- **ESP32 GPIO16** → **GPS TX** (3.3V logic level)
- **ESP32 GPIO17** → **GPS RX** (3.3V logic level)
- **ESP32 3.3V** → **GPS VCC** (3.3V power supply)
- **ESP32 GND** → **GPS GND** (common ground)
- **GPS Antenna** → **GPS ANT** (external ceramic antenna recommended)

### 2. ESP32-CAM to SD Card Module

```
ESP32-CAM                    SD Card Module
┌─────────────┐             ┌─────────────────┐
│             │             │                 │
│ GPIO13 (CS) │─────────────┤ CS              │
│ GPIO15(MOSI)│─────────────┤ MOSI            │
│ GPIO2 (MISO)│◄────────────┤ MISO            │
│ GPIO14(SCK) │─────────────┤ SCK             │
│ 3.3V        │─────────────┤ VCC             │
│ GND         │─────────────┤ GND             │
│             │             │                 │
└─────────────┘             └─────────────────┘
                                    │
                                    │ MicroSD Card
                                    ▼
                            ┌─────────────────┐
                            │   MicroSD Card  │
                            │    (8GB+)       │
                            └─────────────────┘
```

**Connection Details:**
- **ESP32 GPIO13** → **SD CS** (SPI chip select)
- **ESP32 GPIO15** → **SD MOSI** (SPI master out, slave in)
- **ESP32 GPIO2** → **SD MISO** (SPI master in, slave out)
- **ESP32 GPIO14** → **SD SCK** (SPI clock)
- **ESP32 3.3V** → **SD VCC** (3.3V power supply)
- **ESP32 GND** → **SD GND** (common ground)

### 3. Power Management and Battery Monitoring

```
18650 Battery Pack           Voltage Divider              ESP32-CAM
┌─────────────┐             ┌─────────────────┐          ┌─────────────┐
│             │             │                 │          │             │
│ BAT+ (4.2V) │─────────────┤ R1 (10kΩ)      │          │             │
│             │             │       │         │          │             │
│             │             │       ├─────────┼──────────┤ GPIO33 (ADC)│
│             │             │ R2 (10kΩ)       │          │             │
│ BAT- (GND)  │─────────────┤       │         │          │             │
│             │             │      GND        │          │ GND         │
└─────────────┘             └─────────────────┘          └─────────────┘
       │                                                        │
       │                    External Power Detection            │
       │                   ┌─────────────────┐                 │
       └───────────────────┤ Power Jack      │─────────────────┤ GPIO12
                           │ (5V/2A)         │                 │
                           └─────────────────┘                 │
                                   │                           │
                                  GND ─────────────────────────┘
```

**Battery Monitoring Circuit:**
- **R1 = 10kΩ** (high side of voltage divider)
- **R2 = 10kΩ** (low side of voltage divider)
- **Voltage at GPIO33** = Battery Voltage × (R2 / (R1 + R2)) = Battery Voltage × 0.5
- **ADC Reading Range**: 0-4095 (12-bit) for 0-3.3V input
- **Battery Voltage Calculation**: ADC_Value × (3.3V / 4095) × 2

### 4. Status LED and Optional PIR Sensor

```
Status LED Circuit           PIR Motion Sensor (Optional)
┌─────────────┐             ┌─────────────────┐
│             │             │                 │
│ ESP32 GPIO4 │─────────────┤ LED Anode       │
│             │      │      │                 │
│             │    220Ω     │                 │
│             │      │      │                 │
│ GND         │─────────────┤ LED Cathode     │
│             │             │                 │
└─────────────┘             └─────────────────┘

                            ┌─────────────────┐
                            │                 │
                            │ PIR VCC         │◄─── 3.3V
                            │ PIR OUT         │◄─── GPIO13*
                            │ PIR GND         │◄─── GND
                            │                 │
                            └─────────────────┘
```

**Notes:**
- *GPIO13 is shared between SD Card CS and PIR sensor
- PIR sensor is optional and requires pin multiplexing or alternative GPIO

## Complete System Schematic

```
                    ESP32 Bird Tracker - Complete System Schematic
                    
    18650 Battery                                External Power (Optional)
    ┌───────────┐                               ┌─────────────────────┐
    │ 3.7V-4.2V │                               │ 5V/2A Power Supply  │
    │   3000mAh  │                               └─────────┬───────────┘
    └─────┬─────┘                                         │
          │                                               │
          │ ┌─────────────────────────────────────────────┼─────────────┐
          │ │                                             │             │
          ├─┤ Power Management                            │             │
          │ │                                             ▼             │
          │ │ ┌─────────────┐  Voltage Divider    ┌─────────────┐      │
          │ │ │   ESP32-CAM │  R1: 10kΩ          │   GPIO12    │      │
          │ │ │             │      │              │ (Ext Power) │      │
          │ │ │   GPIO33    │◄─────┼──────────────┤             │      │
          │ │ │  (ADC/BAT)  │  R2: 10kΩ          └─────────────┘      │
          │ │ │             │      │                                   │
          │ │ │    GND      │◄─────┴──────────────────────────────────┤
          │ │ └─────────────┘                                          │
          │ │                                                          │
          │ │ ┌─────────────┐  Status LED                              │
          │ │ │   GPIO4     │─────┬─220Ω─┬─[LED]─┬─────────────────────┤
          │ │ │ (Status LED)│     │      │       │                     │
          │ │ └─────────────┘     │      │       │                     │
          │ └─────────────────────┼──────┼───────┼─────────────────────┘
          │                       │      │       │
          └───────────────────────┼──────┼───────┼─────────────────────┐
                                  │      │       │                     │
    ┌─────────────────────────────┼──────┼───────┼─────────────────────┤
    │                             │      │       │                     │
    │ ESP32-CAM Module            │      │       │                     │
    │ ┌─────────────────────────┐ │      │       │                     │
    │ │      OV2640 Camera      │ │      │       │                     │
    │ │    (Built-in Module)    │ │      │       │                     │
    │ └─────────────────────────┘ │      │       │                     │
    │                             │      │       │                     │
    │ GPS Interface               │      │       │                     │
    │ ┌─────────────┐            │      │       │                     │
    │ │   GPIO16    │◄───────────┼──────┼───────┼─────────────────────┤
    │ │  (GPS RX)   │            │      │       │                     │
    │ │   GPIO17    │────────────┼──────┼───────┼─────────────────────┤
    │ │  (GPS TX)   │            │      │       │                     │
    │ └─────────────┘            │      │       │                     │
    │                             │      │       │                     │
    │ SD Card Interface           │      │       │                     │
    │ ┌─────────────┐            │      │       │                     │
    │ │   GPIO13    │────────────┼──────┼───────┼─────────────────────┤
    │ │   (SD CS)   │            │      │       │                     │
    │ │   GPIO15    │────────────┼──────┼───────┼─────────────────────┤
    │ │  (SD MOSI)  │            │      │       │                     │
    │ │   GPIO2     │◄───────────┼──────┼───────┼─────────────────────┤
    │ │  (SD MISO)  │            │      │       │                     │
    │ │   GPIO14    │────────────┼──────┼───────┼─────────────────────┤
    │ │   (SD SCK)  │            │      │       │                     │
    │ └─────────────┘            │      │       │                     │
    │                             │      │       │                     │
    │ Power Pins                  │      │       │                     │
    │ ┌─────────────┐            │      │       │                     │
    │ │    3.3V     │────────────┼──────┼───────┼─────────────────────┤
    │ │    GND      │────────────┼──────┼───────┼─────────────────────┤
    │ └─────────────┘            │      │       │                     │
    └─────────────────────────────┼──────┼───────┼─────────────────────┘
                                  │      │       │
    ┌─────────────────────────────┼──────┼───────┼─────────────────────┐
    │                             │      │       │                     │
    │ NEO-8M GPS Module           │      │       │                     │
    │ ┌─────────────┐            │      │       │                     │
    │ │     TX      │────────────┼──────┼───────┼─────────────────────┤
    │ │     RX      │◄───────────┼──────┼───────┼─────────────────────┤
    │ │    VCC      │◄───────────┼──────┼───────┼─────────────────────┤
    │ │    GND      │◄───────────┼──────┼───────┼─────────────────────┤
    │ │    ANT      │◄─── External GPS Antenna                        │
    │ └─────────────┘                                                  │
    └──────────────────────────────────────────────────────────────────┘
                                  │      │       │
    ┌─────────────────────────────┼──────┼───────┼─────────────────────┐
    │                             │      │       │                     │
    │ MicroSD Card Module         │      │       │                     │
    │ ┌─────────────┐            │      │       │                     │
    │ │     CS      │◄───────────┼──────┼───────┼─────────────────────┤
    │ │    MOSI     │◄───────────┼──────┼───────┼─────────────────────┤
    │ │    MISO     │────────────┼──────┼───────┼─────────────────────┤
    │ │    SCK      │◄───────────┼──────┼───────┼─────────────────────┤
    │ │    VCC      │◄───────────┼──────┼───────┼─────────────────────┤
    │ │    GND      │◄───────────┼──────┼───────┼─────────────────────┤
    │ └─────────────┘                                                  │
    │        │                                                         │
    │        ▼                                                         │
    │ ┌─────────────┐                                                  │
    │ │ MicroSD Card│                                                  │
    │ │   (8GB+)    │                                                  │
    │ └─────────────┘                                                  │
    └──────────────────────────────────────────────────────────────────┘
```

## Power Distribution Specifications

### Voltage Levels
- **System Voltage**: 3.3V (regulated by ESP32-CAM onboard regulator)
- **Battery Input**: 3.7V - 4.2V (18650 Li-ion)
- **External Power**: 5V/2A (optional, via micro-USB or barrel jack)
- **Logic Levels**: 3.3V CMOS (all GPIO pins)

### Current Consumption
| Component | Active Current | Sleep Current | Notes |
|-----------|----------------|---------------|-------|
| ESP32-CAM | 160-260mA | 10µA | Depends on WiFi usage |
| OV2640 Camera | 60-80mA | 0µA | When capturing |
| NEO-8M GPS | 45mA | 1mA | Backup mode available |
| SD Card | 50-200mA | 0µA | During write operations |
| Status LED | 20mA | 0mA | When illuminated |
| **Total System** | **335-615mA** | **~11µA** | Typical operation |

### Battery Life Estimation
- **Battery Capacity**: 3000mAh (typical 18650)
- **Active Mode**: 3000mAh ÷ 400mA = 7.5 hours
- **Sleep Mode**: 3000mAh ÷ 0.011mA = ~11 years (theoretical)
- **Mixed Usage**: 8-12 hours (with 90% sleep, 10% active)

## Breadboard Layout Diagram

```
                    Breadboard Layout (Top View)
                    
    Power Rails                                    Component Area
    ┌─────────────┐                              ┌─────────────────────┐
    │ +  -  +  -  │                              │                     │
    │ │  │  │  │  │                              │   ESP32-CAM Module  │
    │ │  │  │  │  │                              │  ┌─────────────────┐│
    │ │  │  │  │  │                              │  │                 ││
    │ │  │  │  │  │                              │  │    [Camera]     ││
    │ │  │  │  │  │                              │  │                 ││
    │ │  │  │  │  │                              │  └─────────────────┘│
    │ │  │  │  │  │                              │                     │
    │ │  │  │  │  │                              └─────────────────────┘
    │ │  │  │  │  │
    │ │  │  │  │  │              ┌─────────────────────────────────────┐
    │ │  │  │  │  │              │                                     │
    │ │  │  │  │  │              │        Breadboard Tie Points       │
    │ │  │  │  │  │              │                                     │
    │ │  │  │  │  │              │  a b c d e   f g h i j              │
    │ │  │  │  │  │              │ ┌─┬─┬─┬─┬─┐ ┌─┬─┬─┬─┬─┐             │
    │ │  │  │  │  │              │1│ │ │ │ │ │ │ │ │ │ │ │             │
    │ │  │  │  │  │              │ ├─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┤             │
    │ │  │  │  │  │              │2│ │ │ │ │ │ │ │ │ │ │ │             │
    │ │  │  │  │  │              │ ├─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┤             │
    │ │  │  │  │  │              │3│G│ │ │ │V│ │ │ │ │ │ │ GPS Module  │
    │ │  │  │  │  │              │ ├─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┤             │
    │ │  │  │  │  │              │4│N│ │ │ │C│ │T│R│ │ │ │             │
    │ │  │  │  │  │              │ ├─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┤             │
    │ │  │  │  │  │              │5│D│ │ │ │C│ │X│X│ │ │ │             │
    │ │  │  │  │  │              │ ├─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┤             │
    │ │  │  │  │  │              │6│ │ │ │ │ │ │ │ │ │ │ │             │
    │ │  │  │  │  │              │ ├─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┤             │
    │ │  │  │  │  │              │7│ │ │ │ │ │ │ │ │ │ │ │             │
    │ │  │  │  │  │              │ ├─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┤             │
    │ │  │  │  │  │              │8│ │ │ │ │ │ │ │ │ │ │ │             │
    │ │  │  │  │  │              │ ├─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┤             │
    │ │  │  │  │  │              │9│ │ │ │ │ │ │ │ │ │ │ │             │
    │ │  │  │  │  │              │ ├─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┤             │
    │ │  │  │  │  │              │0│ │ │ │ │ │ │ │ │ │ │ │             │
    │ │  │  │  │  │              │ └─┴─┴─┴─┴─┘ └─┴─┴─┴─┴─┘             │
    │ │  │  │  │  │              │                                     │
    │ │  │  │  │  │              └─────────────────────────────────────┘
    │ │  │  │  │  │
    │ │  │  │  │  │              ┌─────────────────────────────────────┐
    │ │  │  │  │  │              │                                     │
    │ │  │  │  │  │              │         SD Card Module              │
    │ │  │  │  │  │              │                                     │
    │ │  │  │  │  │              │  ┌─┬─┬─┬─┬─┬─┐                      │
    │ │  │  │  │  │              │  │C│M│M│S│V│G│                      │
    │ │  │  │  │  │              │  │S│O│I│C│C│N│                      │
    │ │  │  │  │  │              │  │ │S│S│K│C│D│                      │
    │ │  │  │  │  │              │  │ │I│O│ │ │ │                      │
    │ │  │  │  │  │              │  └─┴─┴─┴─┴─┴─┘                      │
    │ │  │  │  │  │              │                                     │
    │ │  │  │  │  │              └─────────────────────────────────────┘
    │ │  │  │  │  │
    └─────────────┘

Connection Guide:
- Red power rail (+): Connect to ESP32-CAM 3.3V
- Black power rail (-): Connect to ESP32-CAM GND
- GPS Module: Rows 3-5 (GND, VCC, TX, RX)
- SD Card Module: Connect via jumper wires to ESP32-CAM
- Voltage divider resistors: Use breadboard tie points
- Status LED: Connect with 220Ω current limiting resistor
```

## Assembly Instructions

### Step 1: Prepare the ESP32-CAM
1. Ensure the ESP32-CAM module is properly seated if using a development board
2. Verify the camera module is securely connected
3. Check that PSRAM is enabled in your board configuration

### Step 2: Power Connections
1. Connect the 18650 battery pack to the ESP32-CAM power input
2. Install the voltage divider circuit for battery monitoring
3. Connect the external power detection circuit (optional)
4. Add decoupling capacitors near the power input

### Step 3: GPS Module Connection
1. Connect GPS TX to ESP32 GPIO16 (RX)
2. Connect GPS RX to ESP32 GPIO17 (TX)
3. Connect GPS VCC to ESP32 3.3V
4. Connect GPS GND to ESP32 GND
5. Attach the external GPS antenna

### Step 4: SD Card Module Connection
1. Connect SD CS to ESP32 GPIO13
2. Connect SD MOSI to ESP32 GPIO15
3. Connect SD MISO to ESP32 GPIO2
4. Connect SD SCK to ESP32 GPIO14
5. Connect SD VCC to ESP32 3.3V
6. Connect SD GND to ESP32 GND

### Step 5: Optional Components
1. Connect status LED with 220Ω resistor to GPIO4
2. Install PIR sensor if using motion detection enhancement
3. Add any additional sensors or indicators

### Step 6: Testing and Verification
1. Check all connections with a multimeter
2. Verify power supply voltages (3.3V, GND)
3. Test each module individually before full integration
4. Upload test firmware to verify hardware functionality

## Troubleshooting Guide

### Common Wiring Issues

| Problem | Symptoms | Solution |
|---------|----------|----------|
| No power | ESP32 doesn't boot | Check battery connections, voltage levels |
| Camera fails | Camera init error | Verify camera ribbon cable, PSRAM enabled |
| GPS no fix | No satellite data | Check antenna connection, clear sky view |
| SD card error | File system mount fails | Verify SPI connections, format card as FAT32 |
| Battery not monitored | Incorrect voltage readings | Check voltage divider resistor values |

### Voltage Verification Points
- **ESP32 3.3V pin**: Should read 3.3V ±0.1V
- **Battery voltage**: Should read 3.7V - 4.2V
- **GPIO33 (battery monitor)**: Should read ~1.85V - 2.1V (half of battery voltage)
- **GPS module VCC**: Should read 3.3V ±0.1V
- **SD module VCC**: Should read 3.3V ±0.1V

## Safety Considerations

### Electrical Safety
- Always disconnect power before making wiring changes
- Use appropriate wire gauges for current requirements
- Ensure proper polarity for all connections
- Add fuses for overcurrent protection in permanent installations

### Battery Safety
- Use quality 18650 cells with protection circuits
- Monitor battery temperature during charging
- Implement low-voltage cutoff to prevent over-discharge
- Use appropriate charging circuits for Li-ion batteries

### Environmental Protection
- Use weatherproof enclosures for outdoor deployment
- Protect connections from moisture and corrosion
- Consider temperature effects on battery performance
- Ensure adequate ventilation for heat dissipation

## PCB Design Considerations

For permanent installations, consider designing a custom PCB with:
- Proper ground planes for noise reduction
- Decoupling capacitors for all power inputs
- ESD protection for exposed connectors
- Mounting holes for mechanical stability
- Test points for debugging and maintenance
- Proper trace widths for current carrying capacity

This completes the comprehensive wiring diagram and electrical schematic documentation for the ESP32 Bird Tracker system.