#pragma once

#include <cstdint>

namespace app
{
    inline bool togglePlugPower(bool currentState)
    {
        return !currentState;
    }

    inline bool buttonReleased(bool previous, bool current)
    {
        return !previous && current;
    }

    inline int plugOutputLevel(bool power, bool activeLow)
    {
        return activeLow ? !power : power;
    }

    inline bool isWifiResetPress(uint32_t duration,
                                 uint32_t threshold)
    {
        return duration >= threshold;
    }
}   