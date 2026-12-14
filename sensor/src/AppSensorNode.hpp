#pragma once
#include <cstring>
#include <cstdint>
#include <functional>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sdkconfig.h"
#include "driver/gpio.h"
#include "driver/i2c.h"

#include "tsl2561.h"
#include "bmp280.h"

#include "AppNode.hpp"
#include "AppCommon.hpp"
#include "SensorConfig.h"
#include "SensorLogic.hpp"

// Use 100 kHz for stable I2C communication.
#define SENSOR_I2C_CLOCK_HZ 100000

namespace app
{
    using SensorReadingCb_f =
        std::function<void(const SensorReading_t &)>;

    class AppSensorNode : public AppNode
    {
    private:
        SensorReadingCb_f m_reading_cb;

        // Initialize sensor structures during construction.
        tsl2561_t m_light_sensor{};
        bmp280_t m_temp_sensor{};

        esp_rmaker_param_t *m_light_rmaker_param = nullptr;
        esp_rmaker_param_t *m_temp_rmaker_param = nullptr;

        static void defineSensor(
            esp_rmaker_device_t *device,
            void *arg)
        {
            AppSensorNode *obj =
                reinterpret_cast<AppSensorNode *>(arg);

            obj->m_light_rmaker_param =
                esp_rmaker_intensity_param_create(
                    "light-intensity", 0);

            esp_rmaker_device_add_param(
                device, obj->m_light_rmaker_param);

            esp_rmaker_device_assign_primary_param(
                device, obj->m_light_rmaker_param);

            obj->m_temp_rmaker_param =
                esp_rmaker_temperature_param_create(
                    "temperature", 0);

            esp_rmaker_device_add_param(
                device, obj->m_temp_rmaker_param);
        }

        static void readSensor(void *arg)
        {
            AppSensorNode *obj =
                reinterpret_cast<AppSensorNode *>(arg);

            float pressure = 0;
            float temperature = 0;
            float humidity = 0;
            uint32_t lux = 0;

            while (true)
            {
                vTaskDelay(pdMS_TO_TICKS(10000));

                esp_err_t t_err = bmp280_read_float(
                    &obj->m_temp_sensor,
                    &temperature,
                    &pressure,
                    &humidity);

                esp_err_t l_err = tsl2561_read_lux(
                    &obj->m_light_sensor, &lux);

                if (!sensorReadingsValid(
                        t_err == ESP_OK,
                        l_err == ESP_OK))
                {
                    ESP_LOGW(
                        "sensor",
                        "read failed (temp=%d, light=%d)",
                        (int)t_err,
                        (int)l_err);

                    continue;
                }

                SensorReading_t reading{
                    lightIntensityFromLux(lux),
                    temperature
                };

                if (obj->m_connected)
                {
                    esp_rmaker_param_update_and_report(
                        obj->m_temp_rmaker_param,
                        esp_rmaker_float(
                            reading.temperature));

                    esp_rmaker_param_update_and_report(
                        obj->m_light_rmaker_param,
                        esp_rmaker_int(
                            reading.light_intensity));
                }

                if (obj->m_reading_cb != nullptr)
                {
                    obj->m_reading_cb(reading);
                }
            }
        }

    public:
        AppSensorNode()
            : AppNode({
                "Sensor Node",
                "esp.node.sensor",
                "Sensor",
                "esp.device.sensor",
                defineSensor,
                this
            }),
            m_reading_cb(nullptr)
        {
        }

        void init() override
        {
            static bmp280_params_t bme280_sensor_params;

            memset(
                &m_light_sensor, 0, sizeof(tsl2561_t));

            memset(
                &m_temp_sensor, 0, sizeof(bmp280_t));

            ESP_ERROR_CHECK(i2cdev_init());

            // Initialize TSL2561.
            ESP_ERROR_CHECK(
                tsl2561_init_desc(
                    &m_light_sensor,
                    TSL2561_I2C_ADDR_FLOAT,
                    SENSOR_I2C_PORT,
                    SENSOR_I2C_SDA,
                    SENSOR_I2C_SCL));

            // Set TSL2561 I2C speed to 100 kHz.
            m_light_sensor.i2c_dev.cfg.master.clk_speed =
                SENSOR_I2C_CLOCK_HZ;

            ESP_ERROR_CHECK(
                tsl2561_init(&m_light_sensor));

            // Initialize BME280.
            ESP_ERROR_CHECK(
                bmp280_init_default_params(
                    &bme280_sensor_params));

            ESP_ERROR_CHECK(
                bmp280_init_desc(
                    &m_temp_sensor,
                    BMP280_I2C_ADDRESS_0,
                    SENSOR_I2C_PORT,
                    SENSOR_I2C_SDA,
                    SENSOR_I2C_SCL));

            // Set BME280 I2C speed to 100 kHz.
            m_temp_sensor.i2c_dev.cfg.master.clk_speed =
                SENSOR_I2C_CLOCK_HZ;

            ESP_ERROR_CHECK(
                bmp280_init(
                    &m_temp_sensor,
                    &bme280_sensor_params));

            AppNode::init();
        }

        void start() override
        {
            AppNode::start();

            xTaskCreate(
                readSensor,
                "sensor",
                4096,
                this,
                5,
                nullptr);
        }

        void setReadingCb(SensorReadingCb_f cb)
        {
            m_reading_cb = cb;
        }
    };
}