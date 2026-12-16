// by hand: fix_network, 15.12.2026; the judge: proven
#include "h70eb00_calls.h"

namespace game::h70eb00 {
namespace {
// 70EB00
// to polish: 5 places without a name
bool ObserverMember_TargetWithinRange(ObserverMember* self, float range) {
    auto* unit_14 = self->unit_14.get();
    const float x = range * range;
    if (!unit_14 || !callVirtual<bool>(unit_14, 23, {6})) return false;
    auto* object = &self->field_18;
    u32 local{};
    Geometry geometry{};
    Object_4 local2{};
    for (s32 i = 0; i < self->field_4F8; ++i) {
        Unit* unit2 = pointer<Unit>(at<s32>(object, i * 52));
        if (unit2 && unit2 != self->unit_14.get()) {
            exe::Unit_WakePointAtDistance(unit_14, at<s32>(object, i * 52 + self->field_500 * 4 + 32), &local2, &geometry, &local);
            const float x_0 = geometry.field_0;
            geometry.field_0 = geometry.field_8;
            geometry.field_4 = 0.0f;
            geometry.field_8 = -0.0f - x_0;
            exe::Geometry_NormalizeVectorWithFloor(&geometry);
            const float x2 = at<float>(object, i * 52 + self->field_500 * 4 + 16);
            local2.field_C = x2 * geometry.field_0;
            local2.field_10 = x2 * geometry.field_4;
            local2.field_14 = x2 * geometry.field_8;
            local2.field_0 = local2.field_C + local2.field_0;
            local2.field_4 += local2.field_10;
            local2.field_8 += local2.field_14;
            if (unit2->poseIsFresh == 0) exe::EntityPose_RefreshWorld(unit2);
            local2.field_18 = local2.field_0 - unit2->worldPosition;
            local2.field_1C = local2.field_4 - unit2->field_100;
            local2.field_20 = local2.field_8 - unit2->field_104;
            const float x_1C = local2.field_1C;
            const float x_18 = local2.field_18;
            const float x_20 = local2.field_20;
            if (x_1C * x_1C + x_18 * x_18 + x_20 * x_20 > x) return false;
        }
    }
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::observerMember::targetWithinRange), "auto_ai", "ObserverMember_TargetWithinRange", GAME_MEMBER(ObserverMember_TargetWithinRange)},
};
const bool installed = install(rows);
}  // namespace
}
