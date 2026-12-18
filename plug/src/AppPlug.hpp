#pragma once

#include "AppNode.hpp"
#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_err.h"
#include "esp_wifi.h"
#include "esp_system.h"
#include "esp_rmaker_core.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "PlugLogic.hpp"
#include "PlugConfig.h"

namespace app
{
    class AppPlug : public AppNode
    {
    private:
        esp_rmaker_param_t *m_power_param = nullptr;
        bool m_state = false;

        // Relay and LED polarity
        static constexpr bool RELAY_ACTIVE_LOW = true;
        static constexpr bool LED_ACTIVE_LOW = false;

        // Wi-Fi reset duration
        static constexpr int WIFI_RESET_MS = 5000;

        // Control relay, LED and RainMaker power state
        void update(bool val, bool report = true)
        {
            m_state = val;

            int relay_level =
                plugOutputLevel(val, RELAY_ACTIVE_LOW);

            int led_level =
                plugOutputLevel(val, LED_ACTIVE_LOW);

            ESP_ERROR_CHECK(
                gpio_set_level(PLUG_RELAY_GPIO, relay_level));

            ESP_ERROR_CHECK(
                gpio_set_level(PLUG_LED_GPIO, led_level));

            ESP_LOGI("Plug", "Power: %s",
                     val ? "ON" : "OFF");

            if (report && m_power_param != nullptr)
            {
                esp_rmaker_param_update_and_report(
                    m_power_param,
                    esp_rmaker_bool(val));
            }
        }

        // Reset Wi-Fi without erasing the entire flash
        void resetWiFi()
        {
            ESP_LOGI("Plug", "Resetting Wi-Fi provisioning");

            // Turn off relay before resetting
            update(false, false);

            esp_err_t err = esp_wifi_restore();

            if (err == ESP_OK)
            {
                ESP_LOGI("Plug", "Wi-Fi reset successful");
                ESP_LOGI("Plug", "Restarting ESP32");

                vTaskDelay(pdMS_TO_TICKS(2000));

                esp_restart();
            }
            else
            {
                ESP_LOGE("Plug", "Wi-Fi reset failed: %s",
                         esp_err_to_name(err));
            }
        }

        // Physical BOOT button control
        static void buttonTask(void *arg)
        {
            AppPlug *obj =
                reinterpret_cast<AppPlug *>(arg);

            bool last =
                gpio_get_level(PLUG_BUTTON_GPIO);

            TickType_t pressStart = xTaskGetTickCount();

            while (true)
            {
                bool now =
                    gpio_get_level(PLUG_BUTTON_GPIO);

                // Record button press time
                if (last && !now)
                {
                    pressStart = xTaskGetTickCount();
                }

                // Process button release
                if (buttonReleased(last, now))
                {
                    TickType_t duration =
                        xTaskGetTickCount() - pressStart;

                    ESP_LOGI(
                        "Plug",
                        "Button held for %lu ms",
                        static_cast<unsigned long>(
                            duration * portTICK_PERIOD_MS));

                    // Long press: reset Wi-Fi
                    if (isWifiResetPress(
                            duration,
                            pdMS_TO_TICKS(WIFI_RESET_MS)))
                    {
                        obj->resetWiFi();
                    }
                    else
                    {
                        // Short press: toggle power
                        obj->update(
                            togglePlugPower(obj->m_state));
                    }
                }

                last = now;

                vTaskDelay(pdMS_TO_TICKS(30));
            }
        }

        // RainMaker remote control callback
        static esp_err_t requestHandler(
            const esp_rmaker_device_t *device,
            const esp_rmaker_param_t *param,
            const esp_rmaker_param_val_t val,
            void *priv_data,
            esp_rmaker_write_ctx_t *ctx)
        {
            AppPlug *obj =
                reinterpret_cast<AppPlug *>(priv_data);

            if (obj == nullptr)
            {
                return ESP_ERR_INVALID_ARG;
            }

            ESP_LOGI("Plug", "RainMaker command: %s",
                     val.val.b ? "ON" : "OFF");

            obj->update(val.val.b);

            return ESP_OK;
        }

        // Define RainMaker Smart Plug device
        static void definePlug(
            esp_rmaker_device_t *device,
            void *arg)
        {
            AppPlug *obj =
                reinterpret_cast<AppPlug *>(arg);

            obj->m_power_param =
                esp_rmaker_power_param_create(
                    "power", false);

            esp_rmaker_device_add_param(
                device,
                obj->m_power_param);

            esp_rmaker_device_assign_primary_param(
                device,
                obj->m_power_param);

            esp_rmaker_device_add_cb(
                device,
                requestHandler,
                nullptr);
        }

    public:
        AppPlug()
            : AppNode({
                "Plug Node",
                "esp.node.plug",
                "Plug",
                "esp.device.plug",
                definePlug,
                this
            })
        {
        }

        void init() override
        {
            ESP_LOGI("Plug", "LAB 5 SMART PLUG STARTING");

            // Set initial OFF levels
            gpio_set_level(
                PLUG_RELAY_GPIO,
                plugOutputLevel(false, RELAY_ACTIVE_LOW));

            gpio_set_level(
                PLUG_LED_GPIO,
                plugOutputLevel(false, LED_ACTIVE_LOW));

            // Configure relay and LED outputs
            gpio_config_t out_cfg = {};

            out_cfg.pin_bit_mask =
                (1ULL << PLUG_RELAY_GPIO) |
                (1ULL << PLUG_LED_GPIO);

            out_cfg.mode = GPIO_MODE_OUTPUT;
            out_cfg.pull_up_en = GPIO_PULLUP_DISABLE;
            out_cfg.pull_down_en = GPIO_PULLDOWN_DISABLE;
            out_cfg.intr_type = GPIO_INTR_DISABLE;

            ESP_ERROR_CHECK(gpio_config(&out_cfg));

            // Ensure both outputs start OFF
            update(false);

            // Configure physical button
            gpio_config_t in_cfg = {};

            in_cfg.pin_bit_mask =
                (1ULL << PLUG_BUTTON_GPIO);

            in_cfg.mode = GPIO_MODE_INPUT;
            in_cfg.pull_up_en = GPIO_PULLUP_ENABLE;
            in_cfg.pull_down_en = GPIO_PULLDOWN_DISABLE;
            in_cfg.intr_type = GPIO_INTR_DISABLE;

            ESP_ERROR_CHECK(gpio_config(&in_cfg));

            ESP_LOGI("Plug", "GPIO initialized");

            // Initialize RainMaker
            AppNode::init();

            // Create physical button task
            BaseType_t result = xTaskCreate(
                buttonTask,
                "button",
                4096,
                this,
                5,
                nullptr);

            if (result != pdPASS)
            {
                ESP_LOGE("Plug",
                         "Button task creation failed");
            }

            ESP_LOGI("Plug", "Smart plug initialized");
        }
    };
} // namespace app
