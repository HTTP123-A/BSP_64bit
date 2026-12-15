#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace ultra::dyncap::clean {
struct BodyGeometry {
    float basis[3][3];
    float translation[3];
    float low[3];
    float high[3];
};
static_assert(sizeof(BodyGeometry) == 72);
static_assert(offsetof(BodyGeometry, low) == 48);

struct Bounds { float lo[3], hi[3]; };

inline bool HasNaN(const Bounds& bounds) {
    // Integer tests also handle signaling NaNs without a floating comparison.
    uint32_t bits[6];
    static_assert(sizeof bits == sizeof bounds);
    std::memcpy(bits, &bounds, sizeof bits);
    for (uint32_t value : bits)
        if ((value & 0x7fffffffU) > 0x7f800000U) return true;
    return false;
}

// Project each local half extent onto the three world axes.
inline Bounds BodyBox(const BodyGeometry& body, float margin) {
    float center[3] = {body.translation[0], body.translation[1], body.translation[2]};
    float radius[3] = {margin, margin, margin};
    for (int i = 0; i < 3; ++i) {
        const float midpoint = 0.5f * (body.low[i] + body.high[i]);
        const float extent = 0.5f * (body.high[i] - body.low[i]);
        for (int k = 0; k < 3; ++k) {
            const float rotation = body.basis[i][k];
            center[k] += midpoint * rotation;
            radius[k] += extent * (rotation < 0 ? -rotation : rotation);
        }
    }
    Bounds result;
    for (int k = 0; k < 3; ++k) {
        result.lo[k] = center[k] - radius[k];
        result.hi[k] = center[k] + radius[k];
    }
    return result;
}
}
