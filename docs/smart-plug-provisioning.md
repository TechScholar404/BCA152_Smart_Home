# Smart Plug RainMaker Provisioning

## Configuration

- Board: ESP32-WROOM
- Framework: ESP-IDF 5.3.1
- Provisioning transport: Bluetooth Low Energy
- Mobile application: ESP RainMaker

## Verification Results

| Test | Result |
|---|---|
| QR code generation | PASS |
| Bluetooth provisioning | PASS |
| Assisted claiming | PASS |
| Wi-Fi connectivity | PASS |
| Device registration in RainMaker | PASS |
| Remote ON/OFF control | Pending verification |

## Troubleshooting

Previously saved Wi-Fi settings prevented assisted claiming.
The NVS partition was cleared, allowing BLE provisioning
and assisted claiming to proceed successfully.

## Security

Wi-Fi passwords, provisioning secrets and device credentials
are excluded from this repository.
