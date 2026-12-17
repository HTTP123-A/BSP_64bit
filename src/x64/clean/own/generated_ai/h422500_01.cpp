// by hand: fix_ai, 15.12.2026; the judge: weak
#include "h422500_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h422500 {
namespace {
// the heading of a direction: 0 = along z, clockwise, 0 .. 2 pi
float headingOf(float x, float z) {
    const float angle = std::atan2(double(z), double(x));
    const float heading = 1.5707964f - angle;
    return 0.0f > heading ? heading + 6.2831855f : heading;
}


using CornerRef = Ref<Corner>;

float headingBetween(const Vec2& from, const Vec2& to) {
    const float x = to.x - from.x, z = to.z - from.z;
    const float square = double(z) * z + double(x) * x;
    return square > 1.0f ? headingOf(x, z) : 0.0f;
}

const CornerRef* cornerAfter(const AvoidZone* zone, const CornerRef* corner) {
    const CornerRef* first = zone->corners.get();
    if (zone->count == 0 || corner == first + zone->count - 1 || corner == first + zone->count) return first;
    return corner + 1;
}

const CornerRef* cornerBefore(const AvoidZone* zone, const CornerRef* corner) {
    const CornerRef* first = zone->corners.get();
    if (zone->count == 0) return first;
    return corner == first ? first + zone->count - 1 : corner - 1;
}

Vec2 scaled(const Vec2& way) {
    const double factor = exe::Vector2f_ReciprocalLength(&way);
    return {float(factor * way.x), float(factor * way.z)};
}

// a place at `distance` from a corner, away from the middle of the zone; side: 1 = `ahead` is the corner after it, -1 = the one before it
void placeAtCorner(const AvoidZone* zone, const CornerRef* corner, const Corner* ahead, const CornerRef* behind, float side, float distance, Vec2* out) {
    const Vec2 fromAhead{(*corner)->place.x - ahead->place.x, (*corner)->place.z - ahead->place.z};
    const Corner* here = corner->get();
    const Vec2 fromBehind{here->place.x - (*behind)->place.x, here->place.z - (*behind)->place.z};
    const Vec2 one = scaled(fromAhead), other = scaled(fromBehind);
    Vec2 away{other.x + one.x, other.z + one.z};
    const float square = double(away.z) * away.z + double(away.x) * away.x;
    if (!(square > 1e-6f)) {        // both edges on one line: at right angles to it
        const float x = (*behind)->place.x - here->place.x, z = (*behind)->place.z - here->place.z;
        away = side > 0.0f ? Vec2{z, -x} : Vec2{-z, x};
    }
    away = scaled(away);
    const float farX = away.x * distance, farZ = away.z * distance;
    const Vec2 far{here->place.x + farX, here->place.z + farZ}, near{away.x + here->place.x, away.z + here->place.z};
    *out = far;
    if (distance > 10.0f) exe::AvoidZoneManager_SegmentHitPoint(exe::AvoidZoneManager_GetSingleton(0), zone->field_C, &near, &far, out);
}

// 422500
// the two corners of a zone where the view from a point just passes it. Result: 1 = only on the right, -1 = only on the left, 0 = both or none
s32 AvoidZone_TangentCorners(AvoidZone* self, float x, float z, s32 start, s32 towards, s32 side, float distance, Vec2* left, Vec2* right, s32* leftCorner, s32* rightCorner) {
    const Vec2 point{x, z};
    const s32 count = self->count;
    if (1.0f > distance) distance = 1.0f;
    s32 result = 0, most = -1;        // the corners to look at; -1 = all
    const CornerRef* first = self->corners.get() + start;

    const CornerRef* corner = cornerAfter(self, first);
    const float toPoint = headingBetween((*first)->place, point);
    float turn = exe::Math_SubtractWrappedAngle(toPoint, headingBetween((*first)->place, (*corner)->place));
    bool behind = 0.1f > turn;
    if (towards >= 0) {
        most = towards - start;
        if (most < 0) most += count;
    }
    if (side >= 0 && count >= 0) {
        for (s32 steps = 1; most <= 0 || steps <= most; ++steps) {
            const CornerRef* next = cornerAfter(self, corner);
            const Corner* here = corner->get();
            turn -= here->turn;
            if (turn >= 0.0f && behind) {
                const float edge = headingBetween(here->place, (*next)->place);
                if (0.0f > exe::Math_SubtractWrappedAngle(edge, headingBetween(here->place, point))) {
                    placeAtCorner(self, corner, next->get(), cornerBefore(self, corner), 1.0f, distance, right);
                    *rightCorner = steps + start;
                    if (*rightCorner >= count) *rightCorner -= count;
                    result = 1;
                    break;
                }
            }
            else if (!behind && 0.0f > turn) {
                behind = true;
            }
            if (steps > count) break;
            corner = next;
        }
    }

    const CornerRef* second = cornerAfter(self, first);
    const float toPoint2 = headingBetween((*second)->place, point);
    turn = exe::Math_SubtractWrappedAngle(toPoint2, headingBetween((*second)->place, (*first)->place));
    behind = turn > -0.1f;
    if (towards >= 0) {
        most = start - towards;
        if (most < 0) most += count;
    }
    if (side > 0 || count < 0) return result;
    corner = first;
    for (s32 steps = 1; most <= 0 || steps <= most; ++steps) {
        const CornerRef* next = cornerBefore(self, corner);
        const Corner* here = corner->get();
        turn += here->turn;
        if (0.0f >= turn && behind) {
            const float edge = headingBetween(here->place, (*next)->place);
            if (exe::Math_SubtractWrappedAngle(edge, headingBetween(here->place, point)) > 0.0f) {
                placeAtCorner(self, corner, next->get(), cornerAfter(self, corner), -1.0f, distance, left);
                *leftCorner = start - steps;
                if (*leftCorner < 0) *leftCorner += count;
                return result - 1;
            }
        }
        else if (!behind && turn > 0.0f) {
            behind = true;
        }
        if (steps > count) break;
        corner = next;
    }
    return result;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_AvoidZone_TangentCorners), "auto_ai", "AvoidZone_TangentCorners", GAME_MEMBER(AvoidZone_TangentCorners)},
};
extern "C" const x32::Fn k3a_00422500 = GAME_MEMBER(AvoidZone_TangentCorners); extern "C" void k3_00422500(x32::Cpu& c) { k3a_00422500(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
