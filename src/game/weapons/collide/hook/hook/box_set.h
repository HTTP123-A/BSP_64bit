// box_set.h (L 13/12): "does this box touch any of the moving boxes?", four boxes per step (SSE). Same answer as calling Overlap() for each one:
// closed comparisons, a NaN never touches. Harbour of ijn_1_pearl (sampler 13/12): the one-by-one loop took 4 % of the main thread, about 1.4 ms per frame.
#pragma once
#include <xmmintrin.h>
#include <cfloat>
#include <cstdint>
#include <vector>
class BoxSet {
    std::vector<float> raw_;   // 24 floats per group of four: lo x y z, hi x y z; unaligned loads, so the allocator doesn't matter
    size_t count_ = 0;
    float lo_[3] = {FLT_MAX, FLT_MAX, FLT_MAX}, hi_[3] = {-FLT_MAX, -FLT_MAX, -FLT_MAX};   // around all of them
public:
    void add(const float* lo, const float* hi) {
        const size_t group = count_ / 4, slot = count_ % 4;
        if (!slot) {   // empty places: never touch anything
            raw_.resize((group + 1) * 24);
            for (int i = 0; i < 12; ++i) { raw_[group * 24 + i] = FLT_MAX; raw_[group * 24 + 12 + i] = -FLT_MAX; }
        }
        for (int k = 0; k < 3; ++k) {
            raw_[group * 24 + k * 4 + slot] = lo[k]; raw_[group * 24 + 12 + k * 4 + slot] = hi[k];
            if (lo[k] < lo_[k]) lo_[k] = lo[k];
            if (hi[k] > hi_[k]) hi_[k] = hi[k];
        }
        ++count_;
    }
    bool touches(const float* lo, const float* hi) const {
        for (int k = 0; k < 3; ++k) if (!(lo[k] <= hi_[k] && lo_[k] <= hi[k])) return false;
        const __m128 lx = _mm_set1_ps(lo[0]), ly = _mm_set1_ps(lo[1]), lz = _mm_set1_ps(lo[2]);
        const __m128 hx = _mm_set1_ps(hi[0]), hy = _mm_set1_ps(hi[1]), hz = _mm_set1_ps(hi[2]);
        for (const float *p = raw_.data(), *end = p + raw_.size(); p != end; p += 24) {
            __m128 hit = _mm_and_ps(_mm_cmple_ps(lx, _mm_loadu_ps(p + 12)), _mm_cmple_ps(_mm_loadu_ps(p), hx));
            hit = _mm_and_ps(hit, _mm_and_ps(_mm_cmple_ps(lz, _mm_loadu_ps(p + 20)), _mm_cmple_ps(_mm_loadu_ps(p + 8), hz)));
            hit = _mm_and_ps(hit, _mm_and_ps(_mm_cmple_ps(ly, _mm_loadu_ps(p + 16)), _mm_cmple_ps(_mm_loadu_ps(p + 4), hy)));
            if (_mm_movemask_ps(hit)) return true;
        }
        return false;
    }
};
