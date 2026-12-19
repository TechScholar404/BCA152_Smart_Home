
# BCA152 Laboratory 5 - ESP RainMaker Smart Home

## Project Overview

This laboratory implements an IoT-based Smart Home system using
ESP32, ESP-IDF, PlatformIO, and ESP RainMaker.

The system consists of two devices:

- Smart Plug
- Smart Sensor

The Smart Plug allows users to control a connected electrical load
through a physical button or the ESP RainMaker mobile application.

The Smart Sensor monitors environmental conditions and displays
sensor readings through an OLED display and ESP RainMaker.

The project is based on Chapter 9 of Developing IoT Projects
with ESP32, 2nd Edition.

## Objectives

- Implement an ESP32-based Smart Home system.
- Integrate devices with ESP RainMaker.
- Implement physical and remote device control.
- Acquire and display environmental sensor readings.
- Implement Wi-Fi provisioning and reset functionality.
- Explore scheduling, scenes, and OTA firmware updates.
- Apply modular software development.
- Perform unit testing and static code analysis.
- Maintain incremental development using Git and GitHub.

## Hardware Requirements

### Smart Plug

- ESP32-WROOM development board
- Relay module
- LED
- Physical push button
- Jumper wires
- Breadboard
- USB cable
- Low-voltage DC load

### Smart Sensor

- ESP32-S3 development board
- BME280 environmental sensor
- TSL2561 light sensor
- SSD1306 OLED display
- Wi-Fi reset button
- Jumper wires
- Breadboard
- USB cable

## Software Requirements

- Visual Studio Code
- PlatformIO IDE
- ESP-IDF
- ESP RainMaker mobile application
- Git
- GitHub
- Python
- Unity testing framework
- Cppcheck
- Amazon Alexa application (optional)

## System Architecture

### Smart Plug Architecture

    Physical Button ----+
                        |
                        v
    RainMaker App --> ESP32 --> Relay
                        |
                        +-----> LED
                        |
                        +-----> Power State Reporting

The ESP32 processes commands received from the physical button
or ESP RainMaker.

The control logic determines the desired power state and updates
the relay and LED outputs.

The current power state is reported to ESP RainMaker to maintain
synchronization between the hardware and mobile application.

### Smart Sensor Architecture

    BME280 --------+
                   |
    TSL2561 -------+--> ESP32-S3 --> OLED Display
                   |
    Reset Button --+        |
                            v
                     ESP RainMaker
                            |
                            v
                     Mobile Application

The ESP32-S3 acquires environmental readings through I2C.

The acquired data is displayed locally through the SSD1306 OLED
and reported remotely through ESP RainMaker.

### Communication Architecture

    Smart Plug ---- Wi-Fi ----+
                              |
                              v
                       ESP RainMaker Cloud
                              ^
                              |
    Smart Sensor -- Wi-Fi ----+
                              |
                              v
                     RainMaker Mobile App

ESP RainMaker uses MQTT-based communication for device control
and sensor data reporting.

Bluetooth Low Energy is used during supported provisioning
procedures.

## Hardware Configuration

### Smart Plug Wiring

| Component | ESP32 Pin |
|---|---|
| Relay IN1 | GPIO19 |
| Physical button | GPIO0 |
| Status LED | GPIO2 |
| Ground | GND |

The relay uses active-low control logic.

The LED uses active-high control logic.

Use the supply voltage required by the actual relay module.
Ensure that its control input is compatible with ESP32
3.3V GPIO signals.

Use only a low-voltage DC load for laboratory demonstrations.
Do not connect exposed mains voltage.

### Smart Sensor Wiring

| Component | Signal | ESP32-S3 Pin |
|---|---|---|
| BME280 | SDA | GPIO8 |
| BME280 | SCL | GPIO9 |
| TSL2561 | SDA | GPIO8 |
| TSL2561 | SCL | GPIO9 |
| SSD1306 | SDA | GPIO10 |
| SSD1306 | SCL | GPIO11 |
| Sensors and OLED | VCC | 3.3V |
| Sensors and OLED | GND | GND |

Default OLED I2C address: 0x3C.

The BME280 SDO pin is connected to GND.

The TSL2561 ADDR pin is left floating in the original setup.

Refer to sensor/src/SensorConfig.h for the actual reset button
pin and current hardware configuration.

Verify the exact ESP32-S3 board variant before using pins
reserved for flash or PSRAM.

## Repository Structure

    BCA152_Smart_Home/
    |
    +-- components/
    |   +-- ch9_common/
    |   +-- esp-rainmaker/
    |   +-- esp-idf-lib/
    |
    +-- plug/
    |   +-- src/
    |   +-- test/
    |   +-- platformio.ini
    |   +-- CMakeLists.txt
    |   +-- partitions.csv
    |
    +-- sensor/
    |   +-- src/
    |   +-- test/
    |   +-- platformio.ini
    |
    +-- docs/
    +-- scripts/
    +-- templates/
    +-- wizard.py
    +-- wizard.cmd
    +-- setup.sh
    +-- README.md

## Software Modules

### Smart Plug

| Module | Purpose |
|---|---|
| AppPlug.hpp | Smart Plug application and device control |
| PlugConfig.h | Hardware pin configuration |
| PlugLogic.hpp | Reusable and testable control logic |
| plug.cpp | Smart Plug application entry point |
| platformio.ini | Build and testing configuration |

### Smart Sensor

| Module | Purpose |
|---|---|
| SensorConfig.h | Sensor hardware configuration |
| Ssd1306.hpp | SSD1306 OLED driver |
| AppOled.hpp | OLED display management |
| platformio.ini | Smart Sensor build configuration |

### Shared Components

| Component | Purpose |
|---|---|
| AppNode | RainMaker node management |
| AppDriver | Shared hardware support |
| ESP RainMaker | Cloud connectivity and device management |
| esp-idf-lib | Environmental sensor drivers |

## Project Setup

Clone the repository:

    git clone -b platformio --recurse-submodules https://github.com/TechScholar404/BCA152_Smart_Home.git

Initialize missing submodules when necessary:

    git submodule update --init --recursive

Open the repository using Visual Studio Code.

### Setup Wizard

For a new installation, run:

    python wizard.py

Windows alternative:

    py -3 wizard.py

The wizard supports:

1. Checking Python, Git, and PlatformIO.
2. Preparing required dependencies.
3. Configuring Smart Plug hardware.
4. Configuring Smart Sensor hardware.
5. Generating project configuration files.
6. Detecting serial ports.
7. Performing the initial build.
8. Displaying a configuration summary.

Do not rerun the wizard unnecessarily on an already configured
project because it may regenerate configuration files.

Linux/macOS manual setup:

    ./setup.sh <book-repository-path>

## Smart Plug Commands

Run commands from the plug directory.

### Open Project

    cd C:\BCA152_Smart_Home\plug

### Build Firmware

    pio run -e plug

### Generate RainMaker Certificates

If the build reports missing certificate assembly files, run:

    powershell -ExecutionPolicy Bypass -File ..\scripts\generate-plug-certificates.ps1

Then build again:

    pio run -e plug

### Upload Firmware

    pio run -e plug -t upload

### Serial Monitor

    pio device monitor -b 115200

### Hardware Unit Testing

    pio test -e plug

### Native Unit Testing

    pio test -e native

Native testing requires GCC and G++ installed and available
through the Windows PATH.

### Static Code Analysis

    pio check -e plug --skip-packages

After hardware unit testing, upload the application firmware
again before performing the Smart Plug demonstration.

## Smart Sensor Commands

Run commands from the sensor directory.

### Open Project

    cd C:\BCA152_Smart_Home\sensor

### Check Environment Configuration

    Get-Content platformio.ini

### Build Firmware

    pio run

### Upload Firmware

    pio run -t upload

### Serial Monitor

    pio device monitor -b 115200

### Unit Testing

    pio test

### Static Code Analysis

    pio check --skip-packages

Select the appropriate environment using the -e option when
multiple environments are configured.

## ESP RainMaker Provisioning

1. Upload the application firmware.
2. Open the PlatformIO serial monitor.
3. Open the ESP RainMaker mobile application.
4. Sign in to the RainMaker account.
5. Add a new device.
6. Scan the provisioning QR code when available.
7. Connect the device to a supported Wi-Fi network.
8. Wait for node association.
9. Verify that the device appears in the application.
10. Test remote control or sensor data reporting.

## Smart Plug Features

- Physical button control
- Relay ON/OFF control
- LED power state indication
- Remote control through ESP RainMaker
- Power state synchronization
- Wi-Fi provisioning
- Wi-Fi reset logic
- Scheduling
- Smart Home scenes
- OTA firmware updates

## Smart Sensor Features

- Temperature monitoring
- Humidity monitoring
- Atmospheric pressure monitoring
- Ambient light monitoring
- Local OLED display
- Remote sensor data reporting
- Wi-Fi provisioning
- Physical Wi-Fi reset button

## Unit Testing

The Unity testing framework is used to verify application logic.

### Smart Plug Unit Tests

| Test Category | Number of Tests |
|---|---:|
| Relay polarity | 2 |
| LED polarity | 2 |
| Power toggling | 2 |
| Button detection | 4 |
| Wi-Fi reset threshold | 3 |
| Total | 13 |

The Smart Plug control logic is separated into PlugLogic.hpp
to support independent testing.

The Git history records implementation and verification of
Smart Plug logic unit tests.

### Smart Sensor Unit Tests

Smart Sensor unit testing is implemented and documented in
the repository.

See the recorded results:

- [Smart Sensor Unit Tests](docs/sensor-unit-tests.txt)
- [Unit Test Records](docs/unit-tests.txt)

## Static Code Analysis

Cppcheck is used to identify potential software defects,
unused functions, style issues, and other code quality findings.

Static code analysis has been performed and documented for
both Smart Plug and Smart Sensor.

Analysis findings and results:

- [Smart Plug Analysis](docs/plug-static-analysis.txt)
- [Smart Sensor Analysis](docs/sensor-static-analysis.txt)
- [Static Analysis Findings](docs/static-analysis-findings.md)

Third-party component findings should be distinguished from
findings in the application source code.

## Functional Verification

### Smart Plug

| Function | Status |
|---|---|
| ESP32 startup | Verified |
| Wi-Fi connection | Verified |
| RainMaker connection | Verified |
| Physical button control | Verified |
| Relay switching | Verified |
| LED indication | Verified |
| Remote control | Verified |
| Power state reporting | Verified |

These results reflect the final Smart Plug functional checklist.

### Smart Sensor

| Function | Status |
|---|---|
| Environmental sensor acquisition | Documented |
| OLED display | Documented |
| RainMaker sensor reporting | Documented |
| Logic unit testing | Documented |
| Static code analysis | Documented |
| Wi-Fi reset button | Documented |

Final combined system verification should be performed before
the laboratory demonstration.

## Scheduling

ESP RainMaker scheduling allows supported devices to perform
configured actions at specified times.

See:

[Schedule Verification](docs/schedule-verification.md)

## Smart Home Scenes

Scenes allow supported Smart Home device actions to be grouped
and activated together.

See:

[Scene Verification](docs/scene-verification.md)

## OTA Firmware Update

Over-the-air updates allow supported firmware updates to be
delivered without manually reconnecting a USB cable.

The Smart Plug firmware version 1.0.1 was prepared for OTA
and its verification was documented in the repository.

See:

[OTA Verification](docs/ota-verification.md)

## Amazon Alexa Integration

Amazon Alexa is an optional Smart Home integration that
allows supported RainMaker devices to be controlled using
compatible Alexa features.

Refer to the existing verification document for the actual
integration results and limitations.

[Alexa Verification](docs/alexa-verification.md)

## Troubleshooting

### Missing src Folder

Run PlatformIO inside the correct project directory.

Smart Plug:

    cd C:\BCA152_Smart_Home\plug

Smart Sensor:

    cd C:\BCA152_Smart_Home\sensor

The repository root is not the Smart Plug firmware directory.

### Missing Certificate Assembly Files

If https_server.crt.S or other certificate assembly files
are missing, run the certificate generation script after
the build configuration has been initialized.

    powershell -ExecutionPolicy Bypass -File ..\scripts\generate-plug-certificates.ps1

Avoid unnecessary cleaning because generated certificate
files may be removed.

### GCC or G++ Not Recognized

Native unit testing requires a host C/C++ compiler.

Install and configure GCC and G++, or use the supported
ESP32 hardware testing environment.

### Undefined Reference to app_main

ESP-IDF hardware unit tests require an app_main entry point.

Native C++ unit tests normally use main.

Conditional compilation can support both environments.

### Serial Port Not Detected

Check the USB cable and device connection.

    pio device list

Close other serial monitors before uploading firmware.

### RainMaker Connection Failure

Check:

- Wi-Fi credentials
- Internet connection
- Device provisioning
- Node association
- MQTT connection
- RainMaker account

## System Limitations

- Remote control requires an available network connection.
- Cloud reporting depends on RainMaker connectivity.
- Sensor accuracy depends on calibration and placement.
- Relay compatibility depends on the hardware module used.
- Alexa features depend on supported device integration.
- OTA updates require compatible firmware and connectivity.
- The system is intended for educational demonstrations.

## Development Workflow

The project follows incremental development using Git.

1. Initialize the repository.
2. Configure the development environments.
3. Integrate required dependencies.
4. Implement Smart Plug hardware control.
5. Integrate ESP RainMaker.
6. Implement Smart Sensor acquisition.
7. Implement OLED display functionality.
8. Separate reusable application logic.
9. Perform unit testing.
10. Perform static code analysis.
11. Verify functional requirements.
12. Document results.
13. Commit and push verified changes.

## Git Commands

Check repository status:

    git status

Check commit history:

    git log --oneline

Check current branch:

    git branch -vv

Count commits:

    git rev-list --count HEAD

Push committed changes:

    git push origin platformio

## Project Documentation

- [Physical Button Testing](docs/physical-button-test.md)
- [Smart Plug Provisioning](docs/smart-plug-provisioning.md)
- [Smart Sensor Verification](docs/smart-sensor-verification.md)
- [Schedule Verification](docs/schedule-verification.md)
- [Scene Verification](docs/scene-verification.md)
- [OTA Verification](docs/ota-verification.md)
- [Alexa Verification](docs/alexa-verification.md)
- [Static Analysis Findings](docs/static-analysis-findings.md)
- [Final Smart Plug Verification](docs/plug-final-verification.md)

## Project Status

Smart Plug and Smart Sensor implementation, unit testing,
static code analysis, scheduling, scenes, OTA verification,
and Wi-Fi reset functionality are represented in the
repository's development history.

Final integrated system verification and documentation
review remain part of the project completion process.

## Conclusion

Laboratory 5 demonstrates the implementation of an IoT-based
Smart Home system using ESP32 and ESP RainMaker.

The project combines embedded hardware control, environmental
monitoring, cloud communication, local user interaction,
remote device management, software testing, and incremental
development using Git.

## References

- Developing IoT Projects with ESP32, 2nd Edition, Chapter 9
- ESP RainMaker: https://rainmaker.espressif.com/
- ESP-IDF: https://docs.espressif.com/
- PlatformIO: https://docs.platformio.org/

## Author

Kate Alexia Pansoy

BCA152 - Laboratory 5
