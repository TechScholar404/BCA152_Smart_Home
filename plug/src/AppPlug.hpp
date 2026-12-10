#pragma once
#include "AppNode.hpp"
#include "driver/gpio.h"

#include "PlugConfig.h"   // pins (written by wizard.py)

namespace app
{
    class AppPlug : public AppNode
    {
    private:
        esp_rmaker_param_t *m_power_param = nullptr;
        bool m_state;

        // Applies a new state to the relay, LED and the RainMaker cloud.
        void update(bool val)
        {
            m_state = val;
            gpio_set_level(PLUG_RELAY_GPIO, val ? 1u : 0u);
            gpio_set_level(PLUG_LED_GPIO, val ? 1u : 0u);
            if (m_power_param != nullptr)
            {
                esp_rmaker_param_update_and_report(m_power_param,
                                                   esp_rmaker_bool(val));
            }
        }

        // Replaces the book's BSP button handler: toggle on release.
        static void buttonTask(void *arg)
        {
            AppPlug *obj = reinterpret_cast<AppPlug *>(arg);
            bool last = true; // released = high (pull-up)
            while (true)
            {
                bool now = gpio_get_level(PLUG_BUTTON_GPIO);
                if (!last && now)
                {
                    obj->update(!obj->m_state);
                }
                last = now;
                vTaskDelay(pdMS_TO_TICKS(30)); // also debounces
            }
        }

        static esp_err_t requestHandler(const esp_rmaker_device_t *device,
                                        const esp_rmaker_param_t *param,
                                        const esp_rmaker_param_val_t val,
                                        void *priv_data,
                                        esp_rmaker_write_ctx_t *ctx)
        {
            AppPlug *obj = reinterpret_cast<AppPlug *>(priv_data);
            obj->update(val.val.b);
            return ESP_OK;
        }

        static void definePlug(esp_rmaker_device_t *device, void *arg)
        {
            AppPlug *obj = reinterpret_cast<AppPlug *>(arg);
            obj->m_power_param = esp_rmaker_power_param_create("power", false);
            esp_rmaker_device_add_param(device, obj->m_power_param);
            esp_rmaker_device_assign_primary_param(device, obj->m_power_param);
            esp_rmaker_device_add_cb(device, requestHandler, nullptr);
        }

    public:
        AppPlug()
            : AppNode({"Plug Node", "esp.node.plug", "Plug", "esp.device.plug",
                       definePlug, this}),
              m_state(false)
        {
        }

        void init() override
        {
            // Relay and LED outputs
            gpio_config_t out_cfg = {};
            out_cfg.pin_bit_mask = (1ULL << PLUG_RELAY_GPIO) |
                                   (1ULL << PLUG_LED_GPIO);
            out_cfg.mode = GPIO_MODE_OUTPUT;
            out_cfg.pull_up_en = GPIO_PULLUP_DISABLE;
            out_cfg.pull_down_en = GPIO_PULLDOWN_DISABLE;
            out_cfg.intr_type = GPIO_INTR_DISABLE;
            gpio_config(&out_cfg);
            gpio_set_level(PLUG_RELAY_GPIO, 0);
            gpio_set_level(PLUG_LED_GPIO, 0);

            // Button input with pull-up
            gpio_config_t in_cfg = {};
            in_cfg.pin_bit_mask = (1ULL << PLUG_BUTTON_GPIO);
            in_cfg.mode = GPIO_MODE_INPUT;
            in_cfg.pull_up_en = GPIO_PULLUP_ENABLE;
            in_cfg.pull_down_en = GPIO_PULLDOWN_DISABLE;
            in_cfg.intr_type = GPIO_INTR_DISABLE;
            gpio_config(&in_cfg);

            AppNode::init(); // creates the power parameter via definePlug()

            xTaskCreate(buttonTask, "button", 2048, this, 5, nullptr);
        }
    };
} // namespace app
