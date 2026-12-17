// xai9a76e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9a76e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9a76e0e {
namespace {
// 9A76E0
void BotStateDogfightAim_Tick_Provisional(BotTaskDogfight* self, float x1) {
    auto* botTaskDogfight_0 = as<EntityPose>(self->field_4.botTaskDogfight_0.get());
    auto* pilotBot = &self->field_4;
    if (botTaskDogfight_0->entityPose_B4) {
        const bool yes = botTaskDogfight_0->field_F4 > 1.0f;
        self->field_25 = yes;
        struct { Vector2f part; u8 rest[8]; } vector2f_{};
        Vector2f& vector2f = vector2f_.part;
        if (yes) {
            botTaskDogfight_0->field_100 &= 0xFBu;
            auto* botTaskDogfight_02 = pilotBot->botTaskDogfight_0.get();
            auto* unit_B4 = botTaskDogfight_02->unit_B4.get();
            auto* result = callVirtual<Vec3*>(botTaskDogfight_02->field_4.botTaskDogfight_0.get(), 13, {&vector2f});
            auto* result2 = callVirtual<Vec3*>(unit_B4, 13, {&vector2f.field_C});
            const float x = result2->y * result->y + result2->x * result->x + result2->z * result->z;
            vector2f.field_0 = x;
            const bool yes2 = 0.0f > vector2f.field_0;
            self->field_25 = yes2;
        }
        if (self->field_25 != 0 && self->field_20 > pilotBot->botTaskDogfight_0->field_D4) self->field_24 = 1;
        auto* botTaskDogfight_03 = pilotBot->botTaskDogfight_0.get();
        const s32 value = pointer<u8>(bitsOf(botTaskDogfight_03->field_1C))[72];
        vector2f.field_0 = 0.0f;
        if (value == 0) {
            if (botTaskDogfight_03->field_14->field_230 > botTaskDogfight_03->field_D4) {
                vector2f.field_0 = botTaskDogfight_03->field_F8;
                vector2f.field_4 = botTaskDogfight_03->field_FC;
                vector2f.field_0 = exe::Math_InterpolateClamped(0.25f, -1.0f, 2.0f, 2.0f, exe::Vector2f_LengthWithCutoff(&vector2f));
            }
        }
        else {
            vector2f.field_0 = -4.0f;
        }
        const float x2 = vector2f.field_0 * x1 + self->field_18;
        self->field_18 = x2;
        if (0.0f > x2) self->field_18 = 0.0f;
        callVirtual(botTaskDogfight_03, 0, {&vector2f});
        exe::PilotBot_CommandHeadingToPoint(pilotBot, &vector2f);
        auto* botTaskDogfight_04 = pilotBot->botTaskDogfight_0.get();
        const s32 value_D8 = botTaskDogfight_04->field_D8;
        callVirtual(botTaskDogfight_04, 0, {&vector2f});
        auto* botTaskDogfight_05 = pilotBot->botTaskDogfight_0.get();
        auto* botTaskDogfight_06 = as<EntityPose>(botTaskDogfight_05->field_4.botTaskDogfight_0.get());
        if (botTaskDogfight_06->worldValid == 0) exe::EntityPose_RefreshWorld(botTaskDogfight_06, botTaskDogfight_05);
        exe::PilotBot_CommandPitchToPoint_Provisional(pilotBot, vector2f.field_4 - floatOf(botTaskDogfight_06->field_100), value_D8);
        s32 value_18{};
        if (self->field_25 == 0) {
            const float result3 = callVirtualFloat(pilotBot->botTaskDogfight_0->unit_B4.get(), 14);
            auto* botTaskDogfight_07 = pilotBot->botTaskDogfight_0.get();
            value_18 = bitsOf(botTaskDogfight_07->field_18);
            const float x3 = botTaskDogfight_07->field_D4 - botTaskDogfight_07->field_14->field_20C;
            pointer<PilotPlan>(value_18)->field_2B0 = 1;
            pointer<PilotPlan>(value_18)->field_2D8 = 1;
            pointer<PilotPlan>(value_18)->field_2B4 = x3 + result3;
        }
        else {
            auto* botTaskDogfight_08 = pilotBot->botTaskDogfight_0.get();
            const s32 value_20 = bitsOf(self->field_20);
            const float interpolateClamped = exe::Math_InterpolateClamped(value_20, s32(floatBits(0.3f)), botTaskDogfight_08->field_14->field_230, 1.0f, botTaskDogfight_08->field_D4);
            value_18 = bitsOf(botTaskDogfight_08->field_18);
            exe::PilotPlan_SetDirectThrottle(value_18, interpolateClamped);
        }
        auto* singleton = exe::GameTuning_GetSingleton(value_18);
        at<float>(pointer<u8>(bitsOf(pilotBot->botTaskDogfight_0->field_1C)), 64) = singleton->field_678;
        pilotBot->botTaskDogfight_0->field_DC = 0.0f;
        pilotBot->botTaskDogfight_0->field_E0 = 1.0f;
        auto* botTaskDogfight_09 = pilotBot->botTaskDogfight_0.get();
        Unit* unit2 = pointer<Unit>(at<s32>(pointer<u8>(bitsOf(botTaskDogfight_09->field_1C)), 116));
        if (unit2 && unit2 != botTaskDogfight_09->unit_B4.get()) {
            const s32 squadron = unit2->squadron;
            if (squadron != 0 && squadron == botTaskDogfight_09->field_CC) exe::BotTaskDogfight_SetTarget(botTaskDogfight_09, unit2);
        }
    }
}

// 9A79F0
void BotStateDogfightAvoid_Enter(BotTaskDogfight* self) {
    self->field_24 = 0;
    auto* child_14 = as<Object_9>(self->field_4.botTaskDogfight_0->field_14.get());
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, 0.75f, 1.5f);
    self->field_18 = uniformFloatRange * child_14->field_214;
    self->field_20 = 0.0f;
    self->field_1C = 0.0f;
}

// 9A7A50
// to polish: block left with break
void BotStateDogfightAvoid_CommonTick(BotTaskDogfight* self, BotTaskDogfight* botTaskDogfight, s32 arg1) {
    float local2{};
    local2 = floatOf(arg1);
    Math math{};
    Object_11 local{};
    Vector3f vector3f{};
    do {
        local2 = float(double(self->field_18) - local2);
        const double local22 = local2;
        self->field_18 = float(local22);
        if (local22 > 0.0) {
            auto* botTaskDogfight_0 = as<EntityPose>(self->field_4.botTaskDogfight_0.get());
            double value_F0 = botTaskDogfight_0->field_F0;
            double value_EC = botTaskDogfight_0->field_EC;
            vector3f.field_8 = botTaskDogfight_0->field_F4;
            if (!(value_F0 > 0.0)) value_F0 = -0.0 - value_F0;
            math.field_0 = float(value_F0);
            if (!(value_EC > 0.0)) value_EC = -0.0 - value_EC;
            local2 = float(value_EC);
            if (local2 > math.field_0) {
                local2 = float(value_EC);
            }
            else {
                local2 = float(value_F0);
            }
            vector3f.field_8 = float(double(vector3f.field_8) / local2);
            if (!(0.10000000149011612 > vector3f.field_8)) {
                auto* entityPose_B4 = botTaskDogfight_0->entityPose_B4.get();
                if (!entityPose_B4) break;
                if (entityPose_B4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_B4, botTaskDogfight);
                auto* botTaskDogfight_02 = as<EntityPose>(self->field_4.botTaskDogfight_0.get());
                auto* entityPose_4 = botTaskDogfight_02->entityPose_4.get();
                if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, botTaskDogfight_02);
                local.field_0 = float(double(entityPose_4->field_FC) - entityPose_B4->field_FC);
                local.field_4 = float(floatOf(entityPose_4->field_100) - floatOf(entityPose_B4->field_100));
                local.field_8 = float(double(entityPose_4->field_104) - entityPose_B4->field_104);
                vector3f.field_0 = local.field_0;
                vector3f.field_4 = local.field_4;
                vector3f.field_8 = local.field_8;
                exe::Vector3f_TransformAffinePoint(&vector3f, &local, exe::EntityPose_GetDerivedAffineInverse(entityPose_B4));
                const double value_8 = local.field_8;
                vector3f.field_8 = local.field_8;
                if (value_8 > 0.10000000149011612) {
                    const double value_4 = local.field_4;
                    if (value_4 > 0.0) {
                        local2 = float(value_4);
                    }
                    else {
                        local2 = float(-0.0 - value_4);
                    }
                    const double value_0 = local.field_0;
                    if (value_0 > 0.0) {
                        math.field_0 = float(value_0);
                    }
                    else {
                        math.field_0 = float(-0.0 - value_0);
                    }
                    at<double>(&local, 0) = value_8;
                    const double maxFloatByRef = exe::Math_MaxFloatByRef(&math, &local2);
                    vector3f.field_8 = float(at<double>(&local, 0) / maxFloatByRef);
                }
                if (!(0.10000000149011612 > vector3f.field_8)) break;
            }
            self->field_18 = float(-0.10000000149011612);
        }
    } while (false);
    auto* botTaskDogfight_03 = as<EntityPose>(self->field_4.botTaskDogfight_0.get());
    auto* child_18 = botTaskDogfight_03->field_18.get();
    local2 = exe::Math_InterpolateClamped(-0x4179F56E, 1.0f, -0x40B6F025, -1.0f, botTaskDogfight_03->entityPose_4->field_C64);
    double local23 = local2;
    double value = -0.0 - local23;
    if (0.0 > value) {
        value = 0.0;
    }
    else if (value > 1.0) value = 1.0;
    if (0.0 > local23) {
        local23 = 0.0;
    }
    else if (local23 > 1.0) local23 = 1.0;
    child_18->field_278 = float(local23);
    child_18->field_27C = 1;
    child_18->field_2A8 = float(value);
    child_18->field_2AC = 1;
    child_18->field_2D8 = 0;
    if (self->field_24 == 0) {
        auto* botTaskDogfight_04 = as<EntityPose>(self->field_4.botTaskDogfight_0.get());
        botTaskDogfight_04->field_100 &= 0xFBu;
        auto* botTaskDogfight_05 = as<EntityPose>(self->field_4.botTaskDogfight_0.get());
        if (!botTaskDogfight_05->entityPose_B4) {
            self->field_24 = 1;
        }
        else {
            const bool yes = -5.0 > botTaskDogfight_05->field_F4;
            self->field_24 = yes;
        }
        if (self->field_24 == 0) {
            self->field_4.botTaskDogfight_0->field_DC = float(0.0);
            self->field_4.botTaskDogfight_0->field_E0 = float(1.0);
            auto* botTaskDogfight_06 = as<EntityPose>(self->field_4.botTaskDogfight_0.get());
            botTaskDogfight_06->field_100 &= 0xFBu;
            return;
        }
    }
    self->field_4.botTaskDogfight_0->field_DC = float(1.0);
    self->field_4.botTaskDogfight_0->field_E0 = float(0.5);
    if (self->field_18 > 2.0) self->field_18 = exe::Random_UniformFloatRange(1, 1.0f, 2.0f);
}

// 9A7DE0
void BotStateDogfightAvoidRoll_Enter(BotTaskDogfight* self) {
    self->field_24 = 0;
    auto* child_14 = as<Object_9>(self->field_4.botTaskDogfight_0->field_14.get());
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, 0.75f, 1.5f);
    self->field_18 = uniformFloatRange * child_14->field_214;
    self->field_20 = 0.0f;
    self->field_1C = 0.0f;
    if (!(at<float>(self->field_4.botTaskDogfight_0->field_4.botTaskDogfight_0, 3176) > 0.0f)) {
        self->field_1C = exe::Random_UniformFloatRange(1, -0x40B33333, -1.0f);
        return;
    }
    self->field_1C = exe::Random_UniformFloatRange(1, s32(floatBits(0.8f)), 1.0f);
}

// 9A7F70
float BotStateDogfightAvoidRoll_Weight(BotTaskDogfight* self) {
    auto* botTaskDogfight_0 = as<EntityPose>(self->field_4.botTaskDogfight_0->field_4.botTaskDogfight_0.get());
    const float interpolateClamped = exe::Math_InterpolateClamped(-0x40CD473D, 0, 0x3e32b8c3, 1.0f, botTaskDogfight_0->field_C64);
    return exe::Math_InterpolateClamped(1e+02f, s32(floatBits(0.2f)), 3e+02f, 1.0f, botTaskDogfight_0->field_9B4) * interpolateClamped;
}

// 9A8020
void BotStateDogfightAvoidTurn_Enter(BotTaskDogfight* self) {
    self->field_24 = 0;
    auto* child_14 = as<Object_9>(self->field_4.botTaskDogfight_0->field_14.get());
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, 0.75f, 1.5f);
    self->field_18 = uniformFloatRange * child_14->field_214;
    self->field_20 = 0.0f;
    self->field_1C = 0.0f;
    self->field_20 = exe::Random_UniformFloatRange(1, 0.75f, 1.0f);
    if (!(at<float>(self->field_4.botTaskDogfight_0->field_4.botTaskDogfight_0, 3176) > 0.0f)) {
        self->field_1C = exe::Random_UniformFloatRange(1, -0x40639E55, -0x4020990D);
        return;
    }
    self->field_1C = exe::Random_UniformFloatRange(1, 0x3f9c61ab, 0x3fdf66f3);
}

// 9A83B0
float BotStateDogfightAvoidTurn_Weight(BotTaskDogfight* self) {
    auto* botTaskDogfight_0 = as<EntityPose>(self->field_4.botTaskDogfight_0->field_4.botTaskDogfight_0.get());
    const float interpolateClamped = exe::Math_InterpolateClamped(1e+02f, 0, 3e+02f, 1.0f, botTaskDogfight_0->field_9B4);
    float x_C68 = botTaskDogfight_0->field_C68;
    if (x_C68 > 3.1415927f) {
        x_C68 -= 6.2831855f;
    }
    else if (-3.1415927f > x_C68) x_C68 += 6.2831855f;
    if (!(x_C68 > 0.0f)) x_C68 = -0.0f - x_C68;
    float x = 1.5707964f - x_C68;
    if (!(x > 0.0f)) x = -0.0f - x;
    return exe::Math_InterpolateClamped(0x3f32b8c3, 1.0f, 0x3f9c61ab, s32(floatBits(0.4f)), x) * interpolateClamped;
}

// 9A84E0
BotStateDogfightManeuver* BotStateDogfightManeuver_Construct(BotStateDogfightManeuver* self, BotTaskDogfight* botTaskDogfight) {
    self->botTaskDogfight_4.address = addressOf(botTaskDogfight);
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_8 = 0;
    self->field_0 = kTable_BotStateDogfightManeuver;
    self->field_28 = 1.0f;
    self->field_2C = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_34 = 0.0f;
    return self;
}

// 9A8560
void BotStateDogfightManeuver_ArmFromAim(BotStateDogfightManeuver* self) {
    self->field_18 = 0;
    const float x_230 = self->botTaskDogfight_4->field_14->field_230;
    self->field_34 = exe::Random_UniformFloatRange(1, s32(floatBits(0.3f)), s32(floatBits(1.1f))) * x_230;
}

// 9A85B0
bool BotStateDogfightManeuver_IsThreatened(BotStateDogfightManeuver* self, s32 arg1) {
    auto* botTaskDogfight_4 = self->botTaskDogfight_4.get();
    if (!botTaskDogfight_4->unit_B4 || !exe::Unit_PilotTargetIs(botTaskDogfight_4->unit_B4, botTaskDogfight_4->field_4.botTaskDogfight_0)) {
        return false;
    }
    auto* botTaskDogfight_42 = self->botTaskDogfight_4.get();
    if (at<u8>(botTaskDogfight_42->unit_B4, g_F876B8 * 8 + 2496) != 0 && !exe::Unit_CanDropOrdnance(botTaskDogfight_42->field_4.botTaskDogfight_0, 0)) {
        return false;
    }
    if (u8(arg1) != 0) {
        auto* botTaskDogfight_43 = self->botTaskDogfight_4.get();
        auto* unit_B4 = botTaskDogfight_43->unit_B4.get();
        auto* botTaskDogfight_0 = as<Unit>(botTaskDogfight_43->field_4.botTaskDogfight_0.get());
        if (botTaskDogfight_0->poseIsFresh == 0) exe::EntityPose_RefreshWorld(botTaskDogfight_0, botTaskDogfight_43);
        Object_11 local{};
        exe::Vector3f_TransformAffinePoint(&botTaskDogfight_0->worldPosition, &local, exe::EntityPose_GetDerivedAffineInverse(unit_B4));
        Vector3 vector3{};
        vector3.field_0 = local.field_0;
        vector3.field_4 = local.field_4;
        const float x_8 = local.field_8;
        vector3.field_8 = x_8;
        if (!(x_8 > 1e+01f)) return false;
        const float x_82 = local.field_8;
        if (!(self->botTaskDogfight_4->field_14->field_230 * 1.5f > x_82)) return false;
        vector3.field_8 = 0.0f;
        vector3.field_0 = local.field_0 / x_82;
        vector3.field_4 = local.field_4 / x_82;
        if (!(1.0f > exe::Vector3_LengthFloatThreshold(&vector3))) return false;
    }
    return true;
}

// 9A87F0
void BotStateDogfightManeuver_Enter(BotStateDogfightManeuver* self) {
    auto* botTaskDogfight_4 = self->botTaskDogfight_4.get();
    self->field_3C = 0;
    float result{};
    if (!botTaskDogfight_4->unit_B4) {
        result = callVirtualFloat(botTaskDogfight_4->field_4.botTaskDogfight_0.get(), 20 /* StepResultOne */);
    }
    else {
        const bool isThreatened = exe::BotStateDogfightManeuver_IsThreatened(self, 1);
        if (!isThreatened) {
            auto* unit_B4 = self->botTaskDogfight_4->unit_B4.get();
            if (unit_B4->poseIsFresh == 0) exe::EntityPose_RefreshWorld(unit_B4, isThreatened);
            auto* botTaskDogfight_42 = self->botTaskDogfight_4.get();
            auto* botTaskDogfight_0 = as<EntityPose>(botTaskDogfight_42->field_4.botTaskDogfight_0.get());
            if (botTaskDogfight_0->worldValid == 0) exe::EntityPose_RefreshWorld(botTaskDogfight_0, botTaskDogfight_42);
            result = 1.5707964f - float(std::atan2(double(botTaskDogfight_0->field_104 - unit_B4->worldPosition.field_8), double(botTaskDogfight_0->field_FC - unit_B4->worldPosition.field_0)));
            if (0.0f > result) result += 6.2831855f;
        }
        else {
            auto* botTaskDogfight_43 = self->botTaskDogfight_4.get();
            auto* botTaskDogfight_02 = as<EntityPose>(botTaskDogfight_43->field_4.botTaskDogfight_0.get());
            if (botTaskDogfight_02->worldValid == 0) {
                botTaskDogfight_43 = exe::EntityPose_RefreshWorld(botTaskDogfight_02, botTaskDogfight_43);
            }
            auto* unit_B42 = self->botTaskDogfight_4->unit_B4.get();
            if (unit_B42->poseIsFresh == 0) exe::EntityPose_RefreshWorld(unit_B42, botTaskDogfight_43);
            float x = 1.5707964f - float(std::atan2(double(unit_B42->worldPosition.field_8 - botTaskDogfight_02->field_104), double(unit_B42->worldPosition.field_0 - botTaskDogfight_02->field_FC)));
            if (0.0f > x) x += 6.2831855f;
            result = exe::Math_AddWrappedAngle(x, exe::Random_UniformFloatRange(1, -0.5f, 0.5f));
        }
    }
    float x2 = 1.5707964f - exe::Math_AddWrappedAngle(result, exe::Random_UniformFloatRange(1, -0x40B33333, s32(floatBits(0.8f))));
    if (0.0f > x2) x2 += 6.2831855f;
    self->field_20 = float(std::cos(double(x2)));
    self->field_24 = float(std::sin(double(x2)));
    auto* singleton = exe::GameTuning_GetSingleton(0);
    auto* botTaskDogfight_03 = as<EntityPose>(self->botTaskDogfight_4->field_4.botTaskDogfight_0.get());
    if (botTaskDogfight_03->worldValid == 0) exe::EntityPose_RefreshWorld(botTaskDogfight_03, singleton);
    auto* botTaskDogfight_44 = self->botTaskDogfight_4.get();
    const s32 value_1EC = botTaskDogfight_44->field_8->field_1EC;
    const float interpolateClamped = exe::Math_InterpolateClamped(1e+02f, 0, 5e+02f, value_1EC, singleton->field_210 - floatOf(botTaskDogfight_03->field_100));
    self->field_30 = exe::Random_UniformFloatRange(1, exe::Math_InterpolateClamped(2e+02f, 0, 6e+02f, -0.0f - botTaskDogfight_44->field_8->field_1F0, at<s32>(botTaskDogfight_44->field_4.botTaskDogfight_0, 2484)), interpolateClamped);
    auto* child_14 = self->botTaskDogfight_4->field_14.get();
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, s32(floatBits(0.8f)), s32(floatBits(1.3f)));
    self->field_38 = uniformFloatRange * child_14->field_21C;
}

// 9A93D0
void thunk_BSP_LandMoveToState_Destroy(LandMoveToState* self) {
    exe::LandMoveToState_Destroy(self);
}

// ---- functions whose arguments come in registers
void enter_9A7A50(Cpu& c) { enterPrivate(c, 1, [&] { return BotStateDogfightAvoid_CommonTick(incoming<BotTaskDogfight*>(c.ecx), incoming<BotTaskDogfight*>(c.eax), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateDogfightAim_Tick_Provisional), "auto_ai", "BotStateDogfightAim_Tick_Provisional", GAME_MEMBER(BotStateDogfightAim_Tick_Provisional)},
    {EXE_ROW(fn::ai::BotStateDogfightAvoid_Enter), "auto_ai", "BotStateDogfightAvoid_Enter", GAME_MEMBER(BotStateDogfightAvoid_Enter)},
    {s32(game::exe::fn::ai::BSP_BotStateDogfightAvoid_CommonTick), "auto_ai", "BotStateDogfightAvoid_CommonTick", enter_9A7A50},
    {EXE_ROW(fn::ai::BotStateDogfightAvoidRoll_Enter), "auto_ai", "BotStateDogfightAvoidRoll_Enter", GAME_MEMBER(BotStateDogfightAvoidRoll_Enter)},
    {EXE_ROW(fn::ai::BotStateDogfightAvoidRoll_Weight), "auto_ai", "BotStateDogfightAvoidRoll_Weight", GAME_MEMBER(BotStateDogfightAvoidRoll_Weight)},
    {EXE_ROW(fn::ai::BotStateDogfightAvoidTurn_Enter), "auto_ai", "BotStateDogfightAvoidTurn_Enter", GAME_MEMBER(BotStateDogfightAvoidTurn_Enter)},
    {EXE_ROW(fn::ai::BotStateDogfightAvoidTurn_Weight), "auto_ai", "BotStateDogfightAvoidTurn_Weight", GAME_MEMBER(BotStateDogfightAvoidTurn_Weight)},
    {EXE_ROW(fn::other::BSP_BotStateDogfightManeuver_Construct), "auto_ai", "BotStateDogfightManeuver_Construct", GAME_MEMBER(BotStateDogfightManeuver_Construct)},
    {EXE_ROW(fn::other::BSP_BotStateDogfightManeuver_ArmFromAim), "auto_ai", "BotStateDogfightManeuver_ArmFromAim", GAME_MEMBER(BotStateDogfightManeuver_ArmFromAim)},
    {EXE_ROW(fn::other::BSP_BotStateDogfightManeuver_IsThreatened), "auto_ai", "BotStateDogfightManeuver_IsThreatened", GAME_MEMBER(BotStateDogfightManeuver_IsThreatened)},
    {EXE_ROW(fn::ai::BotStateDogfightManeuver_Enter), "auto_ai", "BotStateDogfightManeuver_Enter", GAME_MEMBER(BotStateDogfightManeuver_Enter)},
    {EXE_ROW(fn::ai::thunk_BSP_LandMoveToState_Destroy), "auto_ai", "thunk_BSP_LandMoveToState_Destroy", GAME_MEMBER(thunk_BSP_LandMoveToState_Destroy)},
};
extern "C" const x32::Fn k3a_009A85B0 = GAME_MEMBER(BotStateDogfightManeuver_IsThreatened); extern "C" void k3_009A85B0(x32::Cpu& c) { k3a_009A85B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A84E0 = GAME_MEMBER(BotStateDogfightManeuver_Construct); extern "C" void k3_009A84E0(x32::Cpu& c) { k3a_009A84E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A8560 = GAME_MEMBER(BotStateDogfightManeuver_ArmFromAim); extern "C" void k3_009A8560(x32::Cpu& c) { k3a_009A8560(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009A7A50 = &::game::xai9a76e0e::enter_9A7A50; extern "C" void k3_009A7A50(x32::Cpu& c) { k3a_009A7A50(c); }   // K3 direct target (batch 6: adapter of this module)
