#pragma once

#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_rmaker_utils.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

namespace app
{
    class WifiResetButton
    {
    private:
        static constexpr gpio_num_t BUTTON_GPIO = GPIO_NUM_0;

        static void buttonTask(void *)
        {
            bool last = true;
            TickType_t press_start = 0;

            while (true)
            {
                bool now = gpio_get_level(BUTTON_GPIO);

                if (last && !now)
                {
                    press_start = xTaskGetTickCount();
                }

                if (!last && now)
                {
                    TickType_t duration =
                        xTaskGetTickCount() - press_start;

                    if (duration >= pdMS_TO_TICKS(5000))
                    {
                        ESP_LOGI(
                            "sensor",
                            "Wi-Fi reset requested");

                        esp_err_t err =
                            esp_rmaker_wifi_reset(0, 2);

                        if (err != ESP_OK)
                        {
                            ESP_LOGE(
                                "sensor",
                                "Wi-Fi reset failed: %s",
                                esp_err_to_name(err));
                        }
                    }
                }

                last = now;

                vTaskDelay(pdMS_TO_TICKS(30));
            }
        }

    public:
        void init()
        {
            gpio_config_t cfg = {};

            cfg.pin_bit_mask = 1ULL << BUTTON_GPIO;
            cfg.mode = GPIO_MODE_INPUT;
            cfg.pull_up_en = GPIO_PULLUP_ENABLE;
            cfg.pull_down_en = GPIO_PULLDOWN_DISABLE;
            cfg.intr_type = GPIO_INTR_DISABLE;

            ESP_ERROR_CHECK(gpio_config(&cfg));

            if (xTaskCreate(buttonTask,
                            "wifi_reset",
                            3072,
                            nullptr,
                            5,
                            nullptr) != pdPASS)
            {
                ESP_LOGE("sensor",
                         "Wi-Fi reset task creation failed");
            }
        }
    };
} // namespace app
