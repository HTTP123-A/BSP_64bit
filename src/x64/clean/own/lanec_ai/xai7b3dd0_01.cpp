// xai7b3dd0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai7b3dd0_calls.h"

namespace game::xai7b3dd0 {
namespace {
// 7B3DD0
void EmptyOneArgVirtualStub(u32) {

}

// 7B3DE0
bool BotTaskState_Base_Predicate10True() {
    return true;
}

// 7B3DF0
void BotTaskState_Base_Slot14Noop() {

}

// 7B40C0
s32 BotTask_Base_Slot08Zero() {
    return 0;
}

// 7B40D0
s32 bot_task_zero() {
    return 0;
}

// 7B40F0
bool BotTask_Base_Slot20True() {
    return true;
}

// 7B4100
bool BotTask_Base_Slot28False() {
    return false;
}

// 7B4110
bool bot_task_false(u32) {
    return false;
}

// 7B4120
bool BotTask_Base_Slot44False() {
    return false;
}

// 7B4130
s32 BotTask_Base_Slot48Zero() {
    return 0;
}

// 7B4140
s32 BotTask_Base_StepResultOne() {
    return 1;
}

// 7B4150
s32 BotTask_Base_Slot5CZero() {
    return 0;
}

// 7B4160
void BotTask_Base_Slot64Noop(u32) {

}

// 7B45E0
bool BotTaskState_Base_Predicate18False() {
    return false;
}

// 7B4F60
void BotStateRocketAttackRun_Tick(BotStateRocketAttackRun* self, Object_8* object, float x1) {
    auto* child_0 = self->field_4.field_0.get();
    auto* entityPose_4 = child_0->entityPose_4.get();
    auto* pilotBot = &self->field_4;
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, object);
    float local2[3]{};
    auto* result = callVirtual<Vec3*>(child_0, 0, {local2});
    float x = 1.5707964f - float(std::atan2(double(result->z - entityPose_4->world.field_38), double(result->x - entityPose_4->world.field_30)));
    if (0.0f > x) x += 6.2831855f;
    const float x_1C = self->field_1C;
    if (x1 >= x_1C) {
        const float x2 = self->field_18 - x1;
        Vec3 place{};
        place.x = 1e+02f;
        self->field_1C = x_1C + x2;
        auto* child_02 = pilotBot->field_0.get();
        place.y = 6e+01f;
        place.z = 1.2e+02f;
        Object_3 local{};
        local.field_0 = 0.0f;
        local.field_4 = 0.0f;
        local.field_8 = 0.0f;
        Vec3 place2{};
        exe::Bot_NearFieldUnitAvoidanceProbe(child_02->bot_C, child_02->entityPose_4, &place, local2, &place2, &local, 0);
        self->field_20 = -*local2 * place2.y * place2.z * 0.5235988f;
    }
    else {
        self->field_1C = x_1C - x1;
    }
    const float addWrappedAngle = exe::Math_AddWrappedAngle(x, self->field_20);
    auto* pilotCommand_18 = pilotBot->field_0->pilotCommand_18.get();
    pilotCommand_18->field_2C0 = addWrappedAngle;
    pilotCommand_18->field_2CC = 2;
    const float x_54 = pilotBot->field_0->field_54;
    auto* singleton = exe::GameTuning_GetSingleton(0);
    auto* child_03 = pilotBot->field_0.get();
    auto* entityPose_42 = child_03->entityPose_4.get();
    if (entityPose_42->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_42, singleton);
    float x3 = singleton->field_210 * 0.9f - entityPose_42->world.field_34;
    if (0.0f > x3) {
        x3 = 0.0f;
    }
    else if (x3 > 4e+02f) x3 = 4e+02f;
    auto* singleton2 = exe::GameTuning_GetSingleton(0);
    float x_664 = singleton2->field_664;
    if (x_664 > x_54) x_664 = x_54;
    auto* child_04 = pilotBot->field_0.get();
    const float interpolateClamped = exe::Math_InterpolateClamped(s32(floatBits(0.1f)), s32(floatBits(0.3f)), 0.5f, 1.0f, x3 / x_664);
    exe::PilotBot_CommandCruiseAltitude(pilotBot, child_04->field_40, child_04->field_38, x_54, interpolateClamped);
    auto* pilotCommand_182 = pilotBot->field_0->pilotCommand_18.get();
    pilotCommand_182->field_278 = 0.98f;
    pilotCommand_182->field_27C = 1;
    pilotCommand_182->field_2A8 = 0.0f;
    pilotCommand_182->field_2AC = 1;
    pilotCommand_182->field_2D8 = 0;
    auto* singleton3 = exe::GameTuning_GetSingleton(1);
    pilotBot->field_0->bot_1C->field_40 = singleton3->field_670;
    auto* child_05 = pilotBot->field_0.get();
    auto* pilotCommand_183 = child_05->pilotCommand_18.get();
    auto* bot_1C = child_05->bot_1C.get();
    const float pitchTargetOrLive = exe::PilotCommand_GetPitchTargetOrLive(pilotCommand_183);
    exe::Bot_SetDirectionFromHeadingPitch(bot_1C, exe::BotTask_CommandedHeading(pilotCommand_183), pitchTargetOrLive);
}

// 7B5F10
// to polish: block left with break
void BotStateRocketGoAway_Enter(BotStateRocketGoAway* self) {
    const s32 value = g_F876B0 & 0x80000001u;
    bool yes = value == 0;
    if (value < 0) yes = ((value - 1) | 0xFFFFFFFEu) == 0xFFFFFFFFu;
    const double value2 = yes ? 1.0 : -1.0;
    self->field_48 = float(value2);
    auto* singleton = exe::GameTuning_GetSingleton(self);
    auto* unit_70 = self->field_4->unit_70.get();
    double value_0 = float(singleton->field_664 * 0.800000011920929);
    struct { Object_13 part; u8 rest[4]; } local_{};
    Object_13& local = local_.part;
    if (unit_70 && callVirtual<bool>(unit_70, 23, {5})) {
        local.field_0 = exe::Unit_LargestAaGunRange(unit_70);
        if (!(value_0 > local.field_0)) value_0 = local.field_0;
    }
    self->field_4C = float(exe::Random_UniformFloatRange(1, 1.0f, s32(floatBits(1.1f))) * value_0);
    auto* singleton2 = exe::GameTuning_GetSingleton(0);
    self->field_4->bot_1C->field_40 = singleton2->field_674;
    exe::BotStateRocketGoAway_ReplanBank(self);
    exe::BotStateRocketGoAway_ReplanPitch(self);
    self->field_24 = 0;
    auto* entityPose_4 = self->field_4->entityPose_4.get();
    if (!callVirtual<bool>(entityPose_4, 23, {16}) && !callVirtual<bool>(entityPose_4, 23, {22})) {
        local.field_0 = self->field_4->field_44;
        at<double>(&local, 0) = local.field_0;
        const double uniformFloatRange = exe::Random_UniformFloatRange(1, 1e+01f, 16.0f);
        if (uniformFloatRange > at<double>(&local, 0)) {
            struct { Object_14 part; u8 rest[8]; } local2_{};
            Object_14& local2 = local2_.part;
            s32 flikFlak{};
            do {
                local.field_0 = exe::Random_UniformFloatRange(1, 0, 1.0f);
                auto* child_4 = self->field_4.get();
                const double value_34 = child_4->field_34;
                if (self->field_18 > local.field_0) {
                    auto* entityPose_42 = child_4->entityPose_4.get();
                    if (entityPose_42->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_42, 0);
                    local.field_0 = self->field_4->field_40;
                    const double value_342 = entityPose_42->world.field_34;
                    local.field_0 = float(local.field_0 - 50.0);
                    if (local.field_0 > value_342) {
                        const double value3 = float(exe::Random_UniformFloatRange(1, 0.5f, s32(floatBits(0.7f))) * value_34);
                        const u32 allocate2 = addressOf(allocate(44u));
                        local.field_0 = floatOf(allocate2);
                        s32 construct{};
                        if (allocate2 == 0u) {
                            construct = 0;
                        }
                        else {
                            callVirtual(self->field_4.get(), 0, {&local2.field_C});
                            construct = exe::BotCondition_PointDistance_Construct(allocate2, self->field_4->entityPose_4, &local2.field_C, value3);
                        }
                        flikFlak = exe::BotTask_MakeFlikFlak(self->field_4->botTask_10, construct);
                        break;
                    }
                }
                const double uniformFloatRange2 = exe::Random_UniformFloatRange(1, 0, 1.0f);
                part<u8>(local.field_0, 0) = 1;
                if (!(0.5 > uniformFloatRange2)) part<u8>(local.field_0, 0) = 0;
                auto* allocate3 = as<BotCondition>(allocate(40u));
                if (!allocate3) {
                    allocate3 = nullptr;
                }
                else {
                    callVirtual(self->field_4.get(), 0, {&local2});
                    exe::BotCondition_ConstructBase(allocate3, self->field_4->entityPose_4);
                    const double value_02 = local2.field_0;
                    allocate3->field_0 = kTable_BotCondition;
                    allocate3->field_1C = float(value_02);
                    allocate3->field_20 = local2.field_4;
                    allocate3->field_24 = local2.field_8;
                }
                flikFlak = exe::BotTask_MakeTightTurn(self->field_4->botTask_10, allocate3, local.field_0);
            } while (false);
            if (flikFlak != 0) exe::PilotBot_PrependActiveTask(self->field_4->botTask_10, flikFlak);
        }
    }
}

// 7B6240
void BotStateRocketGoAway_Tick(BotStateRocketGoAway* self, float x1) {
    const float x = self->field_30 - x1;
    self->field_30 = x;
    if (0.0f > x) {
        const float uniformFloatRange = exe::Random_UniformFloatRange(1, self->field_28, self->field_2C);
        self->field_30 = uniformFloatRange + self->field_30;
        exe::BotStateRocketGoAway_ReplanBank(self);
    }
    const float x2 = self->field_3C - x1;
    self->field_3C = x2;
    if (0.0f > x2) {
        const float uniformFloatRange2 = exe::Random_UniformFloatRange(1, self->field_34, self->field_38);
        self->field_3C = uniformFloatRange2 + self->field_3C;
        exe::BotStateRocketGoAway_ReplanPitch(self);
    }
    auto* botTask_18 = self->field_4->botTask_18.get();
    botTask_18->field_2C4 = self->field_1C;
    botTask_18->field_2CC = 1;
    auto* botTask_182 = self->field_4->botTask_18.get();
    botTask_182->field_2BC = self->field_20;
    botTask_182->field_2D0 = 1;
    auto* botTask_183 = self->field_4->botTask_18.get();
    botTask_183->field_278 = 1.0f;
    botTask_183->field_27C = 1;
    botTask_183->field_2A8 = 0.0f;
    botTask_183->field_2AC = 1;
    botTask_183->field_2D8 = 0;
    const float x_44 = self->field_44;
    if (x1 >= x_44) {
        self->field_44 = x_44 + self->field_40 - x1;
        auto* child_4 = self->field_4.get();
        self->field_24 = 0;
        auto* child_C = child_4->field_C.get();
        const s32 global_E17BF2 = g_E17BF2;
        if (child_C->field_369 == 0 || u8(global_E17BF2) == 0 || child_4->field_D4 != 0) {
            float x_34 = child_4->field_34;
            if (child_C->field_369 != 0 && u8(global_E17BF2) != 0) x_34 *= 0.4f;
            const bool yes = child_4->field_54 > x_34;
            self->field_24 = yes;
        }
    }
    else {
        self->field_44 = x_44 - x1;
    }
    auto* entityPose_4 = self->field_4->entityPose_4.get();
    if (!callVirtual<bool>(entityPose_4, 23, {16}) && !callVirtual<bool>(entityPose_4, 23, {22}) && 1.0f > self->field_4->field_44) {
        const float uniformFloatRange3 = exe::Random_UniformFloatRange(1, 0, 1.0f);
        const u32 value_34 = bitsOf(self->field_4->field_34);
        Object_18 local{};
        u32 local2[3]{};
        s32 flikFlak{};
        if (self->field_18 > uniformFloatRange3) {
            const float x3 = exe::Random_UniformFloatRange(1, 0.5f, s32(floatBits(0.7f))) * floatOf(value_34);
            const u32 allocate2 = addressOf(allocate(44u));
            s32 construct{};
            if (allocate2 == 0u) {
                construct = 0;
            }
            else {
                callVirtual(self->field_4.get(), 0, {local2});
                construct = exe::BotCondition_PointDistance_Construct(allocate2, self->field_4->entityPose_4, local2, x3);
            }
            flikFlak = exe::BotTask_MakeFlikFlak(self->field_4->botTask_10, construct);
        }
        else {
            const float uniformFloatRange4 = exe::Random_UniformFloatRange(1, 0, 1.0f);
            u32 value = (value_34 & 0xFFFFFF00u) | 1;
            if (!(0.5f > uniformFloatRange4)) value &= 0xFFFFFF00u;
            auto* allocate3 = as<BotCondition>(allocate(40u));
            BotCondition* construct2{};
            if (!allocate3) {
                construct2 = nullptr;
            }
            else {
                callVirtual(self->field_4.get(), 0, {&local});
                construct2 = exe::BotCondition_PointOffNose_Construct(allocate3, self->field_4->entityPose_4, local.field_0, local.field_4, local.field_8);
            }
            flikFlak = exe::BotTask_MakeTightTurn(self->field_4->botTask_10, construct2, value);
        }
        if (flikFlak != 0) {
            self->field_4->field_44 = 25.0f;
            exe::PilotBot_PrependActiveTask(self->field_4->botTask_10, flikFlak);
        }
    }
    auto* singleton = exe::GameTuning_GetSingleton(0);
    self->field_4->bot_1C->field_40 = singleton->field_674;
    auto* child_42 = self->field_4.get();
    auto* bot_1C = child_42->bot_1C.get();
    const float x_20 = self->field_20;
    exe::Bot_SetDirectionFromHeadingPitch(bot_1C, exe::BotTask_CommandedHeading(child_42->botTask_18), x_20);
}

// 7B6C00
bool BotStateRocketGoTowards_Ready(BotStateRocketGoTowards* self) {
    if (self->field_20 != 0) {
        auto* child_4 = self->field_4.get();
        const float x_188 = child_4->field_8->field_188;
        if (x_188 + x_188 + child_4->field_38 > self->field_18) return true;
    }
    return false;
}

// 7B7290
void BotTaskRocket_DebugDraw(BotTaskRocket* self) {
    exe::function_99B6E0();
    if (self->field_35D == 0) return;
    if (!(g_F87218 & 1)) {
        global<u32>(game::exe::var::data::data_F87218) |= 1;
        g_F87208 = 1.0f;
        g_F8720C = 0.0f;
        g_F87210 = 0.0f;
        g_F87214 = 1.0f;
    }
    if (!(g_F8722C & 1)) {
        global<u32>(game::exe::var::data::data_F8722C) |= 1;
        g_F8721C = 0.0f;
        g_F87220 = 0.0f;
        g_F87224 = 1.0f;
        g_F87228 = 1.0f;
    }
    DebugDraw debugDraw{};
    debugDraw.field_24 = self->field_370;
    debugDraw.field_28 = self->field_374;
    debugDraw.field_2C = self->field_378;
    auto* wireSphereMarker = exe::DebugDraw_WireSphereMarker(&debugDraw.field_24, game::exe::var::data::data_F8721C, 1e+01f, game::exe::var::data::data_F87208, 1);
    auto* entityPose_3FC = self->entityPose_3FC.get();
    const s32 worldValid = entityPose_3FC->worldValid;
    debugDraw.field_18 = self->field_370;
    debugDraw.field_1C = self->field_374;
    debugDraw.field_20 = self->field_378;
    if (worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3FC, wireSphereMarker);
    debugDraw.field_24 = entityPose_3FC->world.field_30 - debugDraw.field_18;
    debugDraw.field_28 = entityPose_3FC->world.field_34 - debugDraw.field_1C;
    debugDraw.field_2C = entityPose_3FC->world.field_38 - debugDraw.field_20;
    const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&debugDraw.field_24);
    auto* entityPose_3FC2 = self->entityPose_3FC.get();
    if (entityPose_3FC2->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3FC2, 0);
    auto* object = &entityPose_3FC2->world;
    auto* entityPose_3FC3 = self->entityPose_3FC.get();
    const float x = entityPose_3FC2->world.field_24 * lengthFloatThreshold;
    const float x2 = object->field_28 * lengthFloatThreshold;
    debugDraw.field_0 = lengthFloatThreshold * object->field_20;
    debugDraw.field_4 = x;
    debugDraw.field_8 = x2;
    if (entityPose_3FC3->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3FC3, object);
    const u32 global_F87204 = g_F87204;
    debugDraw.field_18 = debugDraw.field_0 + entityPose_3FC3->world.field_30;
    debugDraw.field_1C = entityPose_3FC3->world.field_34 + debugDraw.field_4;
    debugDraw.field_20 = entityPose_3FC3->world.field_38 + debugDraw.field_8;
    debugDraw.field_0 = debugDraw.field_18;
    debugDraw.field_4 = debugDraw.field_1C;
    debugDraw.field_8 = debugDraw.field_20;
    if (!(global_F87204 & 1)) {
        const u32 value = global_F87204 | 1;
        g_F87204 = value;
        g_F871F4 = 1.0f;
        g_F871F8 = 1.0f;
        g_F871FC = 1.0f;
        g_F87200 = 1.0f;
        if (!(value & 1)) {
            g_F87204 = value | 1;
            g_F871F4 = 1.0f;
            g_F871F8 = 1.0f;
            g_F871FC = 1.0f;
            g_F87200 = 1.0f;
        }
    }
    auto* wireSphereMarker2 = exe::DebugDraw_WireSphereMarker(&debugDraw, game::exe::var::data::data_F871F4, 1e+01f, game::exe::var::data::data_F871F4, 1);
    auto* entityPose_3FC4 = self->entityPose_3FC.get();
    if (entityPose_3FC4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3FC4, wireSphereMarker2);
    auto* object2 = &entityPose_3FC4->world;
    const float x_9E8 = entityPose_3FC4->field_9E8;
    debugDraw.field_18 = object2->field_10 * x_9E8;
    debugDraw.field_1C = object2->field_14 * x_9E8;
    u32 global_F87240 = g_F87240;
    debugDraw.field_20 = x_9E8 * object2->field_18;
    debugDraw.field_24 = debugDraw.field_18 * lengthFloatThreshold;
    debugDraw.field_28 = debugDraw.field_1C * lengthFloatThreshold;
    debugDraw.field_2C = lengthFloatThreshold * debugDraw.field_20;
    debugDraw.field_18 = debugDraw.field_24 * 0.5f;
    debugDraw.field_1C = debugDraw.field_28 * 0.5f;
    debugDraw.field_20 = 0.5f * debugDraw.field_2C;
    debugDraw.field_24 = debugDraw.field_18 + debugDraw.field_0;
    debugDraw.field_28 = debugDraw.field_1C + debugDraw.field_4;
    debugDraw.field_2C = debugDraw.field_20 + debugDraw.field_8;
    debugDraw.field_C = debugDraw.field_24;
    debugDraw.field_10 = debugDraw.field_28;
    debugDraw.field_14 = debugDraw.field_2C;
    if (!(global_F87240 & 1)) {
        global_F87240 |= 1;
        g_F87230 = 0.0f;
        g_F87240 = global_F87240;
        g_F87234 = 1.0f;
        g_F87238 = 0.5f;
        g_F8723C = 1.0f;
    }
    if (!(global_F87240 & 1)) {
        g_F87240 = global_F87240 | 1;
        g_F87230 = 0.0f;
        g_F87234 = 1.0f;
        g_F87238 = 0.5f;
        g_F8723C = 1.0f;
    }
    const s32 value2 = global<s32>(game::exe::var::data::data_F87230);
    const s32 value3 = global<s32>(game::exe::var::data::data_F87234);
    const s32 value4 = global<s32>(game::exe::var::data::data_F87238);
    const s32 value5 = global<s32>(game::exe::var::data::data_F8723C);
    auto* lineRgbaFloats = exe::DebugDraw_LineRgbaFloats(&debugDraw, &debugDraw.field_C, value2, value3, value4, value5, value2, value3, value4, value5);
    auto* entityPose_3FC5 = self->entityPose_3FC.get();
    if (entityPose_3FC5->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3FC5, lineRgbaFloats);
    auto* object3 = &entityPose_3FC5->world;
    const float x_9E4 = entityPose_3FC5->field_9E4;
    debugDraw.field_24 = object3->field_0 * x_9E4;
    debugDraw.field_28 = object3->field_4 * x_9E4;
    u32 global_F87254 = g_F87254;
    debugDraw.field_2C = x_9E4 * object3->field_8;
    debugDraw.field_18 = debugDraw.field_24 * lengthFloatThreshold;
    debugDraw.field_1C = debugDraw.field_28 * lengthFloatThreshold;
    debugDraw.field_20 = lengthFloatThreshold * debugDraw.field_2C;
    debugDraw.field_24 = debugDraw.field_18 * 0.5f;
    debugDraw.field_28 = debugDraw.field_1C * 0.5f;
    debugDraw.field_2C = 0.5f * debugDraw.field_20;
    debugDraw.field_18 = debugDraw.field_24 + debugDraw.field_0;
    debugDraw.field_1C = debugDraw.field_28 + debugDraw.field_4;
    debugDraw.field_20 = debugDraw.field_2C + debugDraw.field_8;
    debugDraw.field_C = debugDraw.field_18;
    debugDraw.field_10 = debugDraw.field_1C;
    debugDraw.field_14 = debugDraw.field_20;
    if (!(global_F87254 & 1)) {
        g_F87244 = 0.0f;
        global_F87254 |= 1;
        g_F87248 = 0.5f;
        g_F87254 = global_F87254;
        g_F8724C = 1.0f;
        g_F87250 = 1.0f;
    }
    if (!(global_F87254 & 1)) {
        g_F87244 = 0.0f;
        g_F87254 = global_F87254 | 1;
        g_F87248 = 0.5f;
        g_F8724C = 1.0f;
        g_F87250 = 1.0f;
    }
    const s32 value6 = global<s32>(game::exe::var::data::data_F87244);
    const s32 value7 = global<s32>(game::exe::var::data::data_F87248);
    const s32 value8 = global<s32>(game::exe::var::data::data_F8724C);
    const s32 value9 = global<s32>(game::exe::var::data::data_F87250);
    exe::DebugDraw_LineRgbaFloats(&debugDraw, &debugDraw.field_C, value6, value7, value8, value9, value6, value7, value8, value9);
}

// 7B8F10
bool function_7B8F10(u32, u32) {
    return false;
}

// 7B98A0
void FiringGunRegistry_DestructUnwind(FiringGunRegistry* self) {
    g_F87294 = 0;
    self->field_0 = kText_A;
}

// 7BA020
Matrix* Matrix_MultiplyInPlace(Matrix* self, s32 arg1) {
    u32 local[16]{};
    exe::Matrix_Copy4x4X87(self, exe::Matrix_Multiply4x4(self, local, arg1));
    return self;
}

// 7BAAF0
PlaneControlState* PlaneControlState_Copy(PlaneControlState* self, Object_29* object) {
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = object->field_14;
    self->field_18 = object->field_18;
    self->field_1C = object->field_1C;
    self->field_20 = object->field_20;
    self->field_24 = object->field_24;
    self->field_25 = object->field_25;
    self->field_26 = object->field_26;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    self->field_30 = object->field_30;
    self->field_34 = object->field_34;
    self->field_38 = object->field_38;
    return self;
}

// 7BDF50
Matrix* PlaneControlState_InitIdentity(PlaneControlState* self, Matrix* matrix) {
    matrix->row = 1.0f;
    matrix->field_4 = 0.0f;
    matrix->field_8 = 0.0f;
    matrix->w0 = 0.0f;
    matrix->up = 0.0f;
    matrix->field_14 = 1.0f;
    matrix->field_18 = 0.0f;
    matrix->w1 = 0.0f;
    matrix->forward = 0.0f;
    matrix->field_24 = 0.0f;
    matrix->field_28 = 1.0f;
    matrix->w2 = 0.0f;
    matrix->place = 0.0f;
    matrix->field_34 = 0.0f;
    matrix->field_38 = 0.0f;
    matrix->one = 1.0f;
    exe::Matrix_SetRotationFromEuler(matrix, self->field_20, at<s32>(self, 36), self->field_28);
    matrix->place = self->field_2C;
    matrix->field_34 = self->field_30;
    matrix->field_38 = self->field_34;
    return matrix;
}

// ---- functions whose arguments come in registers
void enter_7B4F60(Cpu& c) { enterPrivate(c, 1, [&] { return BotStateRocketAttackRun_Tick(incoming<BotStateRocketAttackRun*>(c.ecx), incoming<Object_8*>(c.eax), incomingArgument<float>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::EmptyOneArgVirtualStub), "lanec_ai", "EmptyOneArgVirtualStub", GAME_STDCALL(EmptyOneArgVirtualStub)},
    {EXE_ROW(fn::ai::BotTaskState_Base_Predicate10True), "lanec_ai", "BotTaskState_Base_Predicate10True", GAME_STDCALL(BotTaskState_Base_Predicate10True)},
    {EXE_ROW(fn::ai::BotTaskState_Base_Slot14Noop), "lanec_ai", "BotTaskState_Base_Slot14Noop", GAME_STDCALL(BotTaskState_Base_Slot14Noop)},
    {EXE_ROW(fn::ai::BotTask_Base_Slot08Zero), "lanec_ai", "BotTask_Base_Slot08Zero", GAME_STDCALL(BotTask_Base_Slot08Zero)},
    {EXE_ROW(fn::ai::bot_task_zero), "lanec_ai", "bot_task_zero", GAME_STDCALL(bot_task_zero)},
    {EXE_ROW(fn::ai::BotTask_Base_Slot20True), "lanec_ai", "BotTask_Base_Slot20True", GAME_STDCALL(BotTask_Base_Slot20True)},
    {EXE_ROW(fn::ai::BotTask_Base_Slot28False), "lanec_ai", "BotTask_Base_Slot28False", GAME_STDCALL(BotTask_Base_Slot28False)},
    {EXE_ROW(fn::ai::bot_task_false), "lanec_ai", "bot_task_false", GAME_STDCALL(bot_task_false)},
    {EXE_ROW(fn::ai::BotTask_Base_Slot44False), "lanec_ai", "BotTask_Base_Slot44False", GAME_STDCALL(BotTask_Base_Slot44False)},
    {EXE_ROW(fn::ai::BotTask_Base_Slot48Zero), "lanec_ai", "BotTask_Base_Slot48Zero", GAME_STDCALL(BotTask_Base_Slot48Zero)},
    {EXE_ROW(fn::ai::BotTask_Base_StepResultOne), "lanec_ai", "BotTask_Base_StepResultOne", GAME_STDCALL(BotTask_Base_StepResultOne)},
    {EXE_ROW(fn::ai::BotTask_Base_Slot5CZero), "lanec_ai", "BotTask_Base_Slot5CZero", GAME_STDCALL(BotTask_Base_Slot5CZero)},
    {EXE_ROW(fn::ai::BotTask_Base_Slot64Noop), "lanec_ai", "BotTask_Base_Slot64Noop", GAME_STDCALL(BotTask_Base_Slot64Noop)},
    {EXE_ROW(fn::ai::BotTaskState_Base_Predicate18False), "lanec_ai", "BotTaskState_Base_Predicate18False", GAME_STDCALL(BotTaskState_Base_Predicate18False)},
    {s32(game::exe::fn::weapons::BSP_BotStateRocketAttackRun_Tick), "lanec_ai", "BotStateRocketAttackRun_Tick", enter_7B4F60},
    {EXE_ROW(fn::ai::BotStateRocketGoAway_Enter), "lanec_ai", "BotStateRocketGoAway_Enter", GAME_MEMBER(BotStateRocketGoAway_Enter)},
    {EXE_ROW(fn::ai::BotStateRocketGoAway_Tick), "lanec_ai", "BotStateRocketGoAway_Tick", GAME_MEMBER(BotStateRocketGoAway_Tick)},
    {EXE_ROW(fn::ai::BotStateRocketGoTowards_Ready), "lanec_ai", "BotStateRocketGoTowards_Ready", GAME_MEMBER(BotStateRocketGoTowards_Ready)},
    {EXE_ROW(fn::ai::BotTaskRocket_DebugDraw), "lanec_ai", "BotTaskRocket_DebugDraw", GAME_MEMBER(BotTaskRocket_DebugDraw)},
    {EXE_ROW(fn::ai::function_7B8F10), "lanec_ai", "function_7B8F10", GAME_STDCALL(function_7B8F10)},
    {EXE_ROW(fn::ai::FiringGunRegistry_DestructUnwind), "lanec_ai", "FiringGunRegistry_DestructUnwind", GAME_MEMBER(FiringGunRegistry_DestructUnwind)},
    {EXE_ROW(fn::ai::Matrix_MultiplyInPlace), "lanec_ai", "Matrix_MultiplyInPlace", GAME_MEMBER(Matrix_MultiplyInPlace)},
    {EXE_ROW(fn::planes::BSP_PlaneControlState_Copy), "lanec_ai", "PlaneControlState_Copy", GAME_MEMBER(PlaneControlState_Copy)},
    {EXE_ROW(fn::planes::BSP_PlaneControlState_InitIdentity), "lanec_ai", "PlaneControlState_InitIdentity", GAME_MEMBER(PlaneControlState_InitIdentity)},
};
const bool installed = install(rows);
}  // namespace
}
