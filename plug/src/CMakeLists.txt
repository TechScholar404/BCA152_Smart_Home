idf_component_register(
    SRCS "plug.cpp"
    INCLUDE_DIRS "."
    REQUIRES ch9_common driver esp_rainmaker app_wifi app_insights
)
