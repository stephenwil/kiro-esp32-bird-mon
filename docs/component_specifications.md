# ESP32 Bird Tracker - Component Specifications and Bill of Materials

## Bill of Materials (BOM)

### Core Components

| Item | Description | Quantity | Part Number | Estimated Cost | Supplier | Notes |
|------|-------------|----------|-------------|----------------|----------|-------|
| **Main Processing** |
| ESP32-CAM | AI Thinker ESP32-CAM Development Board | 1 | ESP32-CAM | $8-12 | AliExpress, Amazon | Includes OV2640 camera |
| **GPS Module** |
| NEO-8M GPS | u-blox NEO-8M GPS Module | 1 | NEO-8M | $15-25 | SparkFun, Adafruit | With external antenna |
| GPS Antenna | Ceramic GPS Antenna 28dB | 1 | - | $3-5 | Various | uFL connector |
| **Storage** |
| SD Card Module | MicroSD Card Breakout Board | 1 | - | $2-5 | Various | 3.3V compatible |
| MicroSD Card | Class 10 MicroSD Card 8GB+ | 1 | - | $5-10 | SanDisk, Samsung | FAT32 formatted |
| **Power System** |
| 18650 Battery | Protected Li-ion Battery 3000mAh+ | 1-2 | 18650 | $8-15 each | Panasonic, Samsung | Protected circuit |
| Battery Holder | 18650 Battery Holder with leads | 1 | - | $2-5 | Various | Single or dual cell |
| **Passive Components** |
| Resistor 10kΩ | 1/4W Metal Film Resistor | 2 | - | $0.10 each | Mouser, DigiKey | For voltage divider |
| Resistor 220Ω | 1/4W Metal Film Resistor | 1 | - | $0.10 | Mouser, DigiKey | For LED current limit |
| LED | 5mm LED (Red/Green/Blue) | 1 | - | $0.25 | Various | Status indicator |
| Capacitor 100µF | Electrolytic Capacitor 16V | 1 | - | $0.50 | Various | Power supply filtering |
| Capacitor 0.1µF | Ceramic Capacitor 50V | 2-3 | - | $0.10 each | Various | Decoupling |
| **Mechanical** |
| Breadboard | Half-size Breadboard | 1 | - | $3-5 | Various | For prototyping |
| Jumper Wires | Male-to-Male Jumper Wires | 1 pack | - | $3-5 | Various | Various colors |
| Enclosure | Weatherproof Project Box | 1 | - | $10-20 | Hammond, Bud | IP65 rated |

### Optional Components

| Item | Description | Quantity | Part Number | Estimated Cost | Supplier | Notes |
|------|-------------|----------|-------------|----------------|----------|-------|
| PIR Sensor | HC-SR501 PIR Motion Sensor | 1 | HC-SR501 | $2-5 | Various | Enhanced detection |
| Solar Panel | 6V 1W Solar Panel | 1 | - | $10-15 | Various | Extended operation |
| Charge Controller | TP4056 Li-ion Charger Module | 1 | TP4056 | $1-3 | Various | Solar charging |
| External Antenna | WiFi/Bluetooth External Antenna | 1 | - | $5-10 | Various | Better connectivity |
| Temperature Sensor | DS18B20 Temperature Sensor | 1 | DS18B20 | $2-5 | Maxim, Various | Environmental data |

### Tools Required

| Tool | Description | Required | Notes |
|------|-------------|----------|-------|
| Soldering Iron | 25-40W Soldering Iron | Yes | For permanent connections |
| Solder | 60/40 Rosin Core Solder | Yes | 0.6-0.8mm diameter |
| Wire Strippers | 22-30 AWG Wire Strippers | Yes | For jumper wire prep |
| Multimeter | Digital Multimeter | Yes | Voltage/continuity testing |
| Hot Glue Gun | Low-temp Hot Glue Gun | Optional | Strain relief |
| Drill | Variable Speed Drill | Optional | Enclosure mounting holes |

## Detailed Component Specifications

### ESP32-CAM Module (AI Thinker)

**Technical Specifications:**
- **Processor**: ESP32-S (Xtensa dual-core 32-bit LX6, up to 240MHz)
- **Memory**: 520KB SRAM + 4MB PSRAM + 4MB Flash
- **Camera**: OV2640 2MP sensor, up to UXGA (1600×1200)
- **Connectivity**: WiFi 802.11 b/g/n, Bluetooth 4.2 BR/EDR and BLE
- **GPIO**: 9 available GPIO pins (some shared with camera)
- **Power**: 3.3V operation, 5V input via onboard regulator
- **Dimensions**: 40.5mm × 27mm × 4.5mm

**Pin Configuration:**
```
ESP32-CAM Pinout (Top View)
                    ┌─────────────────┐
                    │                 │
                    │    [Camera]     │
                    │                 │
┌───────────────────┼─────────────────┼───────────────────┐
│GND GPIO16 GPIO17 5V 3.3V GPIO13 GPIO15 GPIO2 GPIO14 GPIO12│
└───────────────────┼─────────────────┼───────────────────┘
                    │                 │
                    │   ESP32-CAM     │
                    │                 │
                    └─────────────────┘
```

**Power Consumption:**
- Active (WiFi on): 160-260mA @ 3.3V
- Active (WiFi off): 80-120mA @ 3.3V
- Light sleep: 0.8mA @ 3.3V
- Deep sleep: 10µA @ 3.3V

### NEO-8M GPS Module

**Technical Specifications:**
- **Chipset**: u-blox NEO-8M
- **Channels**: 72 acquisition, 32 tracking
- **Sensitivity**: -167dBm (tracking), -148dBm (acquisition)
- **Accuracy**: 2.5m CEP (50% confidence)
- **Update Rate**: Up to 18Hz (default 1Hz)
- **Cold Start**: 26s (typical)
- **Hot Start**: 1s (typical)
- **Power**: 3.0-3.6V, 45mA (acquisition), 25mA (tracking)
- **Interface**: UART (9600 baud default)
- **Protocols**: NMEA 0183, UBX binary

**Antenna Requirements:**
- **Type**: Active ceramic patch antenna
- **Frequency**: 1575.42MHz (L1 band)
- **Gain**: 28dB typical
- **Connector**: uFL (IPEX)
- **Cable**: RG178 or similar, keep < 1m length

### MicroSD Card Module

**Technical Specifications:**
- **Interface**: SPI (3.3V logic levels)
- **Speed**: Up to 25MHz SPI clock
- **Supported Cards**: MicroSD, MicroSDHC (up to 32GB)
- **File Systems**: FAT16, FAT32
- **Power**: 3.3V, 50-200mA (during write operations)
- **Dimensions**: 15mm × 11mm × 1mm

**SD Card Requirements:**
- **Capacity**: 8GB minimum, 32GB maximum (FAT32 limit)
- **Class**: Class 10 or higher for reliable write performance
- **Format**: FAT32 file system
- **Brands**: SanDisk, Samsung, Kingston (avoid no-name brands)

### 18650 Battery Specifications

**Recommended Batteries:**
- **Panasonic NCR18650B**: 3400mAh, 3.7V nominal, protected
- **Samsung INR18650-30Q**: 3000mAh, 3.7V nominal, high discharge
- **LG MJ1**: 3500mAh, 3.7V nominal, protected

**Battery Requirements:**
- **Protection Circuit**: Built-in over-discharge, over-charge, over-current protection
- **Capacity**: 3000mAh minimum for 8+ hour operation
- **Voltage Range**: 3.0V (cutoff) to 4.2V (full charge)
- **Discharge Rate**: 1C maximum (3A for 3000mAh cell)

**Safety Considerations:**
- Never use unprotected cells in this application
- Monitor cell temperature during charging
- Implement low-voltage cutoff in software (3.3V)
- Use quality charger with CC/CV charging profile

## Sourcing Information

### Recommended Suppliers

**Electronic Components:**
- **Mouser Electronics**: Professional components, excellent documentation
- **DigiKey**: Wide selection, fast shipping, technical support
- **SparkFun**: Hobbyist-friendly, good tutorials and documentation
- **Adafruit**: Quality modules, extensive learning resources

**Development Modules:**
- **AliExpress**: Cost-effective for ESP32-CAM and GPS modules
- **Amazon**: Fast shipping, good for prototyping supplies
- **Banggood**: Alternative source for development boards

**Batteries and Power:**
- **Battery Junction**: Quality 18650 cells, authentic brands
- **IMR Batteries**: Specialized in lithium batteries
- **Local Electronics Stores**: For immediate needs

### Cost Estimation

**Minimum System (Breadboard Prototype):**
- ESP32-CAM: $10
- NEO-8M GPS: $20
- SD Card Module: $3
- MicroSD Card (8GB): $5
- 18650 Battery: $10
- Passive Components: $5
- Breadboard & Wires: $8
- **Total: ~$61**

**Complete System (PCB + Enclosure):**
- All above components: $61
- PCB Manufacturing: $20-50
- Enclosure: $15
- Assembly Hardware: $10
- **Total: ~$106-136**

**Production Quantity (10 units):**
- Component cost reduction: 20-30%
- PCB cost reduction: 60-70%
- **Per-unit cost: ~$75-90**

## Alternative Components

### ESP32-CAM Alternatives
- **ESP32-S3-EYE**: Higher performance, more GPIO pins
- **M5Stack Camera**: Integrated design, easier assembly
- **TTGO T-Camera**: Built-in display, different form factor

### GPS Module Alternatives
- **NEO-6M**: Lower cost, reduced accuracy and sensitivity
- **NEO-9M**: Higher performance, better urban reception
- **ATGM336H**: Chinese alternative, lower cost

### Power Alternatives
- **LiPo Battery**: Lighter weight, custom form factors
- **AA Battery Pack**: Easier sourcing, lower energy density
- **External 5V Supply**: Continuous operation, no battery management

## Quality Considerations

### Component Selection Criteria
1. **Reliability**: Choose components with proven track records
2. **Availability**: Ensure long-term component availability
3. **Documentation**: Select well-documented components
4. **Community Support**: Prefer components with active communities
5. **Cost vs. Performance**: Balance features with budget constraints

### Counterfeit Component Risks
- **ESP32 Modules**: Verify authentic Espressif chips
- **SD Cards**: Use reputable brands, test capacity
- **Batteries**: Only purchase from authorized distributors
- **GPS Modules**: Verify u-blox authenticity markings

### Testing and Validation
- **Incoming Inspection**: Test all components before assembly
- **Functional Testing**: Verify each subsystem independently
- **Integration Testing**: Test complete system operation
- **Environmental Testing**: Validate temperature and humidity ranges
- **Long-term Testing**: Run extended operation tests

This component specification provides comprehensive information for sourcing, selecting, and validating all components needed for the ESP32 Bird Tracker system.