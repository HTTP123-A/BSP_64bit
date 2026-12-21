#pragma once
#include <array>
#include <span>

namespace game::ai {
struct RangeCurve;
void clearDamageProfile(RangeCurve* curve);
RangeCurve* clearCurve(RangeCurve* curve);
float curvePeak(RangeCurve* curve);
float curveReach(RangeCurve* curve);
}

namespace game::ai::ranges {
inline constexpr float fightMetres = 3000.0f;
inline constexpr float nearMetres = 2000.0f;
inline constexpr float approachMetres = 1000.0f;
inline constexpr float leadSeconds = 12.0f;
inline constexpr int navigationSide = 240;
inline constexpr float navigationCellMetres = 100.0f;

inline constexpr float mapMetres = navigationSide * navigationCellMetres;
inline constexpr float halfMapMetres = mapMetres / 2;
// Empty terrain layers use a coarse grid until the archive supplies its own dimensions.
inline constexpr int emptyLayerSide = 10;
inline constexpr float emptyCellMetres = mapMetres / emptyLayerSide;

inline constexpr int curveCells = 60;
inline constexpr float cellMetres = 50.0f;
inline constexpr float sampleStep = cellMetres / 2;
using Curve = std::array<float, curveCells>;

struct DamageProfile {
    Curve values;
};

inline float peak(std::span<const float> values) {
    if (values.empty()) return 0;
    float best = values.front();
    for (float value : values.subspan(1))
        if (value > best) best = value;
    return best;
}
inline float effectiveRange(std::span<const float> values) {
    while (!values.empty() && !(values.back() > 0)) values = values.first(values.size() - 1);
    return float(values.size()) * cellMetres;
}
}
