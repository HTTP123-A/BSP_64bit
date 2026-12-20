// curves.h - a value that changes over a life. The share of the life runs from 0 to 100.
// In the particle files a curve is written as one of
//   Const V
//   Linear N  t v  t v ...                                   straight lines between N points
//   Hermite N  t v  in.t in.v  out.t out.v ...               smooth; in / out = direction in which the curve reaches and leaves the point
// The first point must stand at 0 and the last one at 100.
#pragma once
#include "../shared/vectors.h"
#include "particle_text.h"

namespace effects {
using namespace game;

struct StraightPiece { float from, to, value, slope, area; };             // area = under the curve up to from
struct CubicPiece { float from, to, area, cubic, square, slope, value; };
struct Curve {
    enum Kind : u16 { kConstant, kStraight, kCubic };
    float spread;                                                         // each particle takes up to this share more, by chance
    union { float constant; Ref<void> pieces; };
    u8 count, room;
    Kind kind;

    float at(float share) const;
    float areaTo(float share) const;
    float highest() const;                                                // with the largest chance part
    template <class PIECE> PIECE* piecesAs() const { return static_cast<PIECE*>(pieces.get()); }
    void start();
    void makeRoom(u8 wanted);
    void append(const StraightPiece& piece);
    void append(const CubicPiece& piece);
    void destroy();                                                       // the pieces only, the curve goes back to its pool
};
static_assert(sizeof(Curve) == 12);

Curve* newCurve();
void endCurve(Ref<Curve>& curve);                                         // and forget it; null is allowed
void giveBackCurve(const Ref<Curve>& curve);                              // DIFFS1219: the same, but the field keeps its word (AFFDF0 + B00090 with no store after: B00FB0, B088B0 ...)
float randomFactor(const Curve* curve);                                   // 1 ... 1 + spread

// the points of a curve while its line is read
struct CurveKey {
    enum Place : s32 { kFirst, kMiddle, kLast };
    struct Direction { float x, y; };
    float time, value;
    Direction in, out;
    Place place;
    float cubic, square, slope, start;                                    // the piece that begins here
    void findPiece(const CurveKey& next);
};
static_assert(sizeof(CurveKey) == 0x2C);
struct CurveKeys {
    Array<CurveKey> keys;
    Curve::Kind kind;
    u16 unused0E;

    void construct();
    void destroy();
    void reserve(s32 wanted);
    s32 insert(const CurveKey& key);                                      // by time; answers its place
    void startFlat(float first, float last);                              // two points
    bool read(const char* line);                                          // AFC470: "Const V", "Linear N ..." or "Hermite N ..."
    float first() const { return keys.isEmpty() ? 0.0f : keys[0].value; }
    Curve* makeCurve();
private:
    bool readPoints(const char* line, bool smooth);
};
static_assert(sizeof(CurveKeys) == 0x10);
}  // namespace effects
