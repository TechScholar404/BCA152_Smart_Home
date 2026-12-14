#pragma once
#include <mutex>
#include <ctime>
#include <cstdio>
#include <cstdlib>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_err.h"

#include "AppCommon.hpp"
#include "Ssd1306.hpp"
#include "SensorConfig.h"

namespace app
{
    class AppOled
    {
    private:
        std::mutex m_lock;
        SensorReading_t m_reading{};

        bool m_have_reading = false;
        bool m_connected = false;
        bool m_ok = false;

        Ssd1306 m_display;

        static void drawTask(void *arg)
        {
            AppOled *obj =
                reinterpret_cast<AppOled *>(arg);

            ESP_LOGI("oled", "Display task started");

            while (true)
            {
                SensorReading_t r;
                bool have, connected;

                {
                    std::lock_guard<std::mutex>
                        g(obj->m_lock);

                    r = obj->m_reading;
                    have = obj->m_have_reading;
                    connected = obj->m_connected;
                }

                obj->draw(r, have, connected);

                vTaskDelay(pdMS_TO_TICKS(1000));
            }
        }

        void draw(
            const SensorReading_t &r,
            bool have,
            bool connected)
        {
            char line[24];

            m_display.clear();

            // Date and time.
            time_t now;
            struct tm timeinfo;

            time(&now);
            localtime_r(&now, &timeinfo);

            if (timeinfo.tm_year < (2023 - 1900))
            {
                snprintf(
                    line,
                    sizeof(line),
                    "Syncing time...");
            }
            else
            {
                strftime(
                    line,
                    sizeof(line),
                    "%d %b %H:%M:%S",
                    &timeinfo);
            }

            m_display.drawText(0, 0, line, 1);

            // Sensor readings.
            if (have)
            {
                snprintf(
                    line,
                    sizeof(line),
                    "Light %u",
                    (unsigned)r.light_intensity);

                m_display.drawText(0, 16, line, 2);

                snprintf(
                    line,
                    sizeof(line),
                    "Temp %.1fC",
                    r.temperature);

                m_display.drawText(0, 36, line, 2);
            }
            else
            {
                m_display.drawText(
                    0, 16, "Light --", 2);

                m_display.drawText(
                    0, 36, "Temp --", 2);
            }

            // MQTT connection status.
            snprintf(
                line,
                sizeof(line),
                "MQTT: %s",
                connected
                    ? "Connected"
                    : "Disconnected");

            m_display.drawText(0, 56, line, 1);

            // Refresh display and check errors.
            esp_err_t err = m_display.flush();

            if (err != ESP_OK)
            {
                ESP_LOGW(
                    "oled",
                    "Display refresh failed: %s",
                    esp_err_to_name(err));
            }
        }

    public:
        void init()
        {
            ESP_LOGI("oled", "Initializing SSD1306");

            // Use 100 kHz I2C clock.
            esp_err_t err = m_display.init(
                OLED_I2C_PORT,
                OLED_I2C_SDA,
                OLED_I2C_SCL,
                OLED_I2C_ADDR,
                100000);

            m_ok = (err == ESP_OK);

            if (!m_ok)
            {
                ESP_LOGE(
                    "oled",
                    "Display init failed: %s",
                    esp_err_to_name(err));
            }
            else
            {
                ESP_LOGI(
                    "oled",
                    "SSD1306 initialized successfully");

                // Startup display test.
                m_display.clear();

                m_display.drawText(
                    0, 0, "SMART HOME", 2);

                m_display.drawText(
                    0, 24, "Sensor Node", 1);

                m_display.drawText(
                    0, 40, "OLED READY!", 1);

                err = m_display.flush();

                if (err != ESP_OK)
                {
                    ESP_LOGE(
                        "oled",
                        "Startup display failed: %s",
                        esp_err_to_name(err));
                }
                else
                {
                    ESP_LOGI(
                        "oled",
                        "Startup display successful");
                }

                vTaskDelay(pdMS_TO_TICKS(2000));
            }

            setenv("TZ", OLED_TIMEZONE, 1);
            tzset();
        }

        void start()
        {
            if (m_ok)
            {
                BaseType_t result = xTaskCreate(
                    drawTask,
                    "oled",
                    4096,
                    this,
                    3,
                    nullptr);

                if (result != pdPASS)
                {
                    ESP_LOGE(
                        "oled",
                        "Display task creation failed");
                }
            }
        }

        void updateSensorReading(
            const SensorReading_t &reading)
        {
            std::lock_guard<std::mutex> g(m_lock);

            m_reading = reading;
            m_have_reading = true;
        }

        void updateMqttState(bool connected)
        {
            std::lock_guard<std::mutex> g(m_lock);

            m_connected = connected;
        }
    };
} // namespace app