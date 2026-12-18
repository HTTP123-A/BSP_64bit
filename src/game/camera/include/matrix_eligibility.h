#pragma once
#include "matrix_candidate.h"

namespace camera::clean {
// Eligibility for the standalone paths at 413920 and B63B30.
// Check float encodings without consuming signaling NaNs or honoring DAZ.
inline bool matrixControlsEligible(unsigned x87Control, unsigned mxcsr) {
    const unsigned precision = x87Control & 0x300;
    return (precision == 0 || precision == 0x200) &&
           (x87Control & 0xc3f) == 0x3f && (mxcsr & 0xffc0) == 0x1f80;
}

inline bool boundedMatrix(const float* matrix, bool requireBasis) {
    for (unsigned row = 0; row < 4; ++row) {
        bool hasBasis = false;
        for (unsigned column = 0; column < 4; ++column) {
            uint32_t bits;
            std::memcpy(&bits, matrix + 4 * row + column, sizeof bits);
            const uint32_t magnitude = bits & 0x7fffffff;
            if (!magnitude) continue;
            // Limit nonzero magnitudes to [2^-8, 2^8].
            if (magnitude < 0x3b800000 || magnitude > 0x43800000) return false;
            if (column < 3) hasBasis = true;
        }
        if (requireBasis && row < 3 && !hasBasis) return false;
    }
    return true;
}

inline bool multiplyEligible(const float* left, const float* dst, const float* right) {
    return disjointOrSame(left, dst) && disjointOrSame(right, dst) &&
           boundedMatrix(left, false) && boundedMatrix(right, false);
}

inline bool inverseEligible(const float* dst, const float* src) {
    return dst != src && disjointOrSame(src, dst) && boundedMatrix(src, true);
}
}
