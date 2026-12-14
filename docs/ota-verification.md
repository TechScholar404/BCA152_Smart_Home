# OTA Firmware Update Verification

## Laboratory 5 – Smart Home System

### Configuration

- Board: ESP32-WROOM
- Framework: ESP-IDF 5.3.1
- Platform: ESP RainMaker
- Previous Firmware Version: 1.0.0
- Updated Firmware Version: 1.0.1
- Firmware Hosting: GitHub Releases
- Update Method: RainMaker OTA URL Parameter
- Test Date: December 15, 2026

## Verification Results

| Test | Result |
|---|---|
| OTA service initialization | PASS |
| Firmware hosting | PASS |
| OTA request delivery | PASS |
| Firmware download | PASS |
| Firmware installation | PASS |
| OTA partition switching | PASS |
| Firmware version verification | PASS |
| Wi-Fi reconnection | PASS |
| MQTT reconnection | PASS |
| Existing provisioning retained | PASS |

## OTA Partition Verification

| Parameter | Before Update | After Update |
|---|---|---|
| Firmware version | 1.0.0 | 1.0.1 |
| Active partition | ota_0 | ota_1 |
| Partition address | 0x20000 | 0x1d0000 |

## RainMaker OTA Status

```json
{
    "Info": "OTA Upgrade finished successfully",
    "Status": "success",
    "URL": ""
}
```

## Serial Monitor Evidence

```text
boot: Loaded app from partition at offset 0x1d0000
app_init: Project name: plug
app_init: App version: 1.0.1
app_init: ESP-IDF: 5.3.1
esp_mqtt_glue: MQTT Connected
Plug: mqtt connected
```

## Troubleshooting

The ESP RainMaker CLI otaupgrade command encountered
the following error:

```text
'Node' object has no attribute 'upload_ota_image'
```

The issue was bypassed by hosting the firmware binary
on GitHub Releases and submitting its HTTPS URL through
the RainMaker OTA parameter.

A temporary MQTT connection timeout occurred after
reboot, but the device automatically reconnected.

## Firmware Release

https://github.com/TechScholar404/BCA152_Smart_Home/releases/tag/plug-v1.0.1

## Limitations

- Post-update hardware control regression testing
  has not yet been recorded.
- Smart Sensor OTA execution has not yet been tested.

## Conclusion

The Smart Plug firmware was successfully updated from
version 1.0.0 to version 1.0.1 using Over-the-Air (OTA)
technology through ESP RainMaker.

The update was completed without USB firmware flashing
or device reprovisioning. Successful firmware execution,
partition switching, and cloud reconnection were verified.

Overall Smart Plug OTA Installation Result: PASS