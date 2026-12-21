// xscene8dc210y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/unit_state.h"   // the launches and locked guns of a unit live in its owner
#include "xscene8dc210y_calls.h"
#include "own/weapons/crews/state/target.h"

namespace game::xscene8dc210y {
namespace {
// 8FC080
// to polish: block left with break
void GunBot_DepthChargeTick(GunBot* self, float x1) {
    do {
        auto* resolveObject = as<Object_11>(::weapons::crewTargetOf(self).resolve());
        auto* entityPose_50 = self->entityPose_50.get();
        if (resolveObject) {
            s32 value{};
            do {
                if (resolveObject->field_5D == 0 && entityPose_50) {
                    auto* parent = entityPose_50->parent.get();
                    if (parent && parent->field_5D == 0 && exe::Party_RelativeTo(entityPose_50->party_54, resolveObject->field_54) != 0) {
                        value = 0;
                        break;
                    }
                }
                value = 1;
            } while (false);
            if (u8(value) == 0) break;
        }
        callVirtual(self, 14 /* SetFireTargetArtilleryGunnerClass */, {0});
    } while (false);
    exe::GunBot_IdleRestTimer(self, x1, self->field_58);
    const float x_60 = self->field_60;
    Math math{};
    math.field_0 = x_60;
    u32 value2{};
    if (x_60 > 0.0f) {
        self->field_60 = math.field_0 - x1;
        value2 = 0x1000000u;
    }
    else {
        value2 = 0u;
    }
    const s32 value_1AC = self->entityPose_50->field_1AC;
    if ((value_1AC == 8 || exe::PartySlot_IsAiHeld(value_1AC)) && self->field_58 && callVirtual<s32>(self, 17 /* GetFireTargetEntity */) != 0) {
        math.field_0 = self->field_5C - x1;
        const float x_0 = math.field_0;
        self->field_5C = x_0;
        if (!(x_0 > 0.0f)) {
            self->field_5C = 0.1f;
            auto* entityPose_34 = self->field_58->field_3F8->entityPose_34.get();
            auto* entityPose_502 = self->entityPose_50.get();
            const s32 worldValid = entityPose_502->worldValid;
            math.field_0 = entityPose_34->field_DC;
            if (worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_502, entityPose_34);
            Math math4{};
            math4.field_0 = entityPose_502->field_FC;
            math4.field_4 = entityPose_502->field_100;
            math4.field_8 = entityPose_502->field_104;
            auto* result = callVirtual<EntityPose*>(self, 17 /* GetFireTargetEntity */);
            if (result->worldValid == 0) exe::EntityPose_RefreshWorld(result, result);
            const float x_104 = result->field_104;
            math4.field_C = result->field_FC;
            const float x_100 = result->field_100;
            math4.field_10 = x_100;
            math4.field_14 = x_104;
            if (x_100 > -2.0f) {
                callVirtual(self->field_58.get(), 122, {0});
            }
            else {
                Math math2{};
                Math math3{};
                Vec3 place{};
                u32 local[3]{};
                s32 value3{};
                do {
                    math2.field_0 = 0.0f;
                    math.field_0 = (math4.field_4 - math4.field_10 - 15.0f) / math.field_0;
                    auto* result2 = callVirtual<Object_16*>(self, 17 /* GetFireTargetEntity */);
                    const float maxFloatByRef = exe::Math_MaxFloatByRef(&math2, &math);
                    const s32 scaleTo = exe::Vector3f_ScaleTo(callVirtual<Vector3f*>(result2, 13, {local}), &math3, maxFloatByRef);
                    exe::Vector3f_AddTo(exe::EntityPose_GetWorldPositionRefreshed(callVirtual<EntityPose*>(self, 17 /* GetFireTargetEntity */)), &place, scaleTo);
                    const float x_02 = math4.field_0;
                    const s32 value4 = self->field_34 * 5;
                    math3.field_0 = x_02 - place.x;
                    const float x_8 = math4.field_8;
                    math3.field_4 = x_8 - place.z;
                    math4.field_0 = x_02 - math4.field_C;
                    math4.field_4 = x_8 - math4.field_14;
                    const float x_03 = math4.field_0;
                    math4.field_0 = 1e+04f;
                    const float x_4 = math4.field_4;
                    math2.field_0 = x_03 * x_03 + x_4 * x_4;
                    const float x_42 = math3.field_4;
                    const float x_04 = math3.field_0;
                    math.field_0 = x_42 * x_42 + x_04 * x_04;
                    const float x = at<float>(g_E19988, value4 * 4 + 12);
                    math3.field_0 = x * x;
                    math2.field_0 = exe::Math_MinFloatByRef(&math, &math2);
                    const float maxFloatByRef2 = exe::Math_MaxFloatByRef(&math4, &math3);
                    if (maxFloatByRef2 > math2.field_0) {
                        const float x_602 = self->field_60;
                        part<u8>(math.field_0, 0) = 1;
                        if (!(x_602 > 0.0f)) {
                            auto* child_3F0 = self->field_58->field_3F0.get();
                            if (!child_3F0 || !((u8(::units::stateOf(child_3F0).lockedWeapons) >> 3) & 1)) {
                                value3 = 1;
                                break;
                            }
                        }
                    }
                    part<u8>(math.field_0, 0) = 0;
                    value3 = 0;
                } while (false);
                callVirtual(self->field_58.get(), 122, {math.field_0});
                if (u8(value3) != 0) {
                    if (value2 >> 24 == 0u) self->field_60 -= x1;
                    auto* object_18 = g_E19988.get();
                    const s32 value5 = self->field_34 * 5;
                    auto* object = as<Object_19>(advance(object_18, value5 * 4));
                    if (object_18->items_14[value5] > self->field_60) {
                        self->field_60 = exe::Random_UniformFloatRange(1, object->field_18, object->field_1C);
                    }
                }
            }
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::GunBot_DepthChargeTick), "auto_scene", "GunBot_DepthChargeTick", GAME_MEMBER(GunBot_DepthChargeTick)},
};
const bool installed = install(rows);
}  // namespace
}
