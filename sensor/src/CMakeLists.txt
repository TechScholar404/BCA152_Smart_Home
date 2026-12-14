idf_component_register(
    SRCS "sensor.cpp"
    INCLUDE_DIRS "."
    REQUIRES ch9_common driver i2cdev tsl2561 bmp280
             esp_rainmaker app_wifi app_insights
)
