#pragma once
#include <cmath>
#include <cstdint>
#include <limits>

namespace hot { struct Vec3; }
namespace ships {
struct Ship;
struct Leaks;
struct LeakCurve;
LeakCurve& curveOf(const Leaks* shell);
inline LeakCurve& leakState(const void* shell) { return curveOf(static_cast<const Leaks*>(shell)); }
struct LeakCurve {
    float spacing, slope, scale, damage, seconds;
    float mostPerSecond, displacement;
    Ship* ship;
    std::int32_t count;
    float *leak, *water;
    hot::Vec3* places;
    std::uint8_t hasWater;
    float waterSum, leakSum;

    void setRates(float share, float displacement, float& limit) {
        const float rate = float(double(share) * displacement);
        scale = float((double(rate) + rate) / seconds);
        slope = float(double(scale) / damage);
        if (scale > limit) limit = scale;
    }
    int zone(float x, float y, float z, const float* forward, float length, int count) const {
        const double a = forward[0], b = forward[2];
        const double vertical = double(forward[1]) * y;
        const float along = float(b * z + (a * x + vertical));
        const float shifted = float(double(along) + double(length) * 0.5);
        const double cell = double(shifted) / spacing;
        const int half = count >> 1;
        int index = cell >= 0 && cell < 2147483648.0 ? int(cell) : -1;
        if (index < 0) index = 0;
        else if (index >= half) index = half - 1;
        if (double(x) * b - double(z) * a > 0) index += half;
        return index;
    }
    static float power(float value, float exponent) {
        if (value == 0) return 0;
        if (value < 0) value = -0.0f - value;
        if (std::isnan(value)) return value + value;
        if (std::isnan(exponent)) return exponent + exponent;
        // A float square fits exactly in double, including halfway cases.
        if (exponent == 2 && std::isfinite(value)) return float(double(value) * value);
        const double log = double(exponent) * std::log2(double(value));
        if (!std::isfinite(log)) return -std::numeric_limits<float>::quiet_NaN();
        const double whole = std::nearbyint(log);
        const double fraction = std::expm1((log - whole) * std::log(2.0));
        if (whole > 4000) return std::numeric_limits<float>::infinity();
        if (whole < -4000) return 0;
        return float(std::ldexp(1.0 + fraction, int(whole)));
    }
    float add(float amount, float exponent, float& total) const {
        const float relative = float(double(total) / scale);
        const float inverse = float(1.0 / exponent);
        const float previous = float(double(damage) * power(relative, inverse));
        const float next = float((double(previous) + amount) / damage);
        const float rate = float(double(power(next, exponent)) * scale);
        const float delta = float(double(rate) - total);
        total = rate;
        return delta;
    }
};

inline void waterZones(const float* water, int count, float (&sum)[6]) {
    const float step = float(6.0 / count);
    float zone = 0;
    for (int i = 0; i < count; ++i) {
        float& value = sum[int(zone)];
        value = float(double(water[i]) + value);
        zone = float(double(step) + zone);
    }
}
}
