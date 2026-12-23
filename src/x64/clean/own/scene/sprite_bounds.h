#pragma once
#include <algorithm>
#include <cmath>
#include <emmintrin.h>
#include <cstdint>
#include <limits>
#include <unordered_map>
#include "../../jobs.h"
#include "../../perf_threads.h"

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

// The box of a run of corners. false = a streak or a number that is not finite: then there is no box for the whole buffer.
struct Part { __m128d low, high; double lowZ, highZ; };
template<class Corner>
bool sumCorners(const Corner* data, int from, int to, Part& part) {
    const double largest = std::numeric_limits<double>::max();
    __m128d low = _mm_set1_pd(largest), high = _mm_set1_pd(-largest);
    double lowZ = largest, highZ = -largest;
    for (int i = from; i < to; ++i) {
        const auto& q = data[i];
        if (q.isStreak) return false;
        const double r = std::abs(double(q.along)) + std::abs(double(q.across));
        const __m128d xy = _mm_set_pd(q.centre.y, q.centre.x);
        const double z = q.centre.z;
        const __m128d magnitude = _mm_andnot_pd(_mm_set1_pd(-0.0), xy);
        if (_mm_movemask_pd(_mm_cmple_pd(magnitude, _mm_set1_pd(largest))) != 3 || !std::isfinite(z) || !std::isfinite(r)) return false;
        // On ties keep the new corner, including the sign of zero.
        low = _mm_min_pd(low, _mm_sub_pd(xy, _mm_set1_pd(r)));
        high = _mm_max_pd(high, _mm_add_pd(xy, _mm_set1_pd(r)));
        lowZ = std::min(z - r, lowZ);
        highZ = std::max(z + r, highZ);
    }
    part = {low, high, lowZ, highZ};
    return true;
}
// [perf] threads=1: big buffers are cut into runs that the jobs helpers sum; the runs are joined in their order with the same rule (on ties
// the later one), so the box has the same bits as the plain loop. The helpers only read the corners; each writes its own Part.
inline constexpr int kParallelCorners = 8192, kCornersPerRun = 2048, kMostRuns = 16;
template<class Corner>
bool sumAllCorners(const Corner* data, int corners, Part& all) {
#if defined(_WIN32)                                                      // the jobs pool is Windows only (jobs.cpp); elsewhere the plain loop
    const int runs = std::min(kMostRuns, std::min(jobs::helpers() + 1, corners / kCornersPerRun));
#else
    const int runs = 1;
#endif
    if (!perf::chained() || runs < 2 || corners < kParallelCorners) return sumCorners(data, 0, corners, all);
    Part parts[kMostRuns];
    bool ok[kMostRuns];
#if defined(_WIN32)
    jobs::each(runs, 1, [&](int i) { ok[i] = sumCorners(data, int(int64_t(corners) * i / runs), int(int64_t(corners) * (i + 1) / runs), parts[i]); });
#endif
    for (int i = 0; i < runs; ++i) if (!ok[i]) return false;
    all = parts[0];
    for (int i = 1; i < runs; ++i) {
        all.low = _mm_min_pd(all.low, parts[i].low);
        all.high = _mm_max_pd(all.high, parts[i].high);
        all.lowZ = std::min(parts[i].lowZ, all.lowZ);
        all.highZ = std::max(parts[i].highZ, all.highZ);
    }
    return true;
}
template<class Corner>
void update(const void* owner, const void* mesh, const Corner* data, int count) {
    if (!mesh || !data || count <= 0) { buffers.erase(owner); return; }
    Part all;
    if (!sumAllCorners(data, count * 4, all)) { buffers.erase(owner); return; }
    Bounds box{mesh};
    _mm_storeu_pd(box.low, all.low);
    _mm_storeu_pd(box.high, all.high);
    box.low[2] = all.lowZ;
    box.high[2] = all.highZ;
    buffers.insert_or_assign(owner, box);
}
}
