# OpenCluster-STM32

**Open-Source Digital Instrument Cluster Firmware**

![License](https://img.shields.io/badge/license-MIT-blue.svg) ![Platform](https://img.shields.io/badge/platform-STM32-blue.svg) ![Framework](https://img.shields.io/badge/framework-Arduino-green.svg)

![Dashboard Concept](assets/dashboard_concept.png)


## Overview
**OpenCluster-STM32** is a simulation-ready firmware implementation of a modern automotive digital dashboard. Built on the cost-effective STM32F103 (Blue Pill) architecture, it demonstrates real-time rendering of critical vehicle telemetry including vehicle speed, engine RPM, and signaling logic.

It features a high-performance rendering loop optimized for 128x64 OLED displays, non-blocking state management for turn indicators, and analog-to-digital mapping for sensor simulation.

## System Architecture

### Circuit Diagram
![Circuit Diagram](assets/circuit_diagram.png)

## Key Features
- **Visual Telemetry**:
    - **Digital Speedometer**: Scaled 0-240 km/h with smoothing.
    - **RPM Bar Graph**: Dynamic linear gauge with Redline visual alert (>7000 RPM).
- **Active Signaling**:
    - **Turn Indicators**: Non-blocking asynchronous blinking logic for Left/Right signals.
    - **Hazard Support**: Concurrent signal activation capability.
- **Input Simulation**: Analog mapping for Accelerator and Engine Speed sensors.

## Technical Specifications

### Bill of Materials (BOM)
| Component | Qty | Description | Ref |
| :--- | :--- | :--- | :--- |
| **STM32F103C8** | 1 | "Blue Pill" ARM Cortex-M3 MCU | U1 |
| **SSD1306** | 1 | 0.96" I2C OLED Display (128x64) | U2 |
| **Potentiometer** | 2 | 10kΩ Linear (Speed/RPM Sim) | RV1, RV2 |
| **Slide Switch** | 2 | SPDT (Turn Signals) | SW1, SW2 |
| **LED (Green)** | 2 | 3mm/5mm Indicator Lights | D1, D2 |
| **Resistor** | 2 | 330Ω (Current Limiting) | R1, R2 |

### Pin Configuration Map
| Signal | Component | GPIO Pin | Notes |
| :--- | :--- | :--- | :--- |
| **I2C SDA** | OLED Display | PB7 | I2C1 |
| **I2C SCL** | OLED Display | PB6 | I2C1 |
| **Analog In** | Accelerator | PA0 | ADC1_0 |
| **Analog In** | Engine Speed | PA1 | ADC1_1 |
| **Input** | Left Signal Sw | PB12 | Active High |
| **Input** | Right Signal Sw| PB13 | Active High |
| **Output** | Left Indicator | PA8 | Push-Pull |
| **Output** | Right Indicator| PA15 | Push-Pull |

## Deployment & Simulation

### Simulation (Wokwi)
This project is configured for **Wokwi** simulation.
1. Open the project in VS Code w/ Wokwi Extension.
2. Open `diagram.json`.
3. Start Simulation.
4. Use sliders to change Speed/RPM and switches for Turn Signals.

### Physical Build
- Connect the hardware according to the **Pin Configuration Map**.
- Build and Upload using PlatformIO:
  ```bash
  pio run --target upload
  ```

## License
This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
