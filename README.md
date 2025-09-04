# ESP32 Joystick Calibration Tool

[![PlatformIO](https://img.shields.io/badge/PlatformIO-Compatible-orange.svg)](https://platformio.org/)
[![ESP32](https://img.shields.io/badge/ESP32-Compatible-blue.svg)](https://www.espressif.com/en/products/socs/esp32)
[![Arduino](https://img.shields.io/badge/Arduino-Framework-blue.svg)](https://www.arduino.cc/)

An automatic joystick calibration utility for ESP32 microcontrollers that helps you find the precise center values for analog joystick modules. This tool eliminates guesswork by automatically detecting and calculating the optimal calibration values for your specific joystick hardware.

## Features

- **Automatic Center Detection** - Precisely calculates joystick center position through statistical sampling
- **Real-time Calibration** - Live feedback during the calibration process
- **Statistical Accuracy** - Uses 100-sample averaging for reliable center point detection
- **Live Testing** - Immediate validation of calibration results with mapped values
- **Code Generation** - Outputs ready-to-use #define statements for your projects
- **Deadzone Testing** - Built-in deadzone filtering to eliminate joystick drift
- **Serial Monitor Interface** - Easy-to-follow prompts and clear output formatting
- **Plug-and-Play** - Simple hardware setup with standard analog joystick modules

## Table of Contents

- [Requirements](#requirements)
- [Quick Start](#quick-start)
- [Installation](#installation)
- [Hardware Setup](#hardware-setup)
- [Usage](#usage)
- [Understanding the Output](#understanding-the-output)
- [Troubleshooting](#troubleshooting)
- [Project Structure](#project-structure)
- [Contributing](#contributing)

## Requirements

### Hardware
- **ESP32 Development Board** (ESP32 DevKitC, NodeMCU-32S, or compatible)
- **Analog Joystick Module** (2-axis with VRX/VRY outputs)
- **Jumper Wires** (male-to-female for connections)
- **USB Cable** (micro-USB or USB-C depending on your board)
- **Computer** with available USB port

#### Joystick Wiring
```
Joystick Module → ESP32
VCC → 3.3V
GND → GND
VRX → GPIO39 (ADC3)
VRY → GPIO36 (ADC0)
```

### Software
- **Visual Studio Code** (recommended) or any text editor
- **PlatformIO IDE** extension for VS Code
- **Git** for cloning repositories

## Quick Start

1. **Clone this repository**
   ```bash
   git clone https://github.com/TheBIGduke/Joystick-Calibration.git
   cd Joystick-Calibration
   ```

2. **Wire the joystick** to ESP32 according to the wiring diagram

3. **Upload to ESP32** using PlatformIO

4. **Open Serial Monitor** at 9600 baud rate

5. **Follow the calibration prompts** - keep joystick centered when instructed

6. **Copy the generated #define values** to your main project

## Installation

### Step 1: Install Development Environment

#### Option A: Visual Studio Code + PlatformIO (Recommended)

1. **Download and install [Visual Studio Code](https://code.visualstudio.com/)**

2. **Install PlatformIO IDE extension:**
   - Open VS Code
   - Go to Extensions (`Ctrl+Shift+X` / `Cmd+Shift+X`)
   - Search for "PlatformIO IDE"
   - Click "Install"
   - Restart VS Code when prompted

#### Option B: PlatformIO Core CLI

```bash
# Install PlatformIO Core
pip install platformio

# Verify installation
pio --version
```

### Step 2: Setup Project

1. **Clone this repository:**
   ```bash
   git clone https://github.com/TheBIGduke/Joystick-Calibration.git
   cd Joystick-Calibration
   ```

2. **Open in VS Code:**
   - Launch VS Code
   - File → Open Folder
   - Select the `Joystick-Calibration` directory

3. **Wait for PlatformIO to initialize:**
   - PlatformIO will automatically detect the project
   - Dependencies will be installed automatically
   - Check the PlatformIO terminal for completion

## Hardware Setup

### Joystick Module Connection

Connect your analog joystick module to ESP32:

```
Joystick Pin → ESP32 Pin
VCC         → 3.3V
GND         → GND  
VRX         → GPIO39 (ADC3)
VRY         → GPIO36 (ADC0)
```

### Important Notes

- **Use 3.3V power** - ESP32 ADC is designed for 3.3V maximum input
- **Secure connections** - Loose wires can cause erratic readings
- **ADC pins** - GPIO39 and GPIO36 are ADC-only pins, perfect for analog input
- **Ground connection** - Ensure solid ground connection for stable readings

## Usage

### 1. Upload Code to ESP32

#### Using VS Code + PlatformIO:
1. Connect ESP32 via USB
2. Open the `Joystick-Calibration` folder in VS Code
3. Click PlatformIO icon in sidebar
4. Project Tasks → esp32doit-devkit-v1 → General → Upload
5. Monitor progress in terminal

#### Using PlatformIO CLI:
```bash
# Navigate to project directory
cd Joystick-Calibration

# Build the project
pio run

# Upload to device
pio run -t upload

# Monitor serial output
pio device monitor -b 9600
```

### 2. Run Calibration Process

1. **Open Serial Monitor** at 9600 baud rate
2. **Reset ESP32** or power cycle to start calibration
3. **Follow the prompts:**
   - Center your joystick and keep it still
   - Wait for 5-second countdown
   - Keep joystick centered during calibration
   - Observe the calibration results

### 3. Calibration Process

The calibration follows these automatic steps:

```
=== JOYSTICK CALIBRATION ===
Please center your joystick and keep it still...
Calibrating in 5 seconds...
5...
4...
3...
2...
1...
Calibrating... DO NOT MOVE THE JOYSTICK!
..........
Calibration complete!
CENTER_X: 1945
CENTER_Y: 2005

Testing calibration (keep joystick centered):
Raw(1943,2007) -> Mapped(-1,0)
Raw(1947,2003) -> Mapped(1,-1)
...

=== UPDATE YOUR CODE WITH THESE VALUES ===
#define CENTER_X 1945
#define CENTER_Y 2005
===========================================
```

### 4. Live Testing

After calibration, the tool automatically switches to live testing mode:

```
Now testing with live joystick movement...
Move your joystick around to test the calibration:
x = 0, y = 0
x = -45, y = 23
x = 67, y = -89
```

## Understanding the Output

### Calibration Values
- **CENTER_X** - The precise center position for X-axis (VRY pin)
- **CENTER_Y** - The precise center position for Y-axis (VRX pin)
- **Raw readings** - Direct ADC values (0-4095)
- **Mapped values** - Centered and scaled values (-100 to +100 range)

### Live Testing Values
- **x = 0, y = 0** - Joystick is centered (within deadzone)
- **Positive X** - Joystick moved right
- **Negative X** - Joystick moved left  
- **Positive Y** - Joystick moved down
- **Negative Y** - Joystick moved up

### Using the Results

Copy the generated #define values to your main project:

```cpp
// Replace these values with your calibration results
#define CENTER_X 1945  // Your calibrated X center
#define CENTER_Y 2005  // Your calibrated Y center
#define MAX_X 4095
#define MAX_Y 4095

// Example usage in your code
int rawX = analogRead(VRY_PIN);
int rawY = analogRead(VRX_PIN);
int mappedX = (rawX - CENTER_X) * 100 / MAX_X;
int mappedY = (rawY - CENTER_Y) * 100 / MAX_Y;
```

## Troubleshooting

### Common Issues

#### No Serial Output
**Symptoms:** Serial monitor shows nothing
- Verify baud rate is set to 9600
- Check USB cable and connection
- Try different USB port
- Press ESP32 reset button
- Verify correct COM port selection

#### Erratic Joystick Readings
**Symptoms:** Values jump around randomly
- **Check wiring** - Ensure all connections are secure
- **Check power** - Verify 3.3V supply to joystick
- **Ground connection** - Ensure solid ground connection
- **Cable quality** - Try different jumper wires
- **Environmental interference** - Move away from sources of electrical noise

#### Calibration Seems Wrong
**Symptoms:** Mapped values don't center at 0
- **Joystick not centered** - Ensure joystick is physically centered during calibration
- **Mechanical issues** - Check if joystick returns to center properly
- **Re-run calibration** - Reset ESP32 and run calibration again
- **Hardware variation** - Some joysticks have non-standard center positions

#### Upload/Build Errors
**Symptoms:** PlatformIO compilation or upload errors
```bash
# Clean and rebuild
pio run -t clean
pio run

# Update PlatformIO
pio upgrade --dev

# Check device connection
pio device list
```

### Performance Tips

- **Stable surface** - Place joystick on stable surface during calibration
- **Warm-up time** - Let ESP32 run for a minute before calibration for stable readings
- **Multiple calibrations** - Run calibration several times and average the results
- **Document values** - Keep a record of calibration values for different joysticks

## Project Structure

```
Joystick-Calibration/
├── src/
│   └── main.cpp                 # Main calibration code
├── include/                     # (empty directory)
├── lib/                         # (empty directory)
├── test/                        # (empty directory)
├── .vscode/
│   └── extensions.json          # VS Code extensions
├── platformio.ini               # PlatformIO configuration
├── .gitignore                   # Git ignore file
└── README.md                    # This file
```

### Key Files

- **`src/main.cpp`** - Contains the complete calibration logic
- **`platformio.ini`** - PlatformIO project configuration
- **`.vscode/extensions.json`** - Recommended VS Code extensions

## PlatformIO Commands

### Development Commands
```bash
# Build project
pio run

# Build and upload
pio run -t upload

# Clean build files
pio run -t clean

# Monitor serial output
pio device monitor -b 9600

# List connected devices
pio device list

# Update platforms and libraries
pio update
```

## Contributing

We welcome contributions to improve this calibration tool!

### Development Setup
1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Test with actual hardware
5. Submit a pull request

### Ideas for Contributions
- Support for different joystick types
- GUI interface for calibration
- Data logging and analysis
- Multiple joystick support
- Advanced filtering algorithms

---

**Made with care for the ESP32 and Arduino community**
