// xweapons6e6750y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6e6750y_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons6e6750y {
namespace {
// 6E6750
// to polish: 8 places without a name
s32 Projectile_PlaceStepPose(ProjectileTickableEntity* self, float x1) {
    const float x = at<float>(pointer<u8>(at<s32>(self, -208)), 92) * x1;
    const s32 result = call<s32>(u32(at<s32>(pointer<u8>(at<s32>(self, -212)), 44)), advance(self, -212));
    Object_2* object = pointer<Object_2>(at<s32>(self, -580));
    auto* entityPose = as<EntityPose>(advance(self, -580));
    const s32 value = result == 0 ? object->field_114 : object->field_118;
    const s32 result2 = call<s32>(u32(value), entityPose, {x});
    auto* child_3C = self->field_3C.get();
    if (!child_3C) return result2;
    auto* child_C = child_3C->field_C.get();
    if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, result2);
    const s32 result3 = callVirtual<s32>(child_C, 13, {&entityPose->world});
    return result3;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::Projectile_PlaceStepPose), "auto_weapons", "Projectile_PlaceStepPose", GAME_MEMBER(Projectile_PlaceStepPose)},
};
const bool installed = install(rows);
}  // namespace
}
