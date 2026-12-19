# Laboratory Activity 8: Wired Communication

**Name:** _your name_
**Course / Section:** _your course and section_
**Date:** _date_
**Board:** ESP32 DevKit (WROOM-32)
**I²C module used:** _e.g., SSD1306 OLED / BME280 / BMP280_
**Software:** Arduino IDE 2.3.10, board "ESP32 Dev Module"

## 1. Objective

Verify the three wired interfaces on the ESP32 board: UART (Serial2), I²C (Wire), and SPI.

## 2. Materials

- ESP32 DevKit (WROOM-32)
- USB data cable
- Breadboard and jumper wires
- One I²C module (OLED display or BME280/BMP280 sensor)
- Computer with the Arduino IDE

## 3. Repository contents

| Folder / file | Purpose |
|---|---|
| `uart_loopback/uart_loopback.ino` | Sends `PING` on Serial2 once per second and prints received bytes |
| `i2c_scanner/i2c_scanner.ino` | Scans addresses 0x01 to 0x7E once at startup |
| `spi_loopback/spi_loopback.ino` | Sends 0xA5 once per second and prints the received byte |
| `images/` | Wiring diagram, photo of the build, and Serial Monitor screenshots |
| `README.md` | This report |

## 4. Pin table

| Interface | Signal | GPIO used | Connection |
|---|---|---|---|
| UART (Serial2) | TX | 17 | Jumper to GPIO16 (RX) |
| UART (Serial2) | RX | 16 | Jumper from GPIO17 (TX) |
| I²C (Wire) | SDA | 21 | Module SDA |
| I²C (Wire) | SCL | 22 | Module SCL |
| SPI (VSPI) | SCK | 18 | No wire needed |
| SPI (VSPI) | MOSI | 23 | Jumper to GPIO19 (MISO) |
| SPI (VSPI) | MISO | 19 | Jumper from GPIO23 (MOSI) |
| SPI (VSPI) | CS | 27 | No wire needed |

Pin choices: every signal has its own pin. None are strapping pins (0, 2, 5, 12, 15), onboard flash pins (6 to 11), or input-only pins (34 to 39). A WROOM-32 board is used because WROVER boards reserve GPIO16 and 17 for PSRAM. The default VSPI CS (GPIO5) is a strapping pin, so GPIO27 is used instead.

## 5. Wiring

| Interface | Connection |
|---|---|
| UART loopback | GPIO17 (TX) to GPIO16 (RX) |
| I²C module | SDA to GPIO21, SCL to GPIO22, VCC to 3V3, GND to GND |
| SPI loopback | GPIO23 (MOSI) to GPIO19 (MISO) |

The I²C module is powered from 3V3. The USB cable was unplugged before every wiring change.

![Wiring diagram](images/wiring.svg)

![Photo of the build](images/build_photo.jpg)

## 6. Sketches

### Sketch 1: UART loopback (`uart_loopback/uart_loopback.ino`)

```cpp
#define UART_TX 17
#define UART_RX 16

unsigned long lastSend = 0;

void setup() {
  Serial.begin(115200);            // USB serial to the Serial Monitor
  Serial2.begin(9600, SERIAL_8N1, UART_RX, UART_TX);
  Serial.println("UART loopback test");
}

void loop() {
  if (millis() - lastSend >= 1000) {
    lastSend = millis();
    Serial2.print("PING\n");
  }
  while (Serial2.available()) {
    Serial.write(Serial2.read());  // print every received byte
  }
}
```

### Sketch 2: I²C scanner (`i2c_scanner/i2c_scanner.ino`)

```cpp
#include <Wire.h>

#define I2C_SDA 21
#define I2C_SCL 22

void setup() {
  Serial.begin(115200);
  Wire.begin(I2C_SDA, I2C_SCL);
  delay(500);

  int found = 0;
  for (uint8_t addr = 0x01; addr <= 0x7E; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.printf("Found device at 0x%02X\n", addr);
      found++;
    }
  }
  if (found == 0) Serial.println("No I2C devices found");
}

void loop() {}
```

### Sketch 3: SPI loopback (`spi_loopback/spi_loopback.ino`)

```cpp
#include <SPI.h>

#define SPI_SCK  18
#define SPI_MISO 19
#define SPI_MOSI 23
#define SPI_CS   27

SPIClass vspi(VSPI);

void setup() {
  Serial.begin(115200);
  pinMode(SPI_CS, OUTPUT);
  digitalWrite(SPI_CS, HIGH);                      // idle high
  vspi.begin(SPI_SCK, SPI_MISO, SPI_MOSI, SPI_CS);
}

void loop() {
  vspi.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  digitalWrite(SPI_CS, LOW);
  uint8_t rx = vspi.transfer(0xA5);
  digitalWrite(SPI_CS, HIGH);
  vspi.endTransaction();

  Serial.printf("Sent 0xA5, received 0x%02X\n", rx);
  delay(1000);
}
```

## 7. Procedure

1. Filled in the pin table and drew the wiring diagram.
2. Uploaded Sketch 1 and ran it with the UART jumper connected, then removed the jumper.
3. Uploaded Sketch 2 and ran it with the I²C module connected, then with no module.
4. Uploaded Sketch 3 and ran it with the MOSI to MISO jumper connected, then without it.
5. Changed `Serial.begin(115200)` in Sketch 1 to `Serial.begin(9600)`, observed the Serial Monitor at 115200 and then at 9600, and restored 115200.

The Serial Monitor was set to 115200 baud for all other tests.

## 8. Serial Monitor output

### Test 1: UART with jumper
```
paste output here
```
![UART with jumper](images/uart_with_jumper.png)

### Test 2: UART without jumper
```
paste output here
```

### Test 3: I²C with module
```
paste output here
```

### Test 4: I²C without module
```
No I2C devices found
```

### Test 5: SPI with jumper
```
paste output here
```

### Test 6: SPI without jumper
```
paste output here
```

### Test 7: Sketch at 9600, monitor at 115200
The boot messages were readable, but the sketch output appeared as rows of unreadable boxes.

![Sketch at 9600, monitor at 115200](images/baud_9600_monitor_115200.png)

### Test 8: Sketch at 9600, monitor at 9600
```
paste output here
```

## 9. Expected vs. observed

| Test | Expected | Observed |
|---|---|---|
| UART with jumper | `PING` appears once per second, because TX is wired back to RX | _fill in after running_ |
| UART without jumper | Nothing is received, because RX is not connected to TX (a few stray characters are possible from the floating pin) | _fill in after running_ |
| I²C with module | `Found device at 0x3C` for an OLED, or `0x76`/`0x77` for a BME280/BMP280 | _fill in after running_ |
| I²C without module | `No I2C devices found`, because nothing answers any address | With the module disconnected, the scan printed `No I2C devices found`, because no device answered any address from 0x01 to 0x7E. |
| SPI with jumper | `Sent 0xA5, received 0xA5`, because MOSI is wired to MISO | _fill in after running_ |
| SPI without jumper | A value other than 0xA5, often `0xFF` or `0x00`, because MISO is floating | _fill in after running_ |
| Sketch at 9600, monitor at 115200 | Garbled or unreadable characters, because the baud rates do not match | Boot messages were readable, but the sketch output appeared as rows of unreadable boxes instead of `UART loopback test` and `PING`, because the baud rates did not match. |
| Sketch at 9600, monitor at 9600 | Readable text again, because the baud rates match | _fill in after running_ |

## 10. Answers to questions

1. **Why does UART need both sides to use the same baud rate, while SPI uses a clock line?**
   UART has no clock line, so each side times the bits with its own timer and both must agree on the bit duration or the samples land in the wrong places. SPI sends a clock alongside the data, so the receiver samples on the clock edges and needs no pre-agreed rate.

2. **Why can two devices with the same address not share one I²C bus?**
   The controller picks a device only by its address, so two devices with the same address would both respond and drive SDA at the same time. That corrupts the data and the devices cannot be addressed separately.

3. **Why is CS set HIGH between SPI transfers?**
   CS LOW selects the device and starts a transfer, and CS HIGH deselects it so it ignores the bus and resets its internal state for the next transfer. It also lets several devices share SCK, MOSI, and MISO.

## 11. Conclusion and notes

_Summarize in two or three sentences whether all three interfaces worked, and note any problem you ran into (for example, the old firmware on the board before the first upload) and how you fixed it._
