#include "AppDriver.hpp"
#include "AppSensorNode.hpp"
#include "AppOled.hpp"
#include "WifiResetButton.hpp"

namespace
{
    app::AppDriver app_driver;
    app::AppSensorNode app_sensor_node;
    app::AppOled app_oled;
    app::WifiResetButton wifi_reset_button;
}

extern "C" void app_main(void)
{
    // Order matters: NVS + Wi-Fi first, then the display, then the sensors.
    app_driver.init();
    app_oled.init();
    app_sensor_node.init();

    // Every new reading goes to the serial log and the display.
    app_sensor_node.setReadingCb([](const app::SensorReading_t &r) {
        ESP_LOGI("sensor", "light=%u temp=%.1f", (unsigned)r.light_intensity,
                 r.temperature);
        app_oled.updateSensorReading(r);
    });

    // Show the MQTT connection state on the display.
    app_sensor_node.addRmakerEventHandler(
        [](void *arg, esp_event_base_t base, int32_t id, void *data) {
            if (base != RMAKER_COMMON_EVENT)
            {
                return;
            }
            switch (id)
            {
            case RMAKER_MQTT_EVENT_CONNECTED:
                app_oled.updateMqttState(true);
                break;
            case RMAKER_MQTT_EVENT_DISCONNECTED:
                app_oled.updateMqttState(false);
                break;
            default:
                break;
            }
        },
        nullptr);

    app_oled.start();
    app_sensor_node.start();
    wifi_reset_button.init();
    app_driver.start();
}

