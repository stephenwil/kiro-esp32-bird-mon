# ESP32 Bird Tracker - System Block Diagram

## System Architecture Diagram

```mermaid
graph TB
    subgraph "Power System"
        BAT[18650 Battery<br/>3.7V-4.2V<br/>3000mAh]
        EXT[External Power<br/>5V/2A<br/>Optional]
        VD[Voltage Divider<br/>R1: 10kΩ<br/>R2: 10kΩ]
        LED[Status LED<br/>220Ω Resistor]
    end
    
    subgraph "ESP32-CAM Module"
        ESP[ESP32-S Processor<br/>240MHz Dual Core]
        CAM[OV2640 Camera<br/>2MP UXGA]
        PSRAM[PSRAM<br/>4MB External]
        WIFI[WiFi/Bluetooth<br/>802.11 b/g/n]
    end
    
    subgraph "Sensors & Storage"
        GPS[NEO-8M GPS<br/>UART Interface<br/>External Antenna]
        SD[MicroSD Module<br/>SPI Interface<br/>8GB+ Card]
        PIR[PIR Sensor<br/>Optional<br/>Motion Detection]
    end
    
    subgraph "GPIO Connections"
        GPIO16[GPIO16<br/>GPS RX]
        GPIO17[GPIO17<br/>GPS TX]
        GPIO13[GPIO13<br/>SD CS/PIR]
        GPIO15[GPIO15<br/>SD MOSI]
        GPIO2[GPIO2<br/>SD MISO]
        GPIO14[GPIO14<br/>SD SCK]
        GPIO33[GPIO33<br/>Battery ADC]
        GPIO12[GPIO12<br/>Ext Power]
        GPIO4[GPIO4<br/>Status LED]
    end
    
    %% Power connections
    BAT --> ESP
    EXT --> ESP
    BAT --> VD
    VD --> GPIO33
    EXT --> GPIO12
    ESP --> LED
    GPIO4 --> LED
    
    %% Camera connections (internal)
    ESP -.-> CAM
    ESP -.-> PSRAM
    ESP -.-> WIFI
    
    %% GPS connections
    ESP --> GPIO16
    ESP --> GPIO17
    GPIO16 --> GPS
    GPIO17 --> GPS
    
    %% SD Card connections
    ESP --> GPIO13
    ESP --> GPIO15
    ESP --> GPIO2
    ESP --> GPIO14
    GPIO13 --> SD
    GPIO15 --> SD
    GPIO2 --> SD
    GPIO14 --> SD
    
    %% Optional PIR
    GPIO13 -.-> PIR
    
    %% Power distribution
    ESP --> GPS
    ESP --> SD
    ESP --> PIR
    
    classDef powerClass fill:#ffcccc
    classDef processorClass fill:#ccffcc
    classDef sensorClass fill:#ccccff
    classDef gpioClass fill:#ffffcc
    
    class BAT,EXT,VD,LED powerClass
    class ESP,CAM,PSRAM,WIFI processorClass
    class GPS,SD,PIR sensorClass
    class GPIO16,GPIO17,GPIO13,GPIO15,GPIO2,GPIO14,GPIO33,GPIO12,GPIO4 gpioClass
```

## Detailed Connection Diagram

```mermaid
graph LR
    subgraph "ESP32-CAM Pinout"
        ESP32[ESP32-CAM<br/>AI Thinker]
        
        subgraph "Power Pins"
            VCC[3.3V]
            GND[GND]
            VIN[5V Input]
        end
        
        subgraph "Camera Pins"
            XCLK[GPIO0 - XCLK]
            SIOD[GPIO26 - SDA]
            SIOC[GPIO27 - SCL]
            VSYNC[GPIO25 - VSYNC]
            HREF[GPIO23 - HREF]
            PCLK[GPIO22 - PCLK]
            D0[GPIO5 - D0]
            D1[GPIO18 - D1]
            D2[GPIO19 - D2]
            D3[GPIO21 - D3]
            D4[GPIO36 - D4]
            D5[GPIO39 - D5]
            D6[GPIO34 - D6]
            D7[GPIO35 - D7]
            PWDN[GPIO32 - PWDN]
        end
        
        subgraph "Available GPIO"
            G16[GPIO16]
            G17[GPIO17]
            G13[GPIO13]
            G15[GPIO15]
            G2[GPIO2]
            G14[GPIO14]
            G33[GPIO33]
            G12[GPIO12]
            G4[GPIO4]
        end
    end
    
    subgraph "External Components"
        subgraph "GPS Module"
            GPSTX[TX]
            GPSRX[RX]
            GPSVCC[VCC]
            GPSGND[GND]
            ANT[Antenna]
        end
        
        subgraph "SD Card"
            SDCS[CS]
            SDMOSI[MOSI]
            SDMISO[MISO]
            SDSCK[SCK]
            SDVCC[VCC]
            SDGND[GND]
        end
        
        subgraph "Power"
            BATT[Battery +/-]
            EXTPWR[External 5V]
            R1[10kΩ]
            R2[10kΩ]
            LEDRES[220Ω + LED]
        end
    end
    
    %% GPS Connections
    G16 --> GPSTX
    G17 --> GPSRX
    VCC --> GPSVCC
    GND --> GPSGND
    
    %% SD Card Connections
    G13 --> SDCS
    G15 --> SDMOSI
    G2 --> SDMISO
    G14 --> SDSCK
    VCC --> SDVCC
    GND --> SDGND
    
    %% Power Connections
    BATT --> VIN
    EXTPWR --> G12
    BATT --> R1
    R1 --> R2
    R2 --> GND
    R1 --> G33
    G4 --> LEDRES
    LEDRES --> GND
    
    classDef gpioPin fill:#e1f5fe
    classDef powerPin fill:#fff3e0
    classDef cameraPin fill:#f3e5f5
    classDef external fill:#e8f5e8
    
    class G16,G17,G13,G15,G2,G14,G33,G12,G4 gpioPin
    class VCC,GND,VIN powerPin
    class XCLK,SIOD,SIOC,VSYNC,HREF,PCLK,D0,D1,D2,D3,D4,D5,D6,D7,PWDN cameraPin
    class GPSTX,GPSRX,GPSVCC,GPSGND,ANT,SDCS,SDMOSI,SDMISO,SDSCK,SDVCC,SDGND,BATT,EXTPWR,R1,R2,LEDRES external
```

## Signal Flow Diagram

```mermaid
sequenceDiagram
    participant ESP as ESP32-CAM
    participant CAM as Camera
    participant GPS as GPS Module
    participant SD as SD Card
    participant BAT as Battery Monitor
    
    Note over ESP: System Initialization
    ESP->>CAM: Initialize camera
    CAM-->>ESP: Camera ready
    ESP->>GPS: Start GPS acquisition
    ESP->>SD: Mount file system
    SD-->>ESP: File system ready
    ESP->>BAT: Read battery voltage
    BAT-->>ESP: Voltage level
    
    Note over ESP: Main Operation Loop
    loop Bird Detection Cycle
        ESP->>CAM: Capture frame
        CAM-->>ESP: Image data
        ESP->>ESP: Analyze for birds
        
        alt Bird Detected
            ESP->>GPS: Get current location
            GPS-->>ESP: GPS coordinates
            ESP->>CAM: Capture high-res image
            CAM-->>ESP: JPEG image
            ESP->>SD: Save image file
            ESP->>SD: Log detection data
            SD-->>ESP: Write complete
        end
        
        ESP->>BAT: Check battery level
        BAT-->>ESP: Battery status
        
        alt Low Battery
            ESP->>ESP: Enter sleep mode
        end
    end
```

## Power Distribution Network

```mermaid
graph TD
    subgraph "Input Power Sources"
        BATT[18650 Battery<br/>3.7V - 4.2V<br/>3000mAh]
        EXT[External Power<br/>5V / 2A<br/>USB or Barrel Jack]
    end
    
    subgraph "Power Management"
        REG[ESP32-CAM Regulator<br/>AMS1117-3.3V<br/>800mA Max]
        DETECT[Power Source Detection<br/>GPIO12]
        MON[Battery Monitor<br/>Voltage Divider<br/>GPIO33 ADC]
    end
    
    subgraph "3.3V Distribution"
        VCC33[3.3V Rail]
        ESP32[ESP32-S Processor<br/>160-260mA Active<br/>10µA Sleep]
        CAM[OV2640 Camera<br/>60-80mA Active]
        GPSMOD[NEO-8M GPS<br/>45mA Active<br/>1mA Backup]
        SDMOD[SD Card Module<br/>50-200mA Write<br/>0mA Idle]
    end
    
    subgraph "Load Management"
        LED[Status LED<br/>20mA<br/>GPIO4 Control]
        PIR[PIR Sensor<br/>50µA<br/>Optional]
    end
    
    %% Power flow
    BATT --> REG
    EXT --> REG
    REG --> VCC33
    
    %% Monitoring
    BATT --> MON
    EXT --> DETECT
    
    %% Distribution
    VCC33 --> ESP32
    VCC33 --> CAM
    VCC33 --> GPSMOD
    VCC33 --> SDMOD
    VCC33 --> LED
    VCC33 --> PIR
    
    %% Control signals
    ESP32 -.-> CAM
    ESP32 -.-> LED
    ESP32 -.-> PIR
    MON -.-> ESP32
    DETECT -.-> ESP32
    
    classDef inputPower fill:#ffcdd2
    classDef powerMgmt fill:#fff9c4
    classDef distribution fill:#c8e6c9
    classDef loads fill:#e1bee7
    
    class BATT,EXT inputPower
    class REG,DETECT,MON powerMgmt
    class VCC33,ESP32,CAM,GPSMOD,SDMOD distribution
    class LED,PIR loads
```

## PCB Layout Recommendations

```mermaid
graph TB
    subgraph "PCB Layer Stack"
        TOP[Top Layer<br/>Components & Routing]
        GND[Ground Plane<br/>Layer 2]
        PWR[Power Plane<br/>Layer 3]
        BOT[Bottom Layer<br/>Routing & Vias]
    end
    
    subgraph "Component Placement"
        subgraph "High Speed Digital"
            ESP[ESP32-CAM Module<br/>Central Position]
            XTAL[Crystal Oscillator<br/>Close to ESP32]
            PSRAM[PSRAM IC<br/>Adjacent to ESP32]
        end
        
        subgraph "Analog Section"
            BMON[Battery Monitor<br/>Voltage Divider<br/>Away from Digital]
            ADC[ADC Reference<br/>Decoupling]
        end
        
        subgraph "Power Section"
            REG[Voltage Regulator<br/>Heat Dissipation Area]
            CAPS[Power Capacitors<br/>Close to Regulator]
            CONN[Power Connectors<br/>Board Edge]
        end
        
        subgraph "I/O Interfaces"
            GPS[GPS Connector<br/>Board Edge]
            SD[SD Card Socket<br/>Board Edge]
            USB[USB Connector<br/>Programming]
        end
    end
    
    subgraph "Design Rules"
        TRACE[Trace Width<br/>Power: 0.5mm min<br/>Signal: 0.2mm min]
        VIA[Via Size<br/>0.2mm drill<br/>0.4mm pad]
        SPACE[Spacing<br/>0.15mm min<br/>Between traces]
        PLANE[Plane Clearance<br/>0.2mm around vias<br/>0.3mm around pads]
    end
    
    TOP --> GND
    GND --> PWR
    PWR --> BOT
    
    ESP -.-> XTAL
    ESP -.-> PSRAM
    REG -.-> CAPS
    
    classDef layerClass fill:#e3f2fd
    classDef componentClass fill:#f1f8e9
    classDef rulesClass fill:#fff3e0
    
    class TOP,GND,PWR,BOT layerClass
    class ESP,XTAL,PSRAM,BMON,ADC,REG,CAPS,CONN,GPS,SD,USB componentClass
    class TRACE,VIA,SPACE,PLANE rulesClass
```

This comprehensive schematic documentation provides all the necessary information for wiring and assembling the ESP32 Bird Tracker system, including detailed connection diagrams, power distribution, and PCB design recommendations.