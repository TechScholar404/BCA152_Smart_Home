
# BCA152 Laboratory 5 - ESP RainMaker Smart Home

## Project Overview

This project implements an IoT-based Smart Home system using
ESP32, ESP-IDF, FreeRTOS, PlatformIO, and ESP RainMaker.

The system consists of two main devices:

- Smart Plug
- Smart Sensor

The Smart Plug allows users to control a connected electrical
load using a physical button or the ESP RainMaker application.

The Smart Sensor monitors environmental conditions, displays
readings through an SSD1306 OLED display, and reports sensor
data to ESP RainMaker.

The project demonstrates embedded system development, cloud
communication, hardware control, software testing, and
incremental development using Git and GitHub.

## Features

### Smart Plug

- Relay ON/OFF control
- LED power state indication
- Physical button control
- Remote control through ESP RainMaker
- Power state synchronization
- Wi-Fi provisioning and reset logic
- Device scheduling
- Smart Home scenes
- Over-the-air firmware updates
- Modular and testable control logic

### Smart Sensor

- Temperature monitoring
- Humidity monitoring
- Atmospheric pressure monitoring
- Ambient light monitoring
- SSD1306 OLED display
- Remote environmental monitoring
- ESP RainMaker integration
- Physical Wi-Fi reset button

### Software Development

- Modular application design
- Unity unit testing
- Cppcheck static code analysis
- Functional hardware verification
- Git version control
- Incremental development commits

## Learning Objectives

- Understand IoT-based Smart Home systems.
- Configure ESP32 devices using PlatformIO and ESP-IDF.
- Implement hardware control using GPIO.
- Acquire environmental data using I2C sensors.
- Integrate embedded devices with ESP RainMaker.
- Understand FreeRTOS in embedded applications.
- Implement local and remote device control.
- Understand Wi-Fi and BLE provisioning.
- Explore scheduling, scenes, and OTA updates.
- Apply unit testing and static code analysis.
- Practice modular software development.
- Maintain proper project documentation and version control.

## System Architecture

### Overall Smart Home Architecture

    +---------------------------+
    | ESP RainMaker Mobile App  |
    +-------------+-------------+
                  |
               Internet
                  |
    +-------------v-------------+
    |    ESP RainMaker Cloud    |
    +-------------+-------------+
                  |
              Wi-Fi/MQTT
                  |
         +--------+--------+
         |                 |
    +----v------+    +-----v------+
    | ESP32     |    | ESP32-S3   |
    | Smart Plug|    | Smart Sensor|
    +----+------+    +-----+------+
         |                 |
    Relay, LED,       BME280, TSL2561,
    Button            OLED, Reset Button

The Smart Plug receives control commands from the mobile
application and reports its current power state.

The Smart Sensor acquires environmental data and reports
readings to the mobile application.

Both devices communicate with ESP RainMaker through Wi-Fi
and cloud-based MQTT communication.

### Smart Plug Architecture

    Physical Button
           |
           v
    +------------------+
    | Smart Plug Logic |<---- RainMaker Command
    +--------+---------+
             |
       +-----+-----+
       |           |
       v           v
     Relay        LED
             |
             v
    Power State Reporting

### Smart Sensor Architecture

    BME280 --------+
                   |
    TSL2561 -------+--> ESP32-S3
                           |
                   +-------+-------+
                   |               |
                   v               v
               OLED Display    ESP RainMaker

The BME280 and TSL2561 provide environmental measurements.
The ESP32-S3 processes these readings for local display
and remote monitoring.

## FreeRTOS Architecture

ESP-IDF uses FreeRTOS as its real-time operating system.

FreeRTOS supports concurrent execution of application
operations and system services, including:

- Hardware input processing
- Sensor acquisition
- Display management
- Wi-Fi communication
- MQTT communication
- RainMaker services
- Device provisioning

The Smart Plug and Smart Sensor run on separate ESP32
devices, each with its own FreeRTOS scheduler.

FreeRTOS allows network services and application operations
to execute without requiring a single blocking main loop.

The exact task names, priorities, stack sizes, and scheduling
parameters are defined in the application source code and
ESP-IDF configuration.

## Hardware / Simulated Components

### Smart Plug

| Component | Purpose |
|---|---|
| ESP32-WROOM | Main microcontroller |
| Relay module | Controls a low-voltage electrical load |
| LED | Indicates the current power state |
| Push button | Provides physical device control |
| Breadboard | Hardware prototyping |
| Jumper wires | Electrical connections |
| USB cable | Programming and power supply |

### Smart Sensor

| Component | Purpose |
|---|---|
| ESP32-S3 | Main microcontroller |
| BME280 | Temperature, humidity, and pressure |
| TSL2561 | Ambient light measurement |
| SSD1306 OLED | Local display of sensor readings |
| Push button | Wi-Fi reset |
| Breadboard | Hardware prototyping |
| Jumper wires | Electrical connections |
| USB cable | Programming and power supply |

The project primarily uses physical hardware for
functional verification.

## Pin Configuration

### Smart Plug - ESP32-WROOM

| Component | Signal | GPIO |
|---|---|---|
| Relay | IN1 | GPIO19 |
| Physical button | Input | GPIO0 |
| Status LED | Output | GPIO2 |
| Ground | GND | GND |

The relay uses active-low control logic.

The LED uses active-high control logic.

The physical button uses active-low input behavior.

Use the supply voltage required by the relay module and
ensure compatibility with ESP32 3.3V GPIO signals.

Only low-voltage DC loads should be used during laboratory
demonstrations.

### Smart Sensor - ESP32-S3

| Component | Signal | GPIO |
|---|---|---|
| BME280 | SDA | GPIO8 |
| BME280 | SCL | GPIO9 |
| TSL2561 | SDA | GPIO8 |
| TSL2561 | SCL | GPIO9 |
| SSD1306 OLED | SDA | GPIO10 |
| SSD1306 OLED | SCL | GPIO11 |
| Sensors and OLED | VCC | 3.3V |
| Sensors and OLED | GND | GND |

Default OLED I2C address: 0x3C.

The BME280 SDO pin is connected to GND.

The TSL2561 ADDR pin is left floating in the original
hardware configuration.

The Smart Sensor reset button pin is defined in
sensor/src/SensorConfig.h.

The authoritative hardware configurations are:

- plug/src/PlugConfig.h
- sensor/src/SensorConfig.h

Verify the actual ESP32-S3 board variant before assigning
pins reserved for flash or PSRAM.

## Task Design

The system separates hardware operations, application
logic, and network communication.

The following table describes functional responsibilities.
It does not imply that every operation has a dedicated
FreeRTOS task.

### Smart Plug

| Operation | Responsibility |
|---|---|
| Button handling | Detects physical button actions |
| Power control | Determines the desired power state |
| Relay control | Updates the relay output |
| LED control | Updates the status indicator |
| RainMaker callback | Processes remote control commands |
| State reporting | Reports the current power state |
| Wi-Fi reset | Handles supported reset operations |

### Smart Sensor

| Operation | Responsibility |
|---|---|
| Sensor acquisition | Reads BME280 and TSL2561 measurements |
| Data processing | Prepares environmental readings |
| Display management | Updates the SSD1306 OLED |
| Cloud reporting | Reports sensor readings to RainMaker |
| Reset button handling | Detects Wi-Fi reset requests |

ESP-IDF and RainMaker provide additional background
tasks for network communication and system services.

## Inter-Task Communication

The Smart Home system uses application state, function
calls, callbacks, and ESP-IDF communication services.

### Smart Plug

Physical Button / RainMaker Callback
                |
                v
        Shared Control Logic
                |
                v
         Device Power State
                |
        +-------+-------+
        |               |
        v               v
    GPIO Outputs    RainMaker Reporting

The control logic determines the desired state and
corresponding output levels.

The application updates the relay, LED, and RainMaker
power parameter.

### Smart Sensor

Sensor Acquisition
        |
        v
Environmental Measurements
        |
    +---+---+
    |       |
    v       v
   OLED   RainMaker

Sensor measurements are used for local display and
remote reporting.

### Device Communication

The Smart Plug and Smart Sensor communicate with
ESP RainMaker through Wi-Fi and MQTT.

BLE is used during supported device provisioning.

Specific application-level queues, mutexes, semaphores,
or event groups are not claimed unless confirmed in
the source code.

## State Machine

### Smart Plug Power State

    +---------+
    |   OFF   |
    +----+----+
         |
    ON command
    or button toggle
         |
         v
    +---------+
    |   ON    |
    +----+----+
         |
    OFF command
    or button toggle
         |
         v
    +---------+
    |   OFF   |
    +---------+

| State | Relay Output | LED Output |
|---|---|---|
| OFF | HIGH | LOW |
| ON | LOW | HIGH |

The relay is active-low, while the LED is active-high.

The Smart Plug changes its power state through physical
button actions or RainMaker commands.

The application reports the resulting state to RainMaker.

### Wi-Fi Provisioning Lifecycle

    Startup
       |
       v
    Check Network Configuration
       |
       +-- Not Configured --> Provisioning
       |                           |
       +---------------------------+
       |
       v
    Wi-Fi Connection
       |
       v
    RainMaker Connection
       |
       v
    Normal Operation

A supported Wi-Fi reset operation clears network
configuration and allows the device to be provisioned again.

These diagrams represent conceptual device behavior,
not necessarily an explicit state-machine class.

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
    |   |   +-- AppPlug.hpp
    |   |   +-- PlugConfig.h
    |   |   +-- PlugLogic.hpp
    |   |   +-- plug.cpp
    |   |
    |   +-- test/
    |   |   +-- test_plug_logic/
    |   |       +-- test_main.cpp
    |   |
    |   +-- platformio.ini
    |   +-- CMakeLists.txt
    |   +-- partitions.csv
    |
    +-- sensor/
    |   +-- src/
    |   |   +-- SensorConfig.h
    |   |   +-- Ssd1306.hpp
    |   |   +-- AppOled.hpp
    |   |
    |   +-- test/
    |   +-- platformio.ini
    |
    +-- docs/
    +-- scripts/
    |   +-- generate-plug-certificates.ps1
    |
    +-- templates/
    +-- wizard.py
    +-- wizard.cmd
    +-- setup.sh
    +-- README.md

### Main Software Modules

| Module | Description |
|---|---|
| AppPlug.hpp | Smart Plug application |
| PlugConfig.h | Smart Plug pin configuration |
| PlugLogic.hpp | Reusable Smart Plug control logic |
| SensorConfig.h | Smart Sensor pin configuration |
| Ssd1306.hpp | OLED display driver |
| AppOled.hpp | OLED display management |
| AppNode | Shared RainMaker node management |
| AppDriver | Shared hardware support |
| esp-rainmaker | RainMaker framework |
| esp-idf-lib | Sensor driver components |

## Getting Started

### Prerequisites

Install the following:

- Visual Studio Code
- PlatformIO IDE
- Git
- Python
- ESP RainMaker mobile application
- Required USB serial drivers

### Clone the Repository

    git clone -b platformio --recurse-submodules https://github.com/TechScholar404/BCA152_Smart_Home.git

Initialize missing submodules when necessary:

    git submodule update --init --recursive

### Setup Wizard

For a new installation:

    python wizard.py

Windows alternative:

    py -3 wizard.py

The wizard supports dependency preparation, hardware
configuration, serial port detection, and project setup.

Avoid unnecessarily rerunning the wizard on an already
configured project because it may regenerate settings.

Linux/macOS manual setup:

    ./setup.sh <book-repository-path>

### Check Connected Devices

    pio device list

### RainMaker Provisioning

1. Upload the firmware.
2. Open the serial monitor.
3. Open the ESP RainMaker application.
4. Sign in to the RainMaker account.
5. Add a new device.
6. Scan the provisioning QR code when available.
7. Enter the Wi-Fi credentials.
8. Wait for node association.
9. Verify the device in the application.
10. Test device control or sensor reporting.

## Building the Project

The Smart Plug and Smart Sensor are separate PlatformIO
projects.

Do not build the Smart Plug from the repository root.

### Smart Plug

Open the project:

    cd C:\BCA152_Smart_Home\plug

Build:

    pio run -e plug

Upload:

    pio run -e plug -t upload

Serial monitor:

    pio device monitor -b 115200

### Certificate Generation

If RainMaker certificate assembly files are missing,
initialize the build configuration and run:

    powershell -ExecutionPolicy Bypass -File ..\scripts\generate-plug-certificates.ps1

Build again:

    pio run -e plug

The certificate generation script prepares the required
RainMaker certificate assembly files.

Cleaning the build directory may remove these generated
files.

### Smart Sensor

Open the project:

    cd C:\BCA152_Smart_Home\sensor

Check the configured environments:

    Get-Content platformio.ini

Build:

    pio run

Upload:

    pio run -t upload

Serial monitor:

    pio device monitor -b 115200

Use the appropriate -e environment option if multiple
environments are configured.

### Troubleshooting

Missing src folder:

- Open the correct plug or sensor directory.

Missing certificate assembly files:

- Run the certificate generation script.

Serial port unavailable:

- Check the USB cable and device connection.
- Close other serial monitors.
- Run pio device list.

RainMaker connection failure:

- Check Wi-Fi credentials.
- Check internet connectivity.
- Verify provisioning and node association.
- Check MQTT connection messages.

## Running the Wokwi Simulation

This laboratory primarily uses physical ESP32 hardware
and ESP RainMaker for functional verification.

A working Wokwi simulation has not been confirmed in
the available project records.

Wokwi may be used in future development to simulate
supported GPIO operations and sensor components.

Complete RainMaker provisioning, cloud connectivity,
physical relay behavior, and OTA functionality require
additional verification using the actual system.

## Unit Testing

The Unity testing framework is used to verify application
logic independently of normal device operation.

### Smart Plug Unit Testing

Open the Smart Plug directory:

    cd C:\BCA152_Smart_Home\plug

Run hardware unit testing:

    pio test -e plug

Run native unit testing:

    pio test -e native

Native testing requires GCC and G++ installed and
available through the host system PATH.

ESP-IDF hardware testing requires an app_main entry point.

Conditional compilation supports both native and
ESP-IDF test entry points.

### Smart Plug Test Cases

| Test Category | Test Cases |
|---|---:|
| Relay polarity | 2 |
| LED polarity | 2 |
| Power toggling | 2 |
| Button detection | 4 |
| Wi-Fi reset threshold | 3 |
| Total | 13 |

The tested control logic is implemented in PlugLogic.hpp.

The test suite verifies:

- Active-low relay behavior
- Active-high LED behavior
- Power state transitions
- Button release detection
- Wi-Fi reset timing boundaries

Relevant commits:

- 2cd93a7 - Add and verify Smart Plug logic unit tests
- 12de449 - Integrate tested Smart Plug control logic
  into application

### Smart Sensor Unit Testing

Open the Smart Sensor directory:

    cd C:\BCA152_Smart_Home\sensor

Check the available testing environments:

    Get-Content platformio.ini

Run the appropriate configured testing environment:

    pio test

Relevant commits:

- 2f5ac4e - Add Smart Sensor logic unit tests
- 58693bd - Verify and document Smart Sensor unit testing

### Test Documentation

- [Smart Sensor Unit Tests](docs/sensor-unit-tests.txt)
- [Unit Test Records](docs/unit-tests.txt)

After hardware unit testing, upload the normal
application firmware again before the demonstration.

Exact pass and failure totals should be obtained from
the recorded test output.

## Static Code Analysis

Static code analysis is performed using PlatformIO
and Cppcheck.

It helps identify potential software defects, unused
functions, style issues, and maintainability concerns.

### Smart Plug

    cd C:\BCA152_Smart_Home\plug
    pio check -e plug --skip-packages

### Smart Sensor

    cd C:\BCA152_Smart_Home\sensor
    pio check --skip-packages

Select the correct environment when necessary.

### Analysis Documentation

- [Smart Plug Static Analysis](docs/plug-static-analysis.txt)
- [Smart Sensor Static Analysis](docs/sensor-static-analysis.txt)
- [Static Analysis Findings](docs/static-analysis-findings.md)
- [Previous Plug Analysis](docs/static-analysis-plug.txt)
- [Previous Sensor Analysis](docs/static-analysis-sensor.txt)

Relevant commits:

- 4aea7fc - Resolve and document static code analysis findings
- ef212c7 - Verify and document final static code analysis
- 8863f55 - Document Smart Sensor static code analysis results

Application source findings should be distinguished from
third-party component findings.

The recorded analysis reports provide the detailed
severity counts and findings.

## Functional Verification

The Smart Plug and Smart Sensor were evaluated using
physical hardware and ESP RainMaker.

### Smart Plug

| Functional Check | Result |
|---|---|
| ESP32 startup | PASS |
| Physical button control | PASS |
| Relay ON/OFF operation | PASS |
| LED power indication | PASS |
| RainMaker remote control | PASS |
| Power state synchronization | PASS |

### Smart Sensor

| Functional Check | Result |
|---|---|
| ESP32-S3 startup | PASS |
| Temperature readings | PASS |
| Humidity readings | PASS |
| Atmospheric pressure readings | PASS |
| Ambient light readings | PASS |
| OLED display | PASS |
| RainMaker sensor reporting | PASS |
| Wi-Fi reset and reprovisioning | PASS |

### Integrated Smart Home

| Functional Check | Result |
|---|---|
| Both devices appear in RainMaker | PASS |
| Simultaneous device operation | PASS |
| Schedule execution | PASS |
| Scene execution | PASS |
| OTA firmware update | PASS |
| Amazon Alexa integration | PASS |

### Final Verification Summary

| Category | Passed | Failed |
|---|---:|---:|
| Smart Plug | 6 | 0 |
| Smart Sensor | 8 | 0 |
| Integrated Smart Home | 6 | 0 |
| Total | 20 | 0 |

**Functional Verification Pass Rate: 100%**

All 20 functional checks were reported as successful.

The Smart Plug and Smart Sensor operate simultaneously
through ESP RainMaker. Local control, remote control,
environmental monitoring, scheduling, scenes, OTA
firmware updates, and Alexa integration were verified.

### Verification Documentation

- [Physical Button Testing](docs/physical-button-test.md)
- [Smart Plug Provisioning](docs/smart-plug-provisioning.md)
- [Smart Sensor Verification](docs/smart-sensor-verification.md)
- [Final Smart Sensor Verification](docs/sensor-final-verification.md)
- [Schedule Verification](docs/schedule-verification.md)
- [Scene Verification](docs/scene-verification.md)
- [OTA Verification](docs/ota-verification.md)
- [Alexa Verification](docs/alexa-verification.md)
- [Integrated System Verification](docs/integrated-system-verification.md)


## Engineering Decisions

### Modular Software Design

The Smart Plug control logic is separated from the
hardware application using PlugLogic.hpp.

This improves maintainability and allows independent
unit testing.

### Active-Low Relay Control

The relay output logic accounts for the active-low
behavior of the configured relay module.

The LED uses active-high behavior.

Separating polarity handling from the application
reduces incorrect output states.

### Physical and Remote Control

The Smart Plug supports both physical button control
and remote RainMaker commands.

The application updates the hardware outputs and
reports the current state to RainMaker.

### Separate PlatformIO Projects

The Smart Plug and Smart Sensor use separate project
directories and build configurations.

This supports different hardware requirements and
independent firmware development.

### Sensor Communication

I2C is used to communicate with environmental sensors
and the OLED display.

The original Smart Sensor configuration uses separate
pin assignments for sensors and the OLED.

### Certificate Generation

A PowerShell script is maintained to regenerate
required RainMaker certificate assembly files.

This provides a repeatable solution for the missing
certificate build error.

### Testing Strategy

Unit testing verifies reusable application logic.

Static code analysis evaluates potential software
quality issues.

Functional verification evaluates actual hardware
and cloud-connected behavior.

### Incremental Development

Git and GitHub are used to maintain development
history through meaningful commits.

The development process follows:

1. Project initialization
2. Environment configuration
3. Dependency integration
4. Hardware implementation
5. RainMaker integration
6. Software modularization
7. Unit testing
8. Static code analysis
9. Functional verification
10. Documentation

Git commands:

    git status
    git log --oneline
    git branch -vv
    git rev-list --count HEAD

Push committed changes:

    git push origin platformio

## Limitations

- Remote control requires network connectivity.
- Cloud reporting depends on RainMaker availability.
- Sensor accuracy depends on calibration and placement.
- Relay compatibility depends on the hardware module.
- Alexa integration depends on supported device features.
- OTA updates require compatible firmware and connectivity.
- Native testing requires a host C/C++ compiler.
- Certificate files may require regeneration after cleaning.
- Complete Wokwi simulation has not been confirmed.
- The project is intended for educational demonstrations.

## Future Improvements

- Improve Wi-Fi reconnection handling.
- Add additional environmental sensors.
- Improve sensor calibration.
- Implement historical sensor data visualization.
- Add configurable environmental alerts.
- Improve offline device behavior.
- Expand automated unit testing.
- Introduce continuous integration for automated builds.
- Automate RainMaker certificate generation.
- Improve OLED display navigation.
- Expand Smart Home automation.
- Develop a supported Wokwi simulation.
- Improve hardware enclosure and electrical protection.

## References and Acknowledgments

### References

- Developing IoT Projects with ESP32, 2nd Edition,
  Chapter 9.
- ESP RainMaker Documentation:
  https://rainmaker.espressif.com/
- ESP-IDF Programming Guide:
  https://docs.espressif.com/projects/esp-idf/
- PlatformIO Documentation:
  https://docs.platformio.org/
- FreeRTOS Documentation:
  https://www.freertos.org/
- Unity Testing Framework:
  https://github.com/ThrowTheSwitch/Unity
- Cppcheck:
  https://cppcheck.sourceforge.io/

### Acknowledgments

Laboratory instructions and guidance provided by:

Asst. Prof. Paul Rodolf P. Castor, M.Sc.

### Author

Kate Alexia Pansoy

BCA152 - Laboratory 5

ESP RainMaker Smart Home

Academic Year 2026-2027

