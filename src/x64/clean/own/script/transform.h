#pragma once
#include "types.h"
#include "../shared/working_precision.h"

namespace script {
// Keep each coordinate at the thread's precision until the translation is added.
inline Vec3 worldPoint(const Vec3& p, const Matrix& m) {
    const game::WorkingPrecision rounded;
    const auto coordinate = [&](int i, float translation) {
        const double x = rounded(double{p.x} * m.right[i]);
        const double y = rounded(double{p.y} * m.up[i]);
        const double z = rounded(double{p.z} * m.forward[i]);
        return static_cast<float>(rounded(rounded(x + y) + z) + translation);
    };
    return {coordinate(0, m.place.x), coordinate(1, m.place.y), coordinate(2, m.place.z)};
}
}  // namespace script
