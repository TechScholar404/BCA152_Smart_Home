#pragma once
#include <cstdint>

namespace app
{
    typedef struct
    {
        uint8_t light_intensity; // 0..100
        float temperature;       // degrees Celsius
    } SensorReading_t;
}
