// by hand: fix_menu, 15.12.2026; the judge: weak
#include "hc386e0_calls.h"

namespace game::hc386e0 {
namespace {
// C386E0
s32 DYN_ConvexMeshShape_SupportPointF32(ConvexMeshShape_Dyn* self, Vec3* to, Vec3* to2, Object_2* object) {
    const float x = to2->x;
    const s32 value_210 = self->field_210;
    const float y = to2->y;
    const float z = to2->z;
    const float x2 = x * object->field_0 + object->field_4 * y + object->field_8 * z;
    Vec3 place{};
    place.x = x2;
    const float x3 = object->field_10 * y + object->field_C * x + object->field_14 * z;
    place.y = x3;
    const float x4 = x * object->field_18 + y * object->field_1C + z * object->field_20;
    place.z = x4;
    exe::DYN_ConvexHull_FindSupportVertex(value_210, to, &place);
    const float x5 = to->x;
    const float y2 = to->y;
    const float z2 = to->z;
    const float x_24 = object->field_24;
    const float x6 = x5 * object->field_0 + y2 * object->field_C + z2 * object->field_18 + x_24;
    place.x = x6;
    const float x_28 = object->field_28;
    const float x7 = object->field_10 * y2 + object->field_4 * x5 + object->field_1C * z2 + x_28;
    place.y = x7;
    const s32 y3 = bitsOf(place.y);
    const float x_2C = object->field_2C;
    const float x8 = x5 * object->field_8 + y2 * object->field_14 + z2 * object->field_20 + x_2C;
    to->x = place.x;
    to->y = floatOf(y3);
    place.z = x8;
    const s32 z3 = bitsOf(place.z);
    to->z = floatOf(z3);
    return z3;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::physics::DYN_ConvexMeshShape_SupportPointF32), "auto_physics", "DYN_ConvexMeshShape_SupportPointF32", GAME_MEMBER(DYN_ConvexMeshShape_SupportPointF32)},
};
const bool installed = install(rows);
}  // namespace
}
