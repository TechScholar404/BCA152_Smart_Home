# Smart Sensor Functional Verification

## 1. Hardware Configuration

| Component | Configuration |
|---|---|
| Microcontroller | ESP32-S3 N16R8 |
| Flash | 16 MB |
| PSRAM | 8 MB |
| Temperature Sensor | BME280 |
| Light Sensor | TSL2561 |
| Display | SSD1306 OLED |
| Serial Port | COM7 |

## 2. I2C Configuration

| Component | SDA | SCL | Address |
|---|---|---|---|
| BME280 | GPIO 8 | GPIO 9 | 0x76 |
| TSL2561 | GPIO 8 | GPIO 9 | 0x39 |
| SSD1306 | GPIO 10 | GPIO 11 | 0x3C |

## 3. Actual Sensor Measurements

| Sample | Light Intensity | Temperature |
|---|---:|---:|
| 1 | 1% | 31.03°C |
| 2 | 26% | 31.03°C |
| 3 | 1% | 31.04°C |
| 4 | 1% | 31.04°C |

The sensor acquisition task uses a 10-second delay. Observed measurement intervals were approximately 10.4 seconds, including sensor acquisition and reporting time.

## 4. Functional Verification

| Test | Result |
|---|---|
| Wi-Fi connectivity | PASS |
| MQTT connectivity | PASS |
| Certificate validation | PASS |
| BME280 temperature acquisition | PASS |
| TSL2561 light acquisition | PASS |
| Light intensity response | PASS |
| Temperature response | PASS |
| Periodic sensor updates | PASS |
| OLED temperature display | PASS |
| OLED light intensity display | PASS |
| OLED date and time display | PASS |
| OLED MQTT connection status | PASS |
| RainMaker temperature monitoring | PASS |
| RainMaker light monitoring | PASS |
| SNTP time synchronization | PASS |

## 5. FreeRTOS Implementation

| Task | Priority | Delay |
|---|---:|---|
| Sensor task | 5 | 10 seconds |
| OLED display task | 3 | 1 second |

The sensor task acquires temperature and light measurements, updates RainMaker parameters, and transfers valid readings to the OLED display through a callback.

A mutex protects shared OLED reading data and MQTT connection status.

## 6. Software Verification

| Verification | Result |
|---|---|
| Firmware compilation | PASS |
| Firmware execution | PASS |
| Native unit testing | 13/13 PASS |
| Static code analysis | PASS |
| High-severity findings | 0 |
| Medium-severity findings | 0 |
| Low-severity findings | 2 |

## 7. Resource Utilization

- RAM usage: 15.4%
- Application partition usage: 46.6%

## 8. Conclusion

The Smart Sensor successfully acquires temperature and light intensity measurements using the BME280 and TSL2561.

Sensor measurements are displayed locally through the SSD1306 OLED and reported to the ESP RainMaker application through MQTT.

All listed functional tests were confirmed during testing. Actual OTA firmware update execution and sensor-based Smart Home automation remain separate verification milestones.