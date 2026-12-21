#pragma once
#include <cmath>

namespace visibility {
// Projected radius is 1 - size and varies inversely with distance.
inline bool retain(float size, float from, float to) {
    return (1-size)*1.08f >= 1-to && (1-size)*0.92f <= 1-from;
}
}
