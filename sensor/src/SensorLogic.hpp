#pragma once
#include <cstdint>

namespace app
{
    inline constexpr uint8_t lightIntensityFromLux(uint32_t lux)
    {
        return lux > 2048
            ? 100
            : static_cast<uint8_t>((lux * 100) / 2048);
    }

    inline constexpr bool sensorReadingsValid(
        bool temperatureValid,
        bool lightValid)
    {
        return temperatureValid && lightValid;
    }
}