# ESP RainMaker Smart Home

**BCA152 — Laboratory Activity 5**

ESP32, ESP32-S3, ESP-IDF, FreeRTOS, PlatformIO and ESP RainMaker

## Project Overview

For Laboratory Activity 5, I developed an IoT-based Smart Home system using ESP32, ESP-IDF, FreeRTOS, PlatformIO and ESP RainMaker. The system consists of two devices: a Smart Plug and a Smart Sensor.

The Smart Plug uses an ESP32-WROOM to control a relay through a physical button or the ESP RainMaker application. An LED indicates the current power state. The Smart Sensor uses an ESP32-S3 to acquire temperature, humidity, atmospheric pressure and ambient light measurements, display them on an SSD1306 OLED and report the readings to ESP RainMaker.

The project demonstrates embedded hardware control, cloud communication, device provisioning, software testing and incremental development using Git and GitHub.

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

![Overall Smart Home architecture](docs/images/overall-architecture.png)

*Figure 1. Overall Smart Home architecture: the RainMaker app connects through the ESP RainMaker cloud to the Smart Plug and Smart Sensor over Wi-Fi/MQTT.*

The Smart Plug receives control commands from the mobile application and reports its current power state.

The Smart Sensor acquires environmental data and reports readings to the mobile application.

Both devices communicate with ESP RainMaker through Wi-Fi and cloud-based MQTT communication.

![Hardware setup](docs/images/hardware-setup.jpg)

*Figure 2. Physical hardware setup: (a) ESP32-WROOM Smart Plug with 2-channel relay module (IN1 used) and status LED; (b) ESP32-S3 Smart Sensor with BME280, TSL2561 and SSD1306 OLED.*

### Smart Plug Architecture

![Smart Plug architecture](docs/images/smart-plug-architecture.png)

*Figure 3. Smart Plug architecture: the physical button and RainMaker commands drive the plug logic, which controls the relay and LED and reports the power state.*

### Smart Sensor Architecture

![Smart Sensor architecture](docs/images/smart-sensor-architecture.png)

*Figure 4. Smart Sensor architecture: the BME280 and TSL2561 feed the ESP32-S3, which updates the OLED and reports to ESP RainMaker.*

The BME280 and TSL2561 provide environmental measurements. The ESP32-S3 processes these readings for local display and remote monitoring.

## FreeRTOS Architecture

ESP-IDF uses FreeRTOS as its real-time operating system.

FreeRTOS supports concurrent execution of application operations and system services, including:

- Hardware input processing
- Sensor acquisition
- Display management
- Wi-Fi communication
- MQTT communication
- RainMaker services
- Device provisioning

The Smart Plug and Smart Sensor run on separate ESP32 devices, each with its own FreeRTOS scheduler.

FreeRTOS allows network services and application operations to execute without requiring a single blocking main loop.

The exact task names, priorities, stack sizes, and scheduling parameters are defined in the application source code and ESP-IDF configuration.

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

The project primarily uses physical hardware for functional verification.

## Pin Configuration

![Pin connections](docs/images/hardware-wiring.png)

*Figure 5. Pin connections for the Smart Plug and Smart Sensor.*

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

Use the supply voltage required by the relay module and ensure compatibility with ESP32 3.3V GPIO signals.

Only low-voltage DC loads should be used during laboratory demonstrations.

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

The TSL2561 ADDR pin is left floating in the original hardware configuration.

The Smart Sensor reset button pin is defined in sensor/src/SensorConfig.h.

The authoritative hardware configurations are:

- plug/src/PlugConfig.h
- sensor/src/SensorConfig.h

Verify the actual ESP32-S3 board variant before assigning pins reserved for flash or PSRAM.

## Task Design

The system separates hardware operations, application logic, and network communication.

The following table describes functional responsibilities. It does not imply that every operation has a dedicated FreeRTOS task.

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

ESP-IDF and RainMaker provide additional background tasks for network communication and system services.

## Inter-Task Communication

The Smart Home system uses application state, function calls, callbacks, and ESP-IDF communication services.

### Smart Plug

![Smart Plug control flow](docs/images/plug-control-flow.png)

*Figure 6. Smart Plug control flow from button or RainMaker callback to GPIO outputs and RainMaker reporting.*

The control logic determines the desired state and corresponding output levels.

The application updates the relay, LED, and RainMaker power parameter.

### Smart Sensor

![Smart Sensor data flow](docs/images/sensor-data-flow.png)

*Figure 7. Smart Sensor data flow from sensor acquisition to the OLED and RainMaker.*

Sensor measurements are used for local display and remote reporting.

### Device Communication

The Smart Plug and Smart Sensor communicate with ESP RainMaker through Wi-Fi and MQTT.

BLE is used during supported device provisioning.

Specific application-level queues, mutexes, semaphores, or event groups are not claimed unless confirmed in the source code.

## State Machine

### Smart Plug Power State

![Smart Plug power state](docs/images/plug-power-state.png)

*Figure 8. Smart Plug power state transitions between OFF and ON.*

| State | Relay Output | LED Output |
|---|---|---|
| OFF | HIGH | LOW |
| ON | LOW | HIGH |

The relay is active-low, while the LED is active-high.

The Smart Plug changes its power state through physical button actions or RainMaker commands.

The application reports the resulting state to RainMaker.

### Wi-Fi Provisioning Lifecycle

![Wi-Fi provisioning lifecycle](docs/images/wifi-provisioning.png)

*Figure 9. Wi-Fi provisioning lifecycle, including BLE provisioning and the Wi-Fi reset path.*

A supported Wi-Fi reset operation clears network configuration and allows the device to be provisioned again.

These diagrams represent conceptual device behavior, not necessarily an explicit state-machine class.

## Repository Structure

```text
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
```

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

```powershell
git clone -b platformio --recurse-submodules https://github.com/TechScholar404/BCA152_Smart_Home.git
```

Initialize missing submodules when necessary:

```powershell
git submodule update --init --recursive
```

### Setup Wizard

For a new installation:

```powershell
python wizard.py
```

Windows alternative:

```powershell
py -3 wizard.py
```

The wizard supports dependency preparation, hardware configuration, serial port detection, and project setup.

Avoid unnecessarily rerunning the wizard on an already configured project because it may regenerate settings.

Linux/macOS manual setup:

```bash
./setup.sh <book-repository-path>
```

### Check Connected Devices

```powershell
pio device list
```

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

The Smart Plug and Smart Sensor are separate PlatformIO projects.

Do not build the Smart Plug from the repository root.

### Smart Plug

Open the project:

```powershell
cd C:\BCA152_Smart_Home\plug
```

Build:

```powershell
pio run -e plug
```

Upload:

```powershell
pio run -e plug -t upload
```

Serial monitor:

```powershell
pio device monitor -b 115200
```

### Certificate Generation

If RainMaker certificate assembly files are missing, initialize the build configuration and run:

```powershell
powershell -ExecutionPolicy Bypass -File ..\scripts\generate-plug-certificates.ps1
```

Build again:

```powershell
pio run -e plug
```

The certificate generation script prepares the required RainMaker certificate assembly files.

Cleaning the build directory may remove these generated files.

### Smart Sensor

Open the project:

```powershell
cd C:\BCA152_Smart_Home\sensor
```

Check the configured environments:

```powershell
Get-Content platformio.ini
```

Build:

```powershell
pio run
```

Upload:

```powershell
pio run -t upload
```

Serial monitor:

```powershell
pio device monitor -b 115200
```

Use the appropriate -e environment option if multiple environments are configured.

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

This laboratory primarily uses physical ESP32 hardware and ESP RainMaker for functional verification.

A working Wokwi simulation has not been confirmed in the available project records.

Wokwi may be used in future development to simulate supported GPIO operations and sensor components.

Complete RainMaker provisioning, cloud connectivity, physical relay behavior, and OTA functionality require additional verification using the actual system.

## Unit Testing

The Unity testing framework is used to verify application logic independently of normal device operation.

### Smart Plug Unit Testing

Open the Smart Plug directory:

```powershell
cd C:\BCA152_Smart_Home\plug
```

Run hardware unit testing:

```powershell
pio test -e plug
```

Run native unit testing:

```powershell
pio test -e native
```

Native testing requires GCC and G++ installed and available through the host system PATH.

ESP-IDF hardware testing requires an app_main entry point.

Conditional compilation supports both native and ESP-IDF test entry points.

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

On December 19, 2026, I ran the test suite on the ESP32 Smart Plug board using the `plug` environment. All 13 test cases passed in 72.65 seconds.

![Unit test results](docs/images/unit-test-results.png)

*Figure 10. PlatformIO Unity test output on the ESP32 (`pio test -e plug`), showing all 13 Smart Plug logic tests passing.*

Relevant commits:

- 2cd93a7 - Add and verify Smart Plug logic unit tests
- 12de449 - Integrate tested Smart Plug control logic into application

### Smart Sensor Unit Testing

Open the Smart Sensor directory:

```powershell
cd C:\BCA152_Smart_Home\sensor
```

Check the available testing environments:

```powershell
Get-Content platformio.ini
```

Run the appropriate configured testing environment:

```powershell
pio test
```

Relevant commits:

- 2f5ac4e - Add Smart Sensor logic unit tests
- 58693bd - Verify and document Smart Sensor unit testing

### Test Documentation

- [Smart Sensor Unit Tests](docs/sensor-unit-tests.txt)
- [Unit Test Records](docs/unit-tests.txt)

After hardware unit testing, upload the normal application firmware again before the demonstration.

Smart Sensor pass and failure totals should be obtained from the recorded test output.

## Static Code Analysis

Static code analysis is performed using PlatformIO and Cppcheck.

It helps identify potential software defects, unused functions, style issues, and maintainability concerns.

### Smart Plug

```powershell
cd C:\BCA152_Smart_Home\plug
pio check -e plug --skip-packages
```

### Smart Sensor

```powershell
cd C:\BCA152_Smart_Home\sensor
pio check --skip-packages
```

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

Application source findings should be distinguished from third-party component findings.

The recorded analysis reports provide the detailed severity counts and findings.

## Functional Verification

The Smart Plug and Smart Sensor were evaluated using physical hardware and ESP RainMaker.

### Smart Plug

| Functional Check | Result |
|---|---|
| ESP32 startup | PASS |
| Physical button control | PASS |
| Relay ON/OFF operation | PASS |
| LED power indication | PASS |
| RainMaker remote control | PASS |
| Power state synchronization | PASS |

![Smart Plug OFF and ON](docs/images/smart-plug-off-on.jpg)

*Figure 11. Smart Plug power states: (a) OFF, with the status LED dark (GPIO2 LOW); (b) ON, with the status LED and relay IN1 indicator lit (GPIO2 HIGH, IN1 LOW).*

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

![Smart Sensor OLED](docs/images/smart-sensor-oled.jpg)

*Figure 12. SSD1306 OLED on the Smart Sensor showing live light and temperature readings.*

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

All 20 functional checks were reported as successful in the existing project documentation. The underlying logs and hardware results have not been independently reverified.

The Smart Plug and Smart Sensor operate simultaneously through ESP RainMaker. Local control, remote control, environmental monitoring, scheduling, scenes, OTA firmware updates, and Alexa integration were verified.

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

## Video Demonstration

The following demonstration shows the ON/OFF operation of the Smart Plug and its relay module using physical hardware.


https://github.com/user-attachments/assets/800418c7-71a7-49c8-9b4a-1f8456f8a5e1




## Engineering Decisions

- **Modular design:** The reusable Smart Plug logic is separated from hardware operations in `PlugLogic.hpp`, improving maintainability and independent unit testing.
- **Output polarity:** The active-low relay and active-high LED use separate polarity handling to avoid incorrect output states.
- **Physical and remote control:** Both button actions and RainMaker commands use the device control logic; the application updates the hardware and reports the resulting power state.
- **Separate PlatformIO projects:** The Smart Plug and Smart Sensor have independent build configurations to support different ESP32 hardware.
- **Sensor communication:** I²C is used for the environmental sensors and OLED, with separate pin assignments in the original Smart Sensor configuration.
- **Certificate generation:** A PowerShell script provides a repeatable way to prepare required RainMaker certificate assembly files.
- **Testing strategy:** Unity checks reusable logic, Cppcheck evaluates code quality, and functional verification checks the hardware and cloud-connected behavior.
- **Incremental development:** Git commits record project initialization, environment setup, dependency integration, hardware implementation, RainMaker integration, modularization, unit testing, static analysis, functional verification and documentation.

Check the development history:

```powershell
git status
git log --oneline
git branch -vv
git rev-list --count HEAD
```

Push committed changes to the documented branch:

```powershell
git push origin platformio
```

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

- Developing IoT Projects with ESP32, 2nd Edition, Chapter 9.
- [ESP RainMaker Documentation](https://rainmaker.espressif.com/)
- [ESP-IDF Programming Guide](https://docs.espressif.com/projects/esp-idf/)
- [PlatformIO Documentation](https://docs.platformio.org/)
- [FreeRTOS](https://www.freertos.org/)
- [Unity Test Framework](https://github.com/ThrowTheSwitch/Unity)
- [Cppcheck](https://cppcheck.sourceforge.io/)

Developed by Kate Alexia Pansoy for BCA152 Laboratory Activity 5 under the guidance of Asst. Prof. Paul Rodolf P. Castor, M.Sc., Academic Year 2026–2027.
