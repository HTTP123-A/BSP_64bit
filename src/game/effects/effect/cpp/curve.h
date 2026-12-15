// curve.h - values that change over a life, given in pieces over its share (0 .. 100), and the sprite's walk through its pictures.
#pragma once
#include "effect_objects.h"

namespace effect::curve {
template <class Piece> inline const Piece& pieceAt(const Curve* curve, float share) {
    const Piece* piece = ptr<const Piece>(curve->pieces);
    while (piece->to < share) ++piece;
    return *piece;
}
inline float __fastcall straightAt(const Curve* self, Edx, float share) {
    const StraightPiece& p = pieceAt<StraightPiece>(self, share);
    return p.value + (share - p.from) * p.slope;
}
inline float __fastcall cubicAt(const Curve* self, Edx, float share) {
    const CubicPiece& p = pieceAt<CubicPiece>(self, share);
    const float x = share - p.from;
    return x == 0.0f ? p.area : ((p.cubic * x + p.square) * x + p.slope) * x + p.value;        // sic: the wrong field at the start of a piece
}
inline float __fastcall straightArea(const Curve* self, Edx, float share) {
    const StraightPiece& p = pieceAt<StraightPiece>(self, share);
    const float x = share - p.from;
    return (x * p.slope * 0.5f + p.value) * x + p.area;
}
inline float __fastcall cubicArea(const Curve* self, Edx, float share) {
    const CubicPiece& p = pieceAt<CubicPiece>(self, share);
    const float x = share - p.from;
    return (((p.cubic * x * 0.25f + p.square / 3.0f) * x + p.slope * 0.5f) * x + p.value) * x + p.area;
}
// evaluated in place; only the test calls the game, because it compares every function alone
#if defined(GUI_FUZZ)
inline constexpr bool kTestedAlone = true;
#else
inline constexpr bool kTestedAlone = false;
#endif
inline float valueAt(const Curve* curve, float share) {
    if (curve->kind == Curve::kConstant) return curve->constant;
    if (curve->kind == Curve::kStraight) return kTestedAlone ? straightValueAt(curve, share) : straightAt(curve, 0, share);
    return kTestedAlone ? cubicValueAt(curve, share) : cubicAt(curve, 0, share);
}
inline float areaUntil(const Curve* curve, float share) {                    // sum since the birth: speed -> way
    if (curve->kind == Curve::kConstant) return curve->constant * share;
    if (curve->kind == Curve::kStraight) return kTestedAlone ? straightAreaUntil(curve, share) : straightArea(curve, 0, share);
    return kTestedAlone ? cubicAreaUntil(curve, share) : cubicArea(curve, 0, share);
}
// 1 +- spread; draws a number only when there is a spread
inline float randomFactor(const Curve* curve) {
    constexpr float kPerStep = 1.0f / 2147483648.0f;
    return curve->spread == 0.0f ? 1.0f : 1.0f + static_cast<float>(static_cast<int32_t>(nextRandom())) * curve->spread * kPerStep;
}
inline float randomValue(const Curve* curve) {                               // at the birth
    const float factor = randomFactor(curve);
    return valueAt(curve, 0.0f) * factor;
}

// ---- pictures
inline float wholePart(float v) { return v < 8388608.0f && v > -8388608.0f ? static_cast<float>(static_cast<int32_t>(v)) : v; }           // towards 0
inline float fraction(float v) { return v - wholePart(v); }
inline float roundDown(float v) {
    const float whole = wholePart(v);
    return whole > v ? whole - 1.0f : whole;
}
inline uint32_t pictureCount(const EmissionDefinition& kind) { return static_cast<uint32_t>(kind.lastPicture - kind.firstPicture + 1); }
inline float randomPicture(const EmissionDefinition& kind) {
    const uint32_t count = pictureCount(kind);
    return static_cast<float>(static_cast<int32_t>((count != 0 ? nextRandom() % count : 0) + static_cast<uint32_t>(kind.firstPicture)));
}
// the two pictures a sprite fades between, and how far it is
inline float __fastcall advancePicture(Emission* self, Edx) {
    const EmissionDefinition& kind = *self->definition;
    if (!kind.animated) return self->picture;
    const float before = self->picture, exact = self->age * 100.0f / self->life, share = exact < 100.0f ? exact : 100.0f;
    const float now = areaUntil(kind.pictureSpeed, share) * (self->life / 100.0f) * self->pictureShare + self->pictureStart;
    self->picture = now;
    if (!kind.randomPictures) {
        self->nextPicture = now + 1.0f;
        return now;
    }
    const float step = now - before;
    if (fraction(now) + step > 1.0f) {
        self->picture = self->nextPicture;
        self->nextPicture = fraction(self->picture) + randomPicture(kind);
    }
    return step;
}
}  // namespace effect::curve
