// unit_decompose_against_wake.cpp - where a point lies against a unit's wake trail (811180). The wake is a ring of 40 points, the
// newest at "current". The nearest wake point picks a segment (with the nearer of its two neighbours); the point is then split into
// the distance along the wake (along the segment, plus the lengths of the newer segments up to it) and the signed distance across it
// (the side from the cross product's up component).
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls
#include "own/shared/exe_frame.h"
#include "own/shared/x87_copy.h"
#include "own/shared/crt_x87.h"
#include "own/shared/vectors.h"

namespace ocean_unit_decompose_against_wake {
namespace {
using namespace ::game;
namespace fn = ::game::exe::fn;
namespace rdata = ::game::exe::var::rdata;

constexpr s32 kWakePoints = 40;                                 // a ring; current is the newest
struct WakePoint { Vec3 position; float angle; float length; float strength; };   // length: the way to the one before
static_assert(sizeof(WakePoint) == 24 && offsetof(WakePoint, length) == 0x10);
struct Unit { u8 unknown00[0xBD8]; WakePoint wake[kWakePoints]; s32 current; };   // BD8, F98
static_assert(offsetof(Unit, wake) == 0xBD8 && offsetof(Unit, current) == 0xF98);

constexpr u32 kFrameBytes = 68;                                 // sub esp,34h and four pushed registers
constexpr s32 kSegmentAt = -12;                                 // the exe's frame place of the segment that normalize works on
constexpr s32 kUnrolled = 4;                                    // the exe sums the lengths four at a time, then one by one

float rounded(double v) { return static_cast<float>(v); }
// the wake point at ring position n (n % 40 as the exe's idiv takes it: a negative n reads before the ring)
const WakePoint& pointAt(const Unit* self, s32 n) { return *(self->wake + n % kWakePoints); }
// the squared length, summed as the exe does: (x*x + y*y) + z*z, rounded to float
float lengthSquared(float x, float y, float z) { return rounded((double(x) * x + double(y) * y) + double(z) * z); }
float lengthSquaredFrom(float px, float py, float pz, const WakePoint& w) {
    return lengthSquared(rounded(double(px) - x87Copy(w.position.x)), rounded(double(py) - x87Copy(w.position.y)),
                         rounded(double(pz) - x87Copy(w.position.z)));
}

// 811180
u32 decompose(Unit* self, const Vec3* point, float* across, float* along) {
    const u32 entry = cpu().esp;
    ExeFrame frame(kFrameBytes);
    const float px = point->x, py = point->y, pz = point->z;
    const s32 first = self->current;

    // the nearest wake point: j steps back from the newest
    float best = global<float>(rdata::rdata_D7A248);
    s32 nearest = -1;
    for (s32 j = 0; j < kWakePoints; ++j) {
        const float d = lengthSquaredFrom(px, py, pz, pointAt(self, first + kWakePoints - j));
        if (best > d) {
            best = d;
            nearest = j;
        }
    }

    // the segment (older, newer): at the ends of the ring the only one, else toward the nearer neighbour
    s32 older, newer;
    if (nearest == 0) {
        older = 1;
        newer = 0;
    } else if (nearest == kWakePoints - 1) {
        older = nearest;
        newer = nearest - 1;
    } else {
        const s32 back = self->current - nearest;
        const float toOlder = lengthSquaredFrom(px, x87Copy(point->y), x87Copy(point->z), pointAt(self, back + kWakePoints - 1));
        const float toNewer = lengthSquaredFrom(px, x87Copy(point->y), x87Copy(point->z), pointAt(self, back + kWakePoints + 1));
        if (toNewer > toOlder) {
            older = nearest + 1;
            newer = nearest;
        } else {
            older = nearest;
            newer = nearest - 1;
        }
    }

    // the segment's direction (normalised by the game in the exe's frame) and the point against its newer end
    s32 now = self->current;
    const WakePoint& from = pointAt(self, now - older + kWakePoints);
    const WakePoint& to = pointAt(self, now - newer + kWakePoints);
    Vec3& segment = frameWord<Vec3>(entry, kSegmentAt);
    segment.x = rounded(double(to.position.x) - from.position.x);
    segment.y = rounded(double(to.position.y) - from.position.y);
    segment.z = rounded(double(to.position.z) - from.position.z);
    call(fn::math::normalize, &segment);
    now = self->current;
    const WakePoint& end = pointAt(self, now - newer + kWakePoints);
    const float rx = rounded(double(end.position.x) - px);
    const float ry = rounded(double(end.position.y) - py);
    const float rz = rounded(double(end.position.z) - pz);
    const float dot = rounded((double(ry) * segment.y + double(rx) * segment.x) + double(rz) * segment.z);

    // along: the projection plus the lengths of the segments from the newest up to this one
    float total = dot;
    s32 summed = 0;
    if (newer + 1 >= kUnrolled) {
        summed = static_cast<s32>((static_cast<u32>(newer + 1) / kUnrolled) * kUnrolled);
        for (s32 j = 0; j < summed; ++j) total = rounded(double(pointAt(self, first + kWakePoints - j).length) + total);
    }
    for (s32 j = summed; j <= newer; ++j) total = rounded(double(pointAt(self, now + kWakePoints - j).length) + total);

    // across: the length of the point's part off the segment, signed by the side
    const float cross = rounded(double(segment.z) * rx - double(rz) * segment.x);
    const s32 side = (0.0f > cross) ? -1 : (cross > 0.0f) ? 1 : 0;
    const float qx = rounded(double(segment.x) * dot);
    const float qy = rounded(double(segment.y) * dot);
    const float qz = rounded(double(dot) * segment.z);
    const float offSquared = lengthSquared(rounded(double(rx) - qx), rounded(double(ry) - qy), rounded(double(rz) - qz));
    const float off = (double(offSquared) > global<double>(rdata::rdata_CE3820)) ? crtSqrt(offSquared) : 0.0f;
    *across = rounded(double(side) * off);
    *along = total;
    return addressOf(across);                                   // the exe leaves the first out pointer in eax
}

x32::Rep rows[] = {
    {0x811180, "ocean_unit_decompose_against_wake", "decompose", GAME_MEMBER(decompose)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_00811180 = GAME_MEMBER(decompose); extern "C" void k3_00811180(x32::Cpu& c) { k3a_00811180(c); }   // K3 direct target
}  // namespace
}  // namespace ocean_unit_decompose_against_wake
