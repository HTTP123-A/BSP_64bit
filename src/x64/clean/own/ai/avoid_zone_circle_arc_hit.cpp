// by hand: fix_ai, 15.12.2026; the judge: proven
#include "avoid_zone_circle_arc_hit_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_avoid_zone_circle_arc_hit {
namespace {
// the heading of a direction: 0 = along z, clockwise, 0 .. 2 pi
float headingOf(float x, float z) {
    const float angle = std::atan2(double(z), double(x));
    const float heading = 1.5707964f - angle;
    return 0.0f > heading ? heading + 6.2831855f : heading;
}


// 41AC60
// does the arc of a circle (from heading `from`, `arc` long, negative = to the left) touch the border of the zone?
bool AvoidZone_CircleArcHit(AvoidZone* self, Geometry* center, float radius, float from, float arc) {
    const float lowX = self->low - radius, lowZ = self->field_18 - radius, highX = self->high + radius, highZ = self->field_20 + radius;
    if (!(center->field_0 >= lowX && highX > center->field_0)) return false;
    if (!(center->field_4 >= lowZ && highZ > center->field_4) || self->count == 0) return false;
    Object_3 before = *self->corners[self->count - 1].field_0.get();
    for (auto* corner = self->corners.get(); corner != self->corners.get() + self->count; ++corner) {
        const Object_3 point = *corner->field_0.get();
        Object_3 hits[2]{};
        const s32 count = exe::Geometry_CircleSegmentIntersections(center, &before, radius, &point, hits);
        for (s32 i = 0; i < count; ++i) {
            const float turn = exe::Math_SubtractWrappedAngle(headingOf(hits[i].field_0 - center->field_0, hits[i].field_4 - center->field_4), from);
            if (arc > 0.0f && turn > 0.0f && arc > turn) return true;
            if (0.0f > arc && 0.0f > turn && turn > arc) return true;
        }
        before = point;
    }
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_AvoidZone_CircleArcHit), "ai_avoid_zone_circle_arc_hit", "AvoidZone_CircleArcHit", GAME_MEMBER(AvoidZone_CircleArcHit)},
};
extern "C" const x32::Fn k3a_0041AC60 = GAME_MEMBER(AvoidZone_CircleArcHit); extern "C" void k3_0041AC60(x32::Cpu& c) { k3a_0041AC60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
