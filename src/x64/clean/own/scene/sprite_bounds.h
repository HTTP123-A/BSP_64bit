#pragma once
#include <algorithm>
#include <cmath>
#include <emmintrin.h>
#include <limits>
#include <unordered_map>

namespace sprites {
struct Bounds {
    const void* mesh;
    double low[3], high[3];

    bool outside(float x, float y, float z, float distance) const {
        const double normal[] = {x, y, z};
        double farthest = -double(distance), scale = std::abs(farthest);
        for (int i = 0; i < 3; ++i) {
            const double term = normal[i] * (normal[i] < 0 ? low[i] : high[i]);
            farthest += term;
            scale += std::abs(term);
        }
        return farthest < -0.00001*(scale + 1);
    }
};

// Retest the same world bounds for each camera. Never change a shared draw count.
inline thread_local std::unordered_map<const void*, Bounds> buffers;
template<class Corner>
void update(const void* owner, const void* mesh, const Corner* data, int count) {
    if (!mesh || !data || count <= 0) { buffers.erase(owner); return; }
    Bounds box{mesh};
    const double largest = std::numeric_limits<double>::max();
    __m128d low = _mm_set1_pd(largest), high = _mm_set1_pd(-largest);
    box.low[2] = largest;
    box.high[2] = -largest;
    for (int i = 0; i < count * 4; ++i) {
        const auto& q = data[i];
        if (q.isStreak) { buffers.erase(owner); return; }
        const double r = std::abs(double(q.along)) + std::abs(double(q.across));
        const __m128d xy = _mm_set_pd(q.centre.y, q.centre.x);
        const double z = q.centre.z;
        const __m128d magnitude = _mm_andnot_pd(_mm_set1_pd(-0.0), xy);
        if (_mm_movemask_pd(_mm_cmple_pd(magnitude, _mm_set1_pd(largest))) != 3 ||
            !std::isfinite(z) || !std::isfinite(r)) {
            buffers.erase(owner);
            return;
        }
        // On ties keep the new corner, including the sign of zero.
        low = _mm_min_pd(low, _mm_sub_pd(xy, _mm_set1_pd(r)));
        high = _mm_max_pd(high, _mm_add_pd(xy, _mm_set1_pd(r)));
        box.low[2] = std::min(z - r, box.low[2]);
        box.high[2] = std::max(z + r, box.high[2]);
    }
    _mm_storeu_pd(box.low, low);
    _mm_storeu_pd(box.high, high);
    buffers.insert_or_assign(owner, box);
}
}
