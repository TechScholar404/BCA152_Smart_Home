# Smart Plug RainMaker Provisioning and Functional Verification

## 1. Hardware Configuration

| Component | Configuration |
|---|---|
| Microcontroller | ESP32-WROOM |
| LED | GPIO 2 |
| Relay | GPIO 19 |
| Physical Button | GPIO 0 (BOOT) |
| Serial Port | COM8 |
| Monitor Speed | 115200 |

## 2. Software Configuration

- Framework: ESP-IDF 5.3.1
- Platform: Espressif32 6.9.0
- Development Environment: PlatformIO
- Provisioning Transport: Bluetooth Low Energy (BLE)
- Cloud Platform: ESP RainMaker
- Communication Protocol: Secure MQTT

## 3. Provisioning Procedure

1. Upload the Smart Plug firmware.
2. Open the serial monitor.
3. Scan the provisioning QR code using ESP RainMaker.
4. Enter Wi-Fi credentials.
5. Establish the MQTT connection.
6. Verify that the Smart Plug appears online.

## 4. Provisioning Verification

| Test | Result |
|---|---|
| COM8 detection | PASS |
| Firmware build | PASS |
| Firmware upload | PASS |
| QR code generation | PASS |
| Bluetooth provisioning | PASS |
| Assisted claiming | PASS |
| Wi-Fi connectivity | PASS |
| Certificate validation | PASS |
| RainMaker user association | PASS |
| MQTT connectivity | PASS |
| Reboot service registration | PASS |
| Wi-Fi reset service registration | PASS |

## 5. Functional Verification

| Test | Expected Behavior | Result |
|---|---|---|
| Remote ON control | LED and relay activate | PASS |
| Remote OFF control | LED and relay deactivate | PASS |
| Switching reliability | Five consecutive ON/OFF cycles | PASS |
| Physical button | BOOT button toggles the Smart Plug | PASS |
| Cloud synchronization | RainMaker reflects physical button state | PASS |

Total functional tests: 5

Passed: 5

Failed: 0

Success rate: 100%

## 6. Static Code Analysis

Tool: Cppcheck

| Severity | Findings |
|---|---:|
| High | 0 |
| Medium | 0 |
| Low | 1 |

Overall result: PASS

The remaining low-severity finding concerns a RainMaker callback parameter. Its existing declaration was retained for compatibility with the RainMaker API.

Third-party packages were excluded from static analysis.

## 7. Resource Utilization

| Resource | Usage |
|---|---:|
| RAM | 16.3% |
| Application partition | 81.9% |

Firmware compilation completed successfully.

## 8. Troubleshooting and Improvements

- Resolved provisioning issues caused by previously stored Wi-Fi credentials.
- Established successful Wi-Fi and MQTT connections.
- Improved shared-component constructor initialization.
- Replaced C-style pointer casting.
- Corrected RainMaker system-service flags.
- Verified physical and remote control synchronization.

## 9. Security

Sensitive Wi-Fi credentials, provisioning secrets, RainMaker association credentials, and unredacted serial logs must not be included in the public GitHub repository.

Hardware verification was performed using the laboratory test setup, with exposed mains wiring avoided.

## 10. Conclusion

The Smart Plug successfully connects to ESP RainMaker through secure MQTT.

Remote ON/OFF control, physical button operation, relay and LED synchronization, and five consecutive switching cycles were verified successfully.

Bidirectional state synchronization between the physical Smart Plug and mobile application was confirmed.

All five core control tests passed, with zero high-severity and medium-severity static code analysis findings.

Scheduling, scenes, sensor-based automation, actual OTA update execution, and Alexa integration are separate verification milestones.