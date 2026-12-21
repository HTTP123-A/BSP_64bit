// xai902920y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/unit_state.h"   // the launches and locked guns of a unit live in its owner
#include "xai902920y_calls.h"
#include "own/weapons/crews/state/target.h"

namespace game::xai902920y {
namespace {
// 902920
// to polish: block left with break, long
void GunBot_LeadAimTick(GunBot* self, u32 arg1) {
    Object_5 local3{};
    local3.field_0 = floatOf(arg1);
    const ::weapons::OrderTarget& ordered = ::weapons::crewTargetOf(self);
    do {
        auto* resolveObject = as<Unit>(ordered.resolve());
        auto* child_50 = self->field_50.get();
        if (resolveObject) {
            s32 value{};
            do {
                if (resolveObject->gone == 0 && child_50) {
                    auto* child_3C = child_50->field_3C.get();
                    if (child_3C && child_3C->field_5D == 0 && exe::Party_RelativeTo(child_50->party_54, resolveObject->side) != 0) {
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
    exe::GunBot_IdleRestTimer(self, local3.field_0, self->field_5C);
    const s32 value_1AC = self->field_50->field_1AC;
    if ((value_1AC != 8 && !exe::PartySlot_IsAiHeld(value_1AC)) || self->field_5C == 0 || callVirtual<s32>(self, 17 /* GetFireTargetEntity */) == 0) {
        return;
    }
    auto* child_502 = self->field_50.get();
    if (!child_502 || !callVirtual<bool>(child_502, 23, {5})) child_502 = nullptr;
    const s32 value_5C = self->field_5C;
    GunBot gunBot2{};
    s32 result{};
    s32 value_50{};
    s32 result2{};
    GunBot* worldPositionRefreshed{};
    if (pointer<EntityPose>(value_5C)->field_3F4->field_95 != 0 && child_502) {
        auto* child_34 = pointer<EntityPose>(value_5C)->field_3F8->field_34.get();
        result2 = callVirtual<s32>(child_502, 13, {&gunBot2.field_24});
        result = callVirtual<s32>(self, 17 /* GetFireTargetEntity */);
        value_50 = child_34->field_50;
        worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(self->field_5C);
    }
    else {
        auto* child_3F8 = pointer<EntityPose>(value_5C)->field_3F8.get();
        auto* child_342 = child_3F8->field_34.get();
        if (pointer<EntityPose>(value_5C)->worldValid == 0) exe::EntityPose_RefreshWorld(value_5C, child_3F8);
        result = callVirtual<s32>(self, 17 /* GetFireTargetEntity */);
        value_50 = child_342->field_50;
        worldPositionRefreshed = pointer<GunBot>(value_5C + 252);
        result2 = game::exe::var::nowhere;
    }
    Object_4 local2{};
    exe::GunBot_InterceptSolution(worldPositionRefreshed, result, value_50, result2, advance(&gunBot2, 24), &local2);
    Transform* transform = pointer<Transform>(at<s32>(pointer<u8>(self->field_5C), 972));
    if (!(transform->flags & 2)) exe::Transform_RefreshWorldMatrix(transform);
    const s32 value_5C2 = self->field_5C;
    gunBot2.field_C = transform->field_120;
    gunBot2.field_10 = transform->field_124;
    auto* entityPose_3F0 = pointer<EntityPose>(value_5C2)->entityPose_3F0.get();
    gunBot2.field_14 = transform->field_128;
    GunBot gunBot{};
    exe::GunBot_WorldDirectionToGunAngles(advance(&gunBot2, 24), &gunBot2.field_C, exe::EntityPose_GetDerivedAffineInverse(entityPose_3F0), &gunBot);
    double value_0 = local3.field_0;
    float local{};
    local = float(self->field_60 - value_0);
    const double local4 = local;
    self->field_60 = float(local4);
    if (0.0 > local4) {
        local = float(0.0);
        at<double>(&gunBot2, 12) = exe::Math_InterpolateClamped(0, 1.0f, 6.0f, s32(floatBits(0.2f)), float(double(self->field_34)));
        const double uniformFloatRange = exe::Random_UniformFloatRange(1, 3.0f, 8.0f);
        const s32 value2 = self->field_34 * 16;
        self->field_60 = float(uniformFloatRange * at<double>(&gunBot2, 12));
        auto* object_14 = g_E19998.get();
        auto* object = as<Object_15>(&object_14->items_0[value2]);
        if (at<float>(object_14, value2 + 12) > 0.0) {
            auto* result3 = callVirtual<Object_16*>(self, 17 /* GetFireTargetEntity */);
            gunBot2.field_C = float(0.0);
            gunBot2.field_10 = float(0.0);
            gunBot2.field_14 = float(0.0);
            gunBot2.field_0 = float(0.800000011920929);
            gunBot2.field_4 = float(0.5);
            gunBot2.field_8 = float(0.800000011920929);
            callVirtual(result3, 64, {&gunBot2.field_24, &gunBot2, &gunBot2.field_C, -1.0f, 1.0f, 1.0f, 1.0f});
            exe::Vector3f_TransformAffinePointViaScratch(advance(&gunBot2, 24), &gunBot2.field_24, exe::EntityPose_GetWorldMatrix(callVirtual<EntityPose*>(self, 17 /* GetFireTargetEntity */)));
            Transform* transform2 = pointer<Transform>(at<s32>(pointer<u8>(self->field_5C), 972));
            const s32 value3 = transform2->flags & 2;
            gunBot2.field_1C = float(gunBot2.field_1C + 1.0);
            if (value3 == 0) exe::Transform_RefreshWorldMatrix(transform2);
            const s32 value_5C3 = self->field_5C;
            gunBot2.field_0 = transform2->field_120;
            gunBot2.field_4 = transform2->field_124;
            auto* entityPose_3F02 = pointer<EntityPose>(value_5C3)->entityPose_3F0.get();
            gunBot2.field_8 = transform2->field_128;
            exe::GunBot_WorldDirectionToGunAngles(advance(&gunBot2, 24), &gunBot2, exe::EntityPose_GetDerivedAffineInverse(entityPose_3F02), &gunBot2.field_C);
            object = as<Object_15>(g_E19998.get() + self->field_34);
            const double subtractWrappedAngle = exe::Math_SubtractWrappedAngle(gunBot2.field_10, gunBot.field_4);
            const double addWrappedAngle = exe::Math_AddWrappedAngle(exe::Math_SubtractWrappedAngle(gunBot2.field_C, gunBot.field_0), subtractWrappedAngle);
            local = float(addWrappedAngle * object->field_C);
        }
        const double uniformFloatRange2 = exe::Random_UniformFloatRange(1, 0, object->field_14);
        local = float(uniformFloatRange2 * 3.1415927410125732 / 180.0 + local);
        if (ordered.resolve() && callVirtual<bool>(as<Unit>(ordered.resolve()), 23, {6})) {
            double value4{};
            if (!exe::Unit_RoleIsAiHeld(as<Unit>(ordered.resolve()), 0)) {
                auto* singleton = exe::GameSettings_GetSingleton(0);
                value4 = double(local) / singleton->field_754;
            }
            else {
                auto* singleton2 = exe::GameSettings_GetSingleton(0);
                value4 = double(local) / singleton2->field_750;
            }
            local = float(value4);
        }
        gunBot2.field_0 = exe::RandomThreads_NormalSample(1, 0, local);
        gunBot2.field_4 = exe::RandomThreads_NormalSample(1, 0, local);
        gunBot2.field_C = float(gunBot2.field_0 - floatOf(self->field_64.field_0));
        gunBot2.field_10 = float(double(gunBot2.field_4) - self->field_64.field_4);
        local = self->field_60;
        const double local5 = local;
        gunBot2.field_0 = float(gunBot2.field_C / local5);
        gunBot2.field_4 = float(gunBot2.field_10 / local5);
        at<float>(self, 108) = gunBot2.field_0;
        self->field_70 = gunBot2.field_4;
        value_0 = local3.field_0;
    }
    auto* math = &self->field_64;
    gunBot2.field_C = float(at<float>(self, 108) * value_0);
    gunBot2.field_10 = float(value_0 * self->field_70);
    math->field_0 = bitsOf(float(floatOf(math->field_0) + gunBot2.field_C));
    math->field_4 = float(double(gunBot2.field_10) + math->field_4);
    const double value_02 = floatOf(math->field_0);
    local3.field_0 = float(25.0 / local2.field_0);
    if (value_02 > 0.0) {
        local = float(value_02);
    }
    else {
        local = float(-0.0 - value_02);
    }
    if (local > local3.field_0) {
        local = float(-0.0 - local3.field_0);
        exe::Math_ClampInPlace(math, &local, &local3);
        self->field_60 = float(1.0);
        gunBot2.field_C = float(floatOf(math->field_0) * -0.5);
        gunBot2.field_10 = float(-0.5 * math->field_4);
        at<float>(self, 108) = gunBot2.field_C;
        self->field_70 = gunBot2.field_10;
    }
    const double value_4 = self->field_64.field_4;
    auto* math2 = as<Math>(&self->field_64.field_4);
    if (value_4 > 0.0) {
        local = float(value_4);
    }
    else {
        local = float(-0.0 - value_4);
    }
    if (local > local3.field_0) {
        local = float(-0.0 - local3.field_0);
        exe::Math_ClampInPlace(math2, &local, &local3);
        self->field_60 = float(1.0);
        gunBot2.field_C = float(floatOf(math->field_0) * -0.5);
        gunBot2.field_10 = float(-0.5 * math->field_4);
        at<float>(self, 108) = gunBot2.field_C;
        self->field_70 = gunBot2.field_10;
    }
    gunBot.field_0 = exe::Math_AddWrappedAngle(gunBot.field_0, math->field_0);
    gunBot.field_4 = exe::Math_AddWrappedAngle(gunBot.field_4, math2->field_0);
    double value_42 = gunBot.field_4;
    if (0.0 > value_42) {
        gunBot.field_4 = float(value_42 * 0.5);
        value_42 = gunBot.field_4;
    }
    do {
        const s32 value_5C4 = self->field_5C;
        auto* child_3F82 = pointer<EntityPose>(value_5C4)->field_3F8.get();
        part<u8>(local3.field_0, 0) = 0;
        if (child_3F82 && child_3F82->field_34 && exe::TurningGun_SetTargetAngles(value_5C4, gunBot.field_0, value_42) != 0) {
            const s32 value_5C5 = self->field_5C;
            const double value_03 = local2.field_0;
            local2.field_0 = float(pointer<EntityPose>(value_5C5)->field_3F8->field_34->field_60 * 0.8999999761581421);
            if (local2.field_0 > value_03) {
                const double subtractWrappedAngle2 = exe::Math_SubtractWrappedAngle(pointer<EntityPose>(value_5C5)->field_480, gunBot.field_0);
                const s32 value_5C6 = self->field_5C;
                local2.field_0 = float(subtractWrappedAngle2);
                const double value_484 = pointer<EntityPose>(value_5C6)->field_484;
                local = floatOf(bitsOf(local2.field_0) & 0x7FFFFFFFu);
                local2.field_0 = exe::Math_SubtractWrappedAngle(value_484, gunBot.field_4);
                local2.field_0 = floatOf(bitsOf(local2.field_0) & 0x7FFFFFFFu);
                if (0.0872664675116539 > double(local2.field_0) + local) {
                    EntityPose* entityPose = pointer<EntityPose>(at<s32>(pointer<u8>(self->field_5C), 1008));
                    part<u8>(local3.field_0, 0) = 1;
                    if (!entityPose || !(::units::stateOf(entityPose).lockedWeapons & 1)) break;
                }
            }
            part<u8>(local3.field_0, 0) = 0;
        }
    } while (false);
    auto* result4 = callVirtual<Object_18*>(self, 17 /* GetFireTargetEntity */);
    if (result4) callVirtual(result4, 23, {2});
    callVirtual(pointer<void>(self->field_5C), 122, {local3.field_0});
}

// 9030C0
// to polish: block left with break
void GunBot_BallisticAimAndFireTick(GunBot* self, u32 arg1) {
    Object_4 local{};
    local.field_0 = floatOf(arg1);
    do {
        auto* resolveObject = as<Unit>(::weapons::crewTargetOf(self).resolve());
        auto* child_50 = self->field_50.get();
        if (resolveObject) {
            s32 value{};
            do {
                if (resolveObject->gone == 0 && child_50) {
                    auto* child_3C = child_50->field_3C.get();
                    if (child_3C && child_3C->field_5D == 0 && exe::Party_RelativeTo(child_50->party_54, resolveObject->side) != 0) {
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
    exe::GunBot_IdleRestTimer(self, local.field_0, self->field_64.field_4);
    const s32 value_1AC = self->field_50->field_1AC;
    if ((value_1AC != 8 && !exe::PartySlot_IsAiHeld(value_1AC)) || bitsOf(self->field_64.field_4) == 0u || callVirtual<s32>(self, 17 /* GetFireTargetEntity */) == 0) {
        return;
    }
    auto* child_502 = self->field_50.get();
    if (!child_502 || !callVirtual<bool>(child_502, 23, {5})) child_502 = nullptr;
    const s32 value_4 = bitsOf(self->field_64.field_4);
    GunBot gunBot2{};
    if (pointer<EntityPose>(value_4)->field_3F4->field_95 != 0 && child_502) {
        auto* child_34 = pointer<EntityPose>(value_4)->field_3F8->field_34.get();
        const s32 result = callVirtual<s32>(child_502, 13, {&gunBot2});
        const s32 result2 = callVirtual<s32>(self, 17 /* GetFireTargetEntity */);
        const s32 value_50 = child_34->field_50;
        exe::GunBot_InterceptSolution(exe::EntityPose_GetWorldPositionRefreshed(self->field_64.field_4), result2, value_50, result, &gunBot2.field_C, &local);
    }
    else {
        auto* child_3F8 = pointer<EntityPose>(value_4)->field_3F8.get();
        auto* child_342 = child_3F8->field_34.get();
        if (pointer<EntityPose>(value_4)->worldValid == 0) exe::EntityPose_RefreshWorld(value_4, child_3F8);
        const s32 result3 = callVirtual<s32>(self, 17 /* GetFireTargetEntity */);
        exe::GunBot_InterceptSolution(value_4 + 252, result3, child_342->field_50, game::exe::var::nowhere, &gunBot2.field_C, &local);
    }
    Transform* transform = pointer<Transform>(at<s32>(pointer<u8>(bitsOf(self->field_64.field_4)), 972));
    if (!(transform->flags & 2)) exe::Transform_RefreshWorldMatrix(transform);
    const s32 value_42 = bitsOf(self->field_64.field_4);
    gunBot2.field_0 = transform->field_120;
    gunBot2.field_4 = transform->field_124;
    auto* entityPose_3F0 = pointer<EntityPose>(value_42)->entityPose_3F0.get();
    gunBot2.field_8 = transform->field_128;
    GunBot gunBot{};
    exe::GunBot_WorldDirectionToGunAngles(&gunBot2.field_C, &gunBot2, exe::EntityPose_GetDerivedAffineInverse(entityPose_3F0), &gunBot);
    gunBot.field_0 = self->field_58 + gunBot.field_0;
    gunBot.field_4 = floatOf(self->field_5C) + gunBot.field_4;
    if (0.0f > gunBot.field_4) {
        if (!callVirtual<bool>(callVirtual<Object_19*>(self, 17 /* GetFireTargetEntity */), 23, {15})) {
            if (-0.02f > gunBot.field_4) {
                const float x_4 = gunBot.field_4;
                gunBot.field_4 = x_4 - (0.02f + x_4) * 0.5f;
            }
        }
        else {
            gunBot.field_4 = 0.0f;
        }
    }
    exe::TurningGun_SetTargetAngles(self->field_64.field_4, gunBot.field_0, gunBot.field_4);
    if (at<float>(pointer<u8>(bitsOf(self->field_64.field_4)), 1140) > floatOf(self->field_64.field_0)) {
        exe::AAFlakBot_RollError(self);
    }
    do {
        const s32 value_43 = bitsOf(self->field_64.field_4);
        auto* child_343 = pointer<EntityPose>(value_43)->field_3F8->field_34.get();
        const float x_0 = local.field_0;
        if (x_0 > child_343->field_58 && child_343->field_60 > x_0) {
            local.field_0 = exe::Math_SubtractWrappedAngle(pointer<EntityPose>(value_43)->field_480, gunBot.field_0);
            local.field_0 = floatOf(bitsOf(local.field_0) & 0x7FFFFFFFu);
            if (0.017453292f > local.field_0) {
                local.field_0 = exe::Math_SubtractWrappedAngle(at<s32>(pointer<u8>(bitsOf(self->field_64.field_4)), 1156), gunBot.field_4);
                local.field_0 = floatOf(bitsOf(local.field_0) & 0x7FFFFFFFu);
                if (0.017453292f > local.field_0) {
                    EntityPose* entityPose = pointer<EntityPose>(at<s32>(pointer<u8>(bitsOf(self->field_64.field_4)), 1008));
                    part<u8>(local.field_0, 0) = 1;
                    if (!entityPose || !(::units::stateOf(entityPose).lockedWeapons & 1)) break;
                }
            }
        }
        part<u8>(local.field_0, 0) = 0;
    } while (false);
    auto* result4 = callVirtual<Object_20*>(self, 17 /* GetFireTargetEntity */);
    if (result4) callVirtual(result4, 23, {2});
    callVirtual(pointer<void>(bitsOf(self->field_64.field_4)), 122, {local.field_0});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::GunBot_LeadAimTick), "auto_ai", "GunBot_LeadAimTick", GAME_MEMBER(GunBot_LeadAimTick)},
    {EXE_ROW(fn::ai::GunBot_BallisticAimAndFireTick), "auto_ai", "GunBot_BallisticAimAndFireTick", GAME_MEMBER(GunBot_BallisticAimAndFireTick)},
};
const bool installed = install(rows);
}  // namespace
}
