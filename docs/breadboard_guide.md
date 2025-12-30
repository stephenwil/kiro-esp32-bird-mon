# ESP32 Bird Tracker - Breadboard Wiring Guide

## Quick Reference Wiring Table

| ESP32-CAM Pin | Function | Connect To | Wire Color | Notes |
|---------------|----------|------------|------------|-------|
| **Power Pins** |
| 3.3V | Power Output | All VCC pins | Red | Power distribution |
| GND | Ground | All GND pins | Black | Common ground |
| 5V | Power Input | Battery +/External + | Red | Power input |
| **GPS Module (NEO-8M)** |
| GPIO16 | UART RX | GPS TX | Yellow | ESP32 receives GPS data |
| GPIO17 | UART TX | GPS RX | Orange | ESP32 sends commands |
| **SD Card Module** |
| GPIO13 | SPI CS | SD CS | Blue | Chip select |
| GPIO15 | SPI MOSI | SD MOSI | Green | Data to SD card |
| GPIO2 | SPI MISO | SD MISO | Purple | Data from SD card |
| GPIO14 | SPI SCK | SD SCK | White | SPI clock |
| **Power Management** |
| GPIO33 | ADC Input | Voltage Divider | Brown | Battery monitoring |
| GPIO12 | Digital Input | External Power Detect | Gray | Power source detection |
| GPIO4 | Digital Output | LED Anode (via 220Ω) | Pink | Status indicator |

## Step-by-Step Breadboard Assembly

### Step 1: Power Rail Setup

```
Breadboard Power Rails (Side View)
┌─────────────────────────────────────────────────────────────┐
│ +  +  +  +  +  +  +  +  +  +  +  +  +  +  +  +  +  +  +  + │ ← Red Rail (3.3V)
│                                                             │
│ -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  - │ ← Black Rail (GND)
└─────────────────────────────────────────────────────────────┘

Instructions:
1. Connect ESP32-CAM 3.3V pin to red power rail
2. Connect ESP32-CAM GND pin to black power rail
3. Use jumper wires to distribute power to all modules
```

### Step 2: ESP32-CAM Placement

```
ESP32-CAM Module Placement (Top View)
┌─────────────────────────────────────────────────────────────┐
│                                                             │
│  a b c d e f g h i j   k l m n o p q r s t                 │
│ ┌─┬─┬─┬─┬─┬─┬─┬─┬─┬─┐ ┌─┬─┬─┬─┬─┬─┬─┬─┬─┬─┐                │
│1│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│2│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│3│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│4│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│5│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│6│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│7│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│8│G│G│G│5│3│G│G│G│G│G│ │G│G│G│G│G│G│G│G│G│G│ ESP32-CAM      │
│ │N│P│P│V│.│P│P│P│P│P│ │P│P│P│P│P│P│P│P│P│N│ Module         │
│ │D│I│I│ │3│I│I│I│I│I│ │I│I│I│I│I│I│I│I│I│D│ (Pins Down)    │
│ │ │O│O│ │V│O│O│O│O│O│ │O│O│O│O│O│O│O│O│O│ │                │
│ │ │1│1│ │ │1│1│1│1│1│ │1│1│1│1│1│1│1│1│1│ │                │
│ │ │6│7│ │ │3│5│2│4│2│ │4│3│9│8│1│6│5│4│2│ │                │
│ └─┴─┴─┴─┴─┴─┴─┴─┴─┴─┘ └─┴─┴─┴─┴─┴─┴─┴─┴─┴─┘                │
│9│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ └─┴─┴─┴─┴─┴─┴─┴─┴─┴─┘ └─┴─┴─┴─┴─┴─┴─┴─┴─┴─┘                │
│                                                             │
└─────────────────────────────────────────────────────────────┘

Instructions:
1. Place ESP32-CAM module across the center gap (rows 8-9)
2. Ensure pins are properly seated in breadboard holes
3. Camera should face upward for proper operation
```

### Step 3: GPS Module Connection

```
GPS Module Wiring (NEO-8M)
┌─────────────────────────────────────────────────────────────┐
│                     GPS Module                              │
│                 ┌─────────────────┐                         │
│                 │ VCC GND TX  RX  │                         │
│                 │  │   │   │   │  │                         │
│                 └──┼───┼───┼───┼──┘                         │
│                    │   │   │   │                            │
│  a b c d e f g h i j   k l m n o p q r s t                 │
│ ┌─┬─┬─┬─┬─┬─┬─┬─┬─┬─┐ ┌─┬─┬─┬─┬─┬─┬─┬─┬─┬─┐                │
│1│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│2│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│3│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│4│ │ │ │ │V│G│T│R│ │ │ │ │ │ │ │ │ │ │ │ │ │ GPS Module     │
│ │ │ │ │ │C│N│X│X│ │ │ │ │ │ │ │ │ │ │ │ │ │ (Pins Down)    │
│ │ │ │ │ │C│D│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│5│ │ │ │ ││ ││ ││ ││ │ │ │ │ │ │ │ │ │ │ │ │                │
│ │ │ │ │ │└─┼┘ │└─┼┘ │ │ │ │ │ │ │ │ │ │ │ │                │
│ │ │ │ │ │  │  │  │  │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ │ │ │ │ │  │  │  │  │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ │ │ │ │ │  │  │  │  │ │ │ │ │ │ │ │ │ │ │ │ │                │
│8│G│G│G│5│3│G│G│G│G│G│ │G│G│G│G│G│G│G│G│G│G│ ESP32-CAM      │
│ │N│P│P│V│.│P│P│P│P│P│ │P│P│P│P│P│P│P│P│P│N│                │
│ │D│I│I│ │3│I│I│I│I│I│ │I│I│I│I│I│I│I│I│I│D│                │
│ │ │O│O│ │V│O│O│O│O│O│ │O│O│O│O│O│O│O│O│O│ │                │
│ │ │1│1│ │ │1│1│1│1│1│ │1│1│1│1│1│1│1│1│1│ │                │
│ │ │6│7│ │ │3│5│2│4│2│ │4│3│9│8│1│6│5│4│2│ │                │
│ └─┴─┴─┴─┴─┴─┴─┴─┴─┴─┘ └─┴─┴─┴─┴─┴─┴─┴─┴─┴─┘                │
│                    │     │     │     │                      │
│                    │     │     │     │                      │
│                    └─────┼─────┼─────┼──────── To Power Rails│
│                          │     │     │                      │
│                          │     │     └──────── GPIO17 (TX)  │
│                          │     └────────────── GPIO16 (RX)  │
│                          └──────────────────── GND          │
└─────────────────────────────────────────────────────────────┘

Wire Connections:
- GPS VCC (e4) → Red power rail (3.3V)
- GPS GND (f4) → Black power rail (GND)  
- GPS TX (g4) → ESP32 GPIO16 (b8) - Yellow wire
- GPS RX (h4) → ESP32 GPIO17 (c8) - Orange wire
```

### Step 4: SD Card Module Connection

```
SD Card Module Wiring
┌─────────────────────────────────────────────────────────────┐
│                   SD Card Module                            │
│               ┌─────────────────────────┐                   │
│               │ CS MOSI MISO SCK VCC GND│                   │
│               │ │   │    │   │   │   │  │                   │
│               └─┼───┼────┼───┼───┼───┼──┘                   │
│                 │   │    │   │   │   │                      │
│  a b c d e f g h i j   k l m n o p q r s t                 │
│ ┌─┬─┬─┬─┬─┬─┬─┬─┬─┬─┐ ┌─┬─┬─┬─┬─┬─┬─┬─┬─┬─┐                │
│1│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│2│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│3│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│4│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│5│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│6│C│M│M│S│V│G│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ SD Card Module │
│ │S│O│I│C│C│N│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ (Pins Down)    │
│ │ │S│S│K│C│D│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ │ │I│O│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│7││ ││ ││ ││ ││ ││ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ │└─┼┘ │└─┼┘ │└─┼┘ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ │  │  │  │  │  │  │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│8│G│G│G│5│3│G│G│G│G│G│ │G│G│G│G│G│G│G│G│G│G│ ESP32-CAM      │
│ │N│P│P│V│.│P│P│P│P│P│ │P│P│P│P│P│P│P│P│P│N│                │
│ │D│I│I│ │3│I│I│I│I│I│ │I│I│I│I│I│I│I│I│I│D│                │
│ │ │O│O│ │V│O│O│O│O│O│ │O│O│O│O│O│O│O│O│O│ │                │
│ │ │1│1│ │ │1│1│1│1│1│ │1│1│1│1│1│1│1│1│1│ │                │
│ │ │6│7│ │ │3│5│2│4│2│ │4│3│9│8│1│6│5│4│2│ │                │
│ └─┴─┴─┴─┴─┴─┴─┴─┴─┴─┘ └─┴─┴─┴─┴─┴─┴─┴─┴─┴─┘                │
│   │   │   │   │   │                                         │
│   │   │   │   │   └──────────────────────── To Power Rails │
│   │   │   │   └──────────────────────────── To Power Rails │
│   │   │   └──────────────────────────────── GPIO14 (SCK)   │
│   │   └──────────────────────────────────── GPIO2 (MISO)   │
│   └──────────────────────────────────────── GPIO15 (MOSI)  │
│   └──────────────────────────────────────── GPIO13 (CS)    │
└─────────────────────────────────────────────────────────────┘

Wire Connections:
- SD CS (a6) → ESP32 GPIO13 (f8) - Blue wire
- SD MOSI (b6) → ESP32 GPIO15 (g8) - Green wire  
- SD MISO (c6) → ESP32 GPIO2 (i8) - Purple wire
- SD SCK (d6) → ESP32 GPIO14 (j8) - White wire
- SD VCC (e6) → Red power rail (3.3V)
- SD GND (f6) → Black power rail (GND)
```

### Step 5: Battery Monitoring Circuit

```
Battery Monitoring Voltage Divider
┌─────────────────────────────────────────────────────────────┐
│                                                             │
│  Battery Pack                    Voltage Divider            │
│  ┌─────────────┐                ┌─────────────────┐         │
│  │             │                │                 │         │
│  │ 18650 Cell  │                │   R1 (10kΩ)    │         │
│  │ 3.7V-4.2V   │                │       │         │         │
│  │ 3000mAh     │                │       │         │         │
│  │             │                │   ┌───┴───┐     │         │
│  │    BAT+     │────────────────┤   │       │     │         │
│  │             │                │   │ 10kΩ  │     │         │
│  │             │                │   │       │     │         │
│  │             │                │   └───┬───┘     │         │
│  │             │                │       │         │         │
│  │             │                │       ├─────────┼─────────┤
│  │             │                │   ┌───┴───┐     │         │
│  │             │                │   │       │     │         │
│  │    BAT-     │────────────────┤   │ 10kΩ  │     │         │
│  │             │                │   │  R2   │     │         │
│  │             │                │   │       │     │         │
│  └─────────────┘                │   └───┬───┘     │         │
│                                  │       │         │         │
│                                  └───────┼─────────┘         │
│                                          │                   │
│  a b c d e f g h i j   k l m n o p q r s t                 │
│ ┌─┬─┬─┬─┬─┬─┬─┬─┬─┬─┐ ┌─┬─┬─┬─┬─┬─┬─┬─┬─┬─┐                │
│1│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│2│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│3│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│4│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│5│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│6│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│7│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│8│G│G│G│5│3│G│G│G│G│G│ │G│G│G│G│G│G│G│G│G│G│ ESP32-CAM      │
│ │N│P│P│V│.│P│P│P│P│P│ │P│P│P│P│P│P│P│P│P│N│                │
│ │D│I│I│ │3│I│I│I│I│I│ │I│I│I│I│I│I│I│I│I│D│                │
│ │ │O│O│ │V│O│O│O│O│O│ │O│O│O│O│O│O│O│O│O│ │                │
│ │ │1│1│ │ │1│1│1│1│1│ │1│1│1│1│1│1│1│1│1│ │                │
│ │ │6│7│ │ │3│5│2│4│2│ │4│3│9│8│1│6│5│4│2│ │                │
│ └─┴─┴─┴─┴─┴─┴─┴─┴─┴─┘ └─┴─┴─┴─┴─┴─┴─┴─┴─┴─┘                │
│                      │                                      │
│                      └──────────────────── GPIO33 (ADC)    │
└─────────────────────────────────────────────────────────────┘

Voltage Divider Calculation:
- Input: 3.7V - 4.2V (battery voltage)
- Output: 1.85V - 2.1V (half of battery voltage)
- R1 = R2 = 10kΩ (equal division)
- ADC reads: (Battery Voltage × 0.5)
- To get actual battery voltage: ADC_Reading × 2
```

### Step 6: Status LED Circuit

```
Status LED Circuit
┌─────────────────────────────────────────────────────────────┐
│                                                             │
│                     Status LED                              │
│                 ┌─────────────────┐                         │
│                 │                 │                         │
│                 │    [LED]        │                         │
│                 │   Anode Cathode │                         │
│                 │     │      │    │                         │
│                 └─────┼──────┼────┘                         │
│                       │      │                              │
│                    220Ω      │                              │
│                   Resistor   │                              │
│                       │      │                              │
│  a b c d e f g h i j   k l m n o p q r s t                 │
│ ┌─┬─┬─┬─┬─┬─┬─┬─┬─┬─┐ ┌─┬─┬─┬─┬─┬─┬─┬─┬─┬─┐                │
│1│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│2│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│3│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│4│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│5│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│6│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│7│ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │                │
│ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤ ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤                │
│8│G│G│G│5│3│G│G│G│G│G│ │G│G│G│G│G│G│G│G│G│G│ ESP32-CAM      │
│ │N│P│P│V│.│P│P│P│P│P│ │P│P│P│P│P│P│P│P│P│N│                │
│ │D│I│I│ │3│I│I│I│I│I│ │I│I│I│I│I│I│I│I│I│D│                │
│ │ │O│O│ │V│O│O│O│O│O│ │O│O│O│O│O│O│O│O│O│ │                │
│ │ │1│1│ │ │1│1│1│1│1│ │1│1│1│1│1│1│1│1│1│ │                │
│ │ │6│7│ │ │3│5│2│4│2│ │4│3│9│8│1│6│5│4│2│ │                │
│ └─┴─┴─┴─┴─┴─┴─┴─┴─┴─┘ └─┴─┴─┴─┴─┴─┴─┴─┴─┴─┘                │
│                                        │                    │
│                                        └──── GPIO4 (LED)   │
│                                                             │
└─────────────────────────────────────────────────────────────┘

LED Connection:
- GPIO4 → 220Ω Resistor → LED Anode (longer leg)
- LED Cathode (shorter leg) → GND (black power rail)
- LED will indicate system status and power state
```

## Complete Breadboard Assembly Checklist

### Pre-Assembly Checklist
- [ ] ESP32-CAM module with camera attached
- [ ] NEO-8M GPS module with antenna
- [ ] MicroSD card module with formatted card
- [ ] 18650 battery pack or external 5V power supply
- [ ] Breadboard (half-size or full-size)
- [ ] Jumper wires (male-to-male, various colors)
- [ ] Resistors: 2× 10kΩ, 1× 220Ω
- [ ] LED (any color)
- [ ] Multimeter for testing

### Assembly Steps
1. [ ] Set up power rails on breadboard
2. [ ] Place ESP32-CAM module across center gap
3. [ ] Connect power distribution (3.3V and GND)
4. [ ] Wire GPS module (4 connections)
5. [ ] Wire SD card module (6 connections)
6. [ ] Install battery monitoring circuit
7. [ ] Connect status LED with resistor
8. [ ] Verify all connections with multimeter
9. [ ] Connect power source (battery or external)
10. [ ] Test system initialization

### Testing Procedure
1. **Power Test**: Verify 3.3V on power rails
2. **GPS Test**: Check for NMEA data on serial monitor
3. **SD Test**: Verify card detection and file creation
4. **Camera Test**: Capture test image
5. **Battery Test**: Read ADC values for battery monitoring
6. **LED Test**: Verify status LED operation

### Common Issues and Solutions
- **No power**: Check battery connections and voltage
- **GPS no data**: Ensure antenna connection and clear sky view
- **SD card errors**: Format card as FAT32, check connections
- **Camera fails**: Verify PSRAM enabled, check ribbon cable
- **Erratic behavior**: Add decoupling capacitors, check ground connections

This breadboard guide provides a complete step-by-step assembly process for prototyping the ESP32 Bird Tracker system.