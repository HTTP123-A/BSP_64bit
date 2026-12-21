#pragma once
#include <cstdint>

namespace ships {
struct SmoothedValue {
    float value, minimum, maximum, rate, speed, acceleration;

    bool integrateRate(float target, float seconds) {
        if (seconds <= 0) return false;
        const float span = seconds < 0.2 ? 0.2f : seconds;
        float wanted = float((double(target) - value) / span);
        const double change = double(acceleration) * seconds;
        if (wanted >= rate) {
            const float upper = float(double(rate) + change);
            if (wanted > upper) wanted = upper;
        } else {
            const float lower = float(double(rate) - change);
            if (lower > wanted) wanted = lower;
        }
        rate = wanted;
        if (-speed > rate) rate = -speed;
        else if (rate > speed) rate = speed;
        value = float(double(seconds) * rate + value);
        return true;
    }
};
struct Ship;
struct Estimate {
    float heading, x, y, z;
    SmoothedValue throttle, rudder;
    Ship* ship;
    std::uint8_t first = 1;
    float speed = 0, time = -1;

    float elapsed(float now) {
        if (time > 0 && now < time) time = -1;
        const float seconds = time < 0 ? 0 : now - time;
        if (time < 0) {
            speed = 0;
            first = 1;
        }
        time = now;
        return seconds;
    }
};
Estimate& estimateOf(const void* vehicle);
inline Estimate& estimateOf(std::uint32_t vehicle) {
    return estimateOf(reinterpret_cast<const void*>(std::uintptr_t(vehicle)));
}
void beginEstimate(void* ship);
void endEstimate(void* ship);
}
