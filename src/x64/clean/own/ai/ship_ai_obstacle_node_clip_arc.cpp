// by hand: fix_ai, 15.12.2026; the judge: proven
#include "ship_ai_obstacle_node_clip_arc_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_ship_ai_obstacle_node_clip_arc {
namespace {
// the heading of a direction: 0 = along z, clockwise, 0 .. 2 pi
float headingOf(float x, float z) {
    const float angle = std::atan2(double(z), double(x));
    const float heading = 1.5707964f - angle;
    return 0.0f > heading ? heading + 6.2831855f : heading;
}


float squareOf(float x, float z) { return double(x) * x + double(z) * z; }

// 9DD010
// shortens an arc of a circle (from heading `from` to heading *to) at the first border of the box that it meets
bool ShipAi_ObstacleNodeClipArc(ShipAi* self, Geometry* center, float radius, float from, float* to) {
    if (self->field_68 != 0 || self->field_69 != 0) return false;
    const float lengthX = self->field_4C * self->field_5C, lengthZ = self->field_50 * self->field_5C;
    const float widthX = self->field_54 * self->field_60, widthZ = self->field_58 * self->field_60;
    const float frontX = self->field_44 + lengthX, frontZ = self->field_48 + lengthZ;
    const float backX = self->field_44 - lengthX, backZ = self->field_48 - lengthZ;
    const Object_3 corners[5] = {{frontX + widthX, frontZ + widthZ}, {frontX - widthX, frontZ - widthZ}, {backX - widthX, backZ - widthZ}, {backX + widthX, backZ + widthZ}, {frontX + widthX, frontZ + widthZ}};
    const float square = radius * radius;
    Object_3 place{};
    const auto* nearest = exe::ShipAi_ObstacleNodeClosestPoint(self, &place, center);
    if (squareOf(nearest->field_0 - center->field_0, nearest->field_4 - center->field_4) > square) return false;
    const auto inside = [center, square](const Object_3& corner) { return square > squareOf(corner.field_0 - center->field_0, corner.field_4 - center->field_4); };
    if (inside(corners[0]) && inside(corners[2]) && inside(corners[3])) return false;        // the exe asks for corner 0 twice and forgets corner 1
    bool shorter = false;
    for (s32 edge = 0; edge < 4; ++edge) {
        Object_3 hits[2]{};
        const s32 count = exe::Geometry_CircleSegmentIntersections(center, &corners[edge], radius, &corners[edge + 1], hits);
        if (count == 0) continue;
        const float arc = exe::Math_SubtractWrappedAngle(*to, from);
        for (s32 i = 0; i < count; ++i) {
            const float turn = exe::Math_SubtractWrappedAngle(headingOf(hits[i].field_0 - center->field_0, hits[i].field_4 - center->field_4), from);
            if (arc > 0.0f ? turn > 0.0f && arc > turn : 0.0f > turn && turn > arc) {
                *to = exe::Math_AddWrappedAngle(from, turn);
                shorter = true;
            }
        }
    }
    return shorter;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAi_ObstacleNodeClipArc), "ai_ship_ai_obstacle_node_clip_arc", "ShipAi_ObstacleNodeClipArc", GAME_MEMBER(ShipAi_ObstacleNodeClipArc)},
};
extern "C" const x32::Fn k3a_009DD010 = GAME_MEMBER(ShipAi_ObstacleNodeClipArc); extern "C" void k3_009DD010(x32::Cpu& c) { k3a_009DD010(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
