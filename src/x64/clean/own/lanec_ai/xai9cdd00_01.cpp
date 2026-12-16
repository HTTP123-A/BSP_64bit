// xai9cdd00_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9cdd00_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai9cdd00 {
namespace {
// 9CDD00
void function_9CDD00() {

}

// 9CE150
void function_9CE150() {

}

// 9CE290
void BotStateTakeoff_ExitNoOp() {

}

// 9CF9D0
bool BotTaskTakeoff_Slot30() {
    return false;
}

// 9CF9E0
bool function_9CF9E0() {
    return true;
}

// 9CF9F0
s32 BotTaskTakeoff_Slot10() {
    return 1;
}

// 9CFA30
bool BotTaskTakeoff_Slot24() {
    return true;
}

// 9D0030
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_9D0030(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::planes::BSP_BotTaskTakeoff_DestructApproachBlock, game::exe::fn::shared::fn_9D0030 + 0x8);  // BotTaskTakeoff_DestructApproachBlock
    if ((part<u8>(arg1, 0) & 1) == 0) goto at9D0048;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_9D0030 + 0x15);  // _free
at9D0048:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 9D0790
void BotStateTorpedoAttackRun_Enter(BotStateTorpedoAttackRun* self) {
    self->field_20 = 0.0f;
    self->field_18 = 0.4f;
}

// 9D07B0
// to polish: 8 places without a name
void BotStateTorpedoAttackRun_Tick(BotStateTorpedoAttackRun* self, float x1) {
    const s32 value_0 = self->field_4.field_0;
    const float x_1C = self->field_1C;
    auto* pilotBot = &self->field_4;
    const s32 value_94 = bitsOf(pointer<BotApproachTorpedo>(value_0)->field_94);
    float x_90 = pointer<BotApproachTorpedo>(value_0)->field_90;
    if (x1 >= x_1C) {
        const float x = self->field_18 - x1;
        Object_4 local2{};
        local2.field_0 = 8e+01f;
        self->field_1C = x_1C + x;
        const s32 value_02 = pilotBot->field_0;
        local2.field_4 = 6e+01f;
        local2.field_8 = 1.2e+02f;
        Object_3 local{};
        local.field_0 = 0.0f;
        local.field_4 = 0.0f;
        local.field_8 = 0.0f;
        Vec3 place{};
        float local3[3]{};
        exe::Bot_NearFieldUnitAvoidanceProbe(pointer<BotApproachTorpedo>(value_02)->bot_C, pointer<BotApproachTorpedo>(value_02)->entityPose_4, &local2, local3, &place, &local, 0);
        const s32 value_03 = pilotBot->field_0;
        const float x2 = -*local3 * place.y * place.z * 0.5235988f;
        self->field_20 = x2;
        const float interpolateClamped = exe::Math_InterpolateClamped(3.0f, 0, 0.5f, 3.0f, x_90 / pointer<BotApproachTorpedo>(value_03)->field_88);
        float x3 = interpolateClamped * pointer<BotApproachTorpedo>(value_03)->field_5C;
        if (-1.2f > x3) {
            x3 = -1.2f;
        }
        else if (x3 > 1.2f) x3 = 1.2f;
        self->field_20 = exe::Math_AddWrappedAngle(x2, x3);
    }
    else {
        self->field_1C = x_1C - x1;
    }
    const float addWrappedAngle = exe::Math_AddWrappedAngle(value_94, self->field_20);
    PilotCommand* pilotCommand = pointer<PilotCommand>(at<s32>(pointer<u8>(pilotBot->field_0), 24));
    pilotCommand->field_2C0 = addWrappedAngle;
    pilotCommand->field_2CC = 2;
    const s32 value_04 = pilotBot->field_0;
    pointer<BotApproachTorpedo>(value_04)->field_60 = addWrappedAngle;
    EntityPose* entityPose = pointer<EntityPose>(at<s32>(pointer<u8>(pilotBot->field_0), 4));
    if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, value_04);
    float x4 = 1.4e+03f - entityPose->field_100;
    if (5e+01f > x4) {
        x4 = 5e+01f;
    }
    else if (x4 > 4e+02f) x4 = 4e+02f;
    if (!(2e+03f > x_90)) x_90 = 2e+03f;
    const s32 value_05 = pilotBot->field_0;
    const s32 value_90 = bitsOf(pointer<BotApproachTorpedo>(value_05)->field_90);
    const float x5 = !(15.0f > pointer<BotApproachTorpedo>(value_05)->field_134) ? pointer<BotApproachTorpedo>(value_05)->field_7C : pointer<BotApproachTorpedo>(value_05)->field_80;
    const float interpolateClamped2 = exe::Math_InterpolateClamped(s32(floatBits(0.1f)), s32(floatBits(0.35f)), s32(floatBits(0.4f)), s32(floatBits(0.8f)), x4 / x_90);
    exe::PilotBot_CommandCruiseAltitude(pilotBot, pointer<BotApproachTorpedo>(value_05)->field_78 + pointer<BotApproachTorpedo>(value_05)->field_74, x5, value_90, interpolateClamped2);
    PilotCommand* pilotCommand2 = pointer<PilotCommand>(at<s32>(pointer<u8>(pilotBot->field_0), 24));
    pilotCommand2->field_278 = 1.0f;
    pilotCommand2->field_27C = 1;
    pilotCommand2->field_2A8 = 0.0f;
    pilotCommand2->field_2AC = 1;
    pilotCommand2->field_2D8 = 0;
    auto* singleton = exe::GameTuning_GetSingleton(1);
    at<float>(pointer<u8>(at<s32>(pointer<u8>(pilotBot->field_0), 28)), 64) = singleton->field_670;
    const s32 value_06 = pilotBot->field_0;
    auto* pilotCommand_18 = pointer<BotApproachTorpedo>(value_06)->pilotCommand_18.get();
    auto* bot_1C = pointer<BotApproachTorpedo>(value_06)->bot_1C.get();
    const float pitchTargetOrLive = exe::PilotCommand_GetPitchTargetOrLive(pilotCommand_18);
    exe::Bot_SetDirectionFromHeadingPitch(bot_1C, exe::BotTask_CommandedHeading(pilotCommand_18), pitchTargetOrLive);
}

// 9D0C00
void BotStateTorpedoGoAway_OnEnterNoop() {

}

// 9D0F10
// to polish: 16 places without a name
void BotStateTorpedoGoAway_Tick(BotTaskTorpedo* self, float x1) {
    const s32 value_0 = self->field_4.field_0;
    auto* entityPose_4 = pointer<BotApproachTorpedo>(value_0)->entityPose_4.get();
    auto* pilotBot = &self->field_4;
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, value_0);
    const bool yes = entityPose_4->field_100 > self->field_18.field_8;
    exe::BotStateTorpedoGoAway_UpdateGeometry(self);
    const s32 value_02 = pilotBot->field_0;
    if (at<float>(&self->field_18, 12) - 1e+02f > pointer<BotApproachTorpedo>(value_02)->field_90) self->field_18.field_10 -= x1;
    const float x = x1 + self->field_30;
    self->field_30 = x;
    if (1.0f > pointer<BotApproachTorpedo>(value_02)->field_134 && x > self->field_34 + 6.0f) self->field_18.field_10 = -1.0f;
    if (0.0f > self->field_18.field_10 && yes) {
        const float uniformFloatRange = exe::Random_UniformFloatRange(1, 3.0f, 6.0f);
        const s32 value_03 = pilotBot->field_0;
        self->field_34 = uniformFloatRange;
        auto* child_14 = pointer<BotApproachTorpedo>(value_03)->field_14.get();
        const float x_34 = self->field_34;
        self->field_18.field_10 = exe::Random_UniformFloatRange(1, child_14->field_10, child_14->field_14) + x_34;
        self->field_30 = -(x_34 * 0.5f);
    }
    if (!(self->field_34 > self->field_30)) {
        PilotCommand* pilotCommand = pointer<PilotCommand>(at<s32>(pointer<u8>(pilotBot->field_0), 24));
        pilotCommand->field_278 = 1.0f;
        pilotCommand->field_27C = 1;
        pilotCommand->field_2A8 = 0.0f;
        pilotCommand->field_2AC = 1;
        pilotCommand->field_2D8 = 0;
        exe::PilotBot_CommandPitchFromAltitude(pilotBot, self->field_18.field_4, 1.0f);
        if (!yes) {
            PilotCommand* pilotCommand2 = pointer<PilotCommand>(at<s32>(pointer<u8>(pilotBot->field_0), 24));
            pilotCommand2->field_2C4 = 0.0f;
            pilotCommand2->field_2CC = 1;
            return;
        }
        PilotCommand* pilotCommand3 = pointer<PilotCommand>(at<s32>(pointer<u8>(pilotBot->field_0), 24));
        pilotCommand3->field_2C0 = self->field_18.field_0;
        pilotCommand3->field_2CC = 2;
        auto* singleton = exe::GameTuning_GetSingleton(0);
        at<float>(pointer<u8>(at<s32>(pointer<u8>(pilotBot->field_0), 28)), 64) = singleton->field_670;
        const s32 value_04 = pilotBot->field_0;
        auto* bot_1C = pointer<BotApproachTorpedo>(value_04)->bot_1C.get();
        const float pitchTargetOrLive = exe::PilotCommand_GetPitchTargetOrLive(pointer<BotApproachTorpedo>(value_04)->pilotCommand_18);
        exe::Bot_SetDirectionFromHeadingPitch(bot_1C, self->field_18.field_0, pitchTargetOrLive);
        return;
    }
    PilotCommand* pilotCommand4 = pointer<PilotCommand>(at<s32>(pointer<u8>(pilotBot->field_0), 24));
    pilotCommand4->field_278 = 1.0f;
    pilotCommand4->field_27C = 1;
    pilotCommand4->field_2A8 = 0.0f;
    pilotCommand4->field_2AC = 1;
    pilotCommand4->field_2D8 = 0;
    const s32 value_05 = pilotBot->field_0;
    auto* entityPose_42 = pointer<BotApproachTorpedo>(value_05)->entityPose_4.get();
    if (entityPose_42->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_42, value_05);
    if (entityPose_42->field_100 > 2e+01f) {
        exe::PilotBot_CommandPitchFromAltitude(pilotBot, self->field_18.field_4, 1.0f);
        const float x2 = self->field_2C * self->field_30;
        float x3 = x2 + x2;
        if (-1.2f > x3) {
            x3 = -1.2f;
        }
        else if (x3 > 1.2f) x3 = 1.2f;
        const s32 value_06 = pilotBot->field_0;
        auto* pilotCommand_18 = pointer<BotApproachTorpedo>(value_06)->pilotCommand_18.get();
        pilotCommand_18->field_2C4 = x3;
        pilotCommand_18->field_2CC = 1;
    }
    else {
        exe::PilotBot_CommandPitchFromAltitude(pilotBot, 1e+03f, 1.0f);
        PilotCommand* pilotCommand5 = pointer<PilotCommand>(at<s32>(pointer<u8>(pilotBot->field_0), 24));
        pilotCommand5->field_2C0 = self->field_18.field_0;
        pilotCommand5->field_2CC = 2;
    }
    auto* singleton2 = exe::GameTuning_GetSingleton(0);
    at<float>(pointer<u8>(at<s32>(pointer<u8>(pilotBot->field_0), 28)), 64) = singleton2->field_674;
    const s32 value_07 = pilotBot->field_0;
    exe::Bot_SetDirectionFromHeadingPitch(pointer<BotApproachTorpedo>(value_07)->bot_1C, self->field_18.field_0, at<s32>(pointer<u8>(pointer<BotApproachTorpedo>(value_07)->field_8), 492));
}

// 9D15F0
// to polish: 38 places without a name, block left with break, long
void BotStateTorpedoAim_Tick(BotTaskTorpedo* self, s32 arg1) {
    const s32 value_0 = self->field_4.field_0;
    double value_90 = pointer<BotApproachTorpedo>(value_0)->field_90;
    double timeToTarget = exe::BotApproachTorpedo_TimeToTarget(value_0);
    double value_94 = pointer<BotApproachTorpedo>(value_0)->field_94;
    const double value_5C = pointer<BotApproachTorpedo>(value_0)->field_5C;
    double value_4 = pointer<BotApproachTorpedo>(value_0)->field_A9 == 0 ? 5.0 : 30.0;
    const double value_78 = pointer<BotApproachTorpedo>(value_0)->field_78;
    Object_3 local{};
    local.field_8 = float(value_4);
    local.field_4 = float(value_78 + pointer<BotApproachTorpedo>(value_0)->field_74);
    if (local.field_4 > local.field_8) value_4 = local.field_4;
    auto* entityPose_4 = pointer<BotApproachTorpedo>(value_0)->entityPose_4.get();
    local.field_4 = float(value_4);
    const double result = callVirtualFloat(entityPose_4, 20);
    double subtractWrappedAngle = exe::Math_SubtractWrappedAngle(value_94, result);
    const s32 value_02 = self->field_4.field_0;
    auto* entityPose_42 = pointer<BotApproachTorpedo>(value_02)->entityPose_4.get();
    const s32 worldValid = entityPose_42->worldValid;
    local.field_8 = float(0.0);
    if (worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_42, value_02);
    exe::World_GroundHeightAt(g_E188A8->world_19CC, &entityPose_42->field_FC, &local);
    local.field_C = float(local.field_0 + 5.0);
    if (local.field_C > local.field_4) local.field_4 = local.field_C;
    Object_15* object = pointer<Object_15>(at<s32>(pointer<u8>(self->field_4.field_0), 204));
    Object_3 local4{};
    if (object && callVirtual<bool>(object, 23, {6})) {
        local.field_8 = callVirtualFloat(object, 20);
        local4.field_0 = exe::Math_SubtractWrappedAngle(local.field_8, result);
        local.field_8 = floatOf(bitsOf(local4.field_0) & 0x7FFFFFFFu);
    }
    EntityPose* entityPose = pointer<EntityPose>(at<s32>(pointer<u8>(self->field_4.field_0), 4));
    if (callVirtual<bool>(entityPose, 23, {16}) || callVirtual<bool>(entityPose, 23, {22})) {
        value_90 = float(value_90 * 0.8999999761581421);
        timeToTarget = float(0.8999999761581421 * timeToTarget);
    }
    if (value_5C != 0.0) {
        double value = float(exe::Math_InterpolateClamped(s32(floatBits(1.8f)), 3.0f, 5.0f, s32(floatBits(0.8f)), timeToTarget) * value_5C);
        if (-1.2000000476837158 > value) {
            value = -1.2000000476837158;
        }
        else if (value > 1.2000000476837158) value = 1.2000000476837158;
        local4.field_0 = float(exe::Math_InterpolateClamped(s32(floatBits(1.35f)), 0, s32(floatBits(1.6f)), 1.0f, timeToTarget) * value);
        subtractWrappedAngle = exe::Math_AddWrappedAngle(subtractWrappedAngle, local4.field_0);
        if (-1.399999976158142 > subtractWrappedAngle) {
            subtractWrappedAngle = -1.399999976158142;
        }
        else if (subtractWrappedAngle > 1.399999976158142) subtractWrappedAngle = 1.399999976158142;
        value_94 = exe::Math_AddWrappedAngle(result, subtractWrappedAngle);
    }
    const s32 value_03 = self->field_4.field_0;
    const double value_134 = pointer<BotApproachTorpedo>(value_03)->field_134;
    local4.field_0 = float(subtractWrappedAngle);
    s32 value2 = bitsOf(local4.field_0) & 0x7FFFFFFFu;
    const double value3 = !(15.0 > value_134) ? pointer<BotApproachTorpedo>(value_03)->field_7C : pointer<BotApproachTorpedo>(value_03)->field_80;
    local4.field_0 = float(value3);
    const double value4 = !(floatOf(value2) > 1.2000000476837158) ? floatOf(value2) : 1.2000000476837158;
    local.field_C = float(value4);
    struct { Object_13 part; u8 rest[4]; } local3_{};
    Object_13& local3 = local3_.part;
    local3.field_0 = float(std::sin(local.field_C));
    const s32 value_04 = self->field_4.field_0;
    s32 value_8 = pointer<BotApproachTorpedo>(value_04)->field_8;
    local.field_C = pointer<BotApproachTorpedo>(value_8)->field_26C;
    Object_4 local2{};
    local2.field_0 = pointer<BotApproachTorpedo>(value_8)->field_268;
    const double value5 = !(local.field_C > local2.field_0) ? local2.field_0 : local.field_C;
    local2.field_0 = float(value5);
    local4.field_0 = float(double(local2.field_0) * local3.field_0 + local4.field_0 + 200.0);
    float local5[3]{};
    Vec3 place{};
    if (local4.field_0 > value_90) {
        value_8 = exe::BotApproachTorpedo_UpdateRunTime(value_04);
    }
    else {
        const s32 value_AA = pointer<BotApproachTorpedo>(value_04)->field_AA;
        local3.field_0 = float(72.0 * timeToTarget);
        if (value_AA != 0) {
            at<double>(&local4, 0) = floatOf(value2);
            const double interpolateClamped = exe::Math_InterpolateClamped(1.5f, 0x3f5f66f3, 3.0f, 0x3eb2b8c3, timeToTarget);
            if (interpolateClamped > at<double>(&local4, 0)) {
                const double value_05 = local3.field_0;
                local4.field_0 = float(0.699999988079071 * value_05);
                const double value6 = !(local4.field_0 > 150.0) ? local4.field_0 : 150.0;
                local2.field_8 = float(value_05 * 1.5);
                local2.field_4 = float(value6);
                local2.field_0 = local3.field_0;
                local4.field_0 = float(0.0);
                local4.field_4 = float(0.0);
                local4.field_8 = float(0.0);
                exe::Bot_NearFieldUnitAvoidanceProbe(pointer<BotApproachTorpedo>(value_04)->bot_C, pointer<BotApproachTorpedo>(value_04)->entityPose_4, &local2, local5, &place, &local4, 0);
                local3.field_0 = *local5;
                value_8 = bitsOf(local3.field_0) & 0x7FFFFFFFu;
                local3.field_0 = floatOf(value_8);
                local4.field_0 = float(0.0);
                if (local3.field_0 > 0.05000000074505806) {
                    const double value7 = float(-*local5 * place.y * place.z);
                    double value8{};
                    if (value7 > 0.029999999329447746) {
                        value8 = float((value7 - 0.029999999329447746) / 0.9700000286102295);
                    }
                    else {
                        value8 = !(-0.029999999329447746 > value7) ? 0.0 : float((0.029999999329447746 + value7) / 0.9700000286102295);
                    }
                    const double interpolateClamped2 = exe::Math_InterpolateClamped(1.5f, 1.0f, 2.5f, 0.25f, timeToTarget);
                    local4.field_0 = float(value8 * 1.3962634801864624);
                    local4.field_0 = float(interpolateClamped2 * local4.field_0);
                }
                subtractWrappedAngle = exe::Math_SubtractWrappedAngle(exe::Math_AddWrappedAngle(value_94, local4.field_0), result);
                local4.field_0 = float(subtractWrappedAngle);
                value2 = bitsOf(local4.field_0) & 0x7FFFFFFFu;
            }
        }
    }
    const double addWrappedAngle = exe::Math_AddWrappedAngle(result, subtractWrappedAngle);
    const s32 value_06 = self->field_4.field_0;
    auto* entityPose_43 = pointer<BotApproachTorpedo>(value_06)->entityPose_4.get();
    local3.field_0 = exe::Math_InterpolateClamped(-1.0f, s32(floatBits(2.2f)), -0x41B33333, 1.0f, entityPose_43->field_C64);
    const double interpolateClamped3 = exe::Math_InterpolateClamped(1.5f, s32(floatBits(0.1f)), 2.0f, 1.0f, timeToTarget);
    const s32 worldValid2 = entityPose_43->worldValid;
    local4.field_0 = float(at<float>(pointer<u8>(pointer<BotApproachTorpedo>(value_06)->field_8), 604) * 1.2000000476837158);
    local4.field_0 = float(interpolateClamped3 * local4.field_0);
    const double value9 = float(double(local4.field_0) * local3.field_0);
    if (worldValid2 == 0) exe::EntityPose_RefreshWorld(entityPose_43, value_8);
    const s32 value_07 = self->field_4.field_0;
    local4.field_0 = at<float>(pointer<u8>(pointer<BotApproachTorpedo>(value_07)->field_8), 164);
    const s32 value_100 = bitsOf(entityPose_43->field_100);
    const double value_08 = local4.field_0;
    local4.field_0 = float(3.0 * value_08);
    double value10 = float(exe::Math_InterpolateClamped(value_08, s32(floatBits(0.1f)), local4.field_0, s32(floatBits(1.6f)), value_100) * value9);
    if (value10 > 1.2000000476837158) value10 = 1.2000000476837158;
    pointer<BotApproachTorpedo>(value_07)->pilotCommand_18->field_2E8 = float(1.399999976158142);
    PilotCommand* pilotCommand = pointer<PilotCommand>(at<s32>(pointer<u8>(self->field_4.field_0), 24));
    pilotCommand->field_2C0 = float(addWrappedAngle);
    pilotCommand->field_2CC = 2;
    at<float>(pointer<u8>(at<s32>(pointer<u8>(self->field_4.field_0), 24)), 712) = float(value10);
    at<float>(pointer<u8>(self->field_4.field_0), 96) = float(addWrappedAngle);
    const s32 value_09 = self->field_4.field_0;
    auto* entityPose_44 = pointer<BotApproachTorpedo>(value_09)->entityPose_4.get();
    if (entityPose_44->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_44, value_09);
    local4.field_0 = float(double(entityPose_44->field_100) - local.field_4);
    local3.field_0 = float(1.0 - floatOf(value2) * 1.600000023841858);
    const double value11 = !(-0.5 > local4.field_0) ? local4.field_0 : -0.5;
    local4.field_0 = float(value11);
    const double value12 = !(0.10000000149011612 > local3.field_0) ? local3.field_0 : 0.10000000149011612;
    s32 value_010 = self->field_4.field_0;
    auto* entityPose_45 = pointer<BotApproachTorpedo>(value_010)->entityPose_4.get();
    local3.field_0 = float(value12);
    const double value13 = -0.0 - entityPose_45->field_C64;
    local2.field_0 = float(double(local4.field_0) * local3.field_0);
    local3.field_0 = float(value13);
    local4.field_0 = float(3.0);
    if (value13 > 0.0) {
        double value14{};
        if (!callVirtual<bool>(entityPose_45, 23, {16}) && !callVirtual<bool>(entityPose_45, 23, {22})) {
            value14 = 1.5;
        }
        else {
            value14 = 2.5;
        }
        value_010 = self->field_4.field_0;
        const double value15 = double(local3.field_0) / at<float>(pointer<u8>(pointer<BotApproachTorpedo>(value_010)->field_8), 428);
        local4.field_0 = float(value14);
        local4.field_0 = float(value15 * local4.field_0 + 3.0);
    }
    const s32 value_82 = pointer<BotApproachTorpedo>(value_010)->field_8;
    local3.field_0 = float(value_90 - 1200.0);
    local4.field_0 = float(double(pointer<BotApproachTorpedo>(value_82)->field_188) * local4.field_0);
    const double value16 = !(local4.field_0 > local3.field_0) ? local3.field_0 : local4.field_0;
    local4.field_0 = float(value16);
    local4.field_0 = float(-local2.field_0 / local4.field_0);
    const double value_011 = local4.field_0;
    const double value17 = !(-1.3962634801864624 > value_011) ? (!(value_011 > 0.8726646304130554) ? local4.field_0 : 0.8726646304130554) : -1.3962634801864624;
    auto* pilotCommand_18 = pointer<BotApproachTorpedo>(value_010)->pilotCommand_18.get();
    pilotCommand_18->field_2BC = float(value17);
    pilotCommand_18->field_2D0 = 1;
    const s32 value_012 = self->field_4.field_0;
    if (pointer<BotApproachTorpedo>(value_012)->field_132 != 0 && 1.5 > timeToTarget) {
        const double interpolateClamped4 = exe::Math_InterpolateClamped(1.0f, 1.0f, 1.5f, 0, timeToTarget);
        pointer<BotApproachTorpedo>(value_012)->pilotCommand_18->field_264 = float(interpolateClamped4);
    }
    PilotCommand* pilotCommand2 = pointer<PilotCommand>(at<s32>(pointer<u8>(self->field_4.field_0), 24));
    pilotCommand2->field_278 = float(1.0);
    pilotCommand2->field_27C = 1;
    pilotCommand2->field_2A8 = float(0.0);
    pilotCommand2->field_2AC = 1;
    pilotCommand2->field_2D8 = 0;
    const s32 value_013 = self->field_4.field_0;
    const double value18 = !(15.0 > pointer<BotApproachTorpedo>(value_013)->field_134) ? pointer<BotApproachTorpedo>(value_013)->field_7C : pointer<BotApproachTorpedo>(value_013)->field_80;
    local4.field_0 = float(std::cos(local.field_8));
    const s32 value_014 = self->field_4.field_0;
    local3.field_0 = local4.field_0;
    local3.field_0 = floatOf(bitsOf(local3.field_0) & 0x7FFFFFFFu);
    const double value19 = float(exe::Math_InterpolateClamped(0.5f, 1.0f, 1.0f, pointer<BotApproachTorpedo>(value_014)->field_84, local3.field_0) * value18);
    const bool yes = value19 + 200.0 > value_90;
    auto* releaseTimer = &self->field_18;
    pointer<BotApproachTorpedo>(value_014)->field_130 = yes;
    const s32 tick = exe::ReleaseTimer_Tick(releaseTimer, arg1);
    const u32 value20 = (self->field_18.field_C == 0) * 0x1000000;
    u32 value21{};
    if (value19 > value_90 && value_90 + 80.0 > at<float>(pointer<u8>(self->field_4.field_0), 160)) {
        value21 = (value20 & 0xFFFFFF00u) | 1;
    }
    else {
        value21 = value20 & 0xFFFFFF00u;
    }
    EntityPose* entityPose2 = pointer<EntityPose>(at<s32>(pointer<u8>(self->field_4.field_0), 4));
    if (entityPose2->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose2, tick);
    at<double>(&local4, 0) = entityPose2->field_100;
    const double interpolateClamped5 = exe::Math_InterpolateClamped(s32(floatBits(0.4f)), 4e+01f, 1.0f, 25.0f, timeToTarget);
    u32 value22 = (value21 & 0xFFFF00FFu) | 0x100u;
    if (!(interpolateClamped5 > at<double>(&local4, 0))) value22 &= 0xFFFF00FFu;
    const s32 value_015 = self->field_4.field_0;
    auto* entityPose_46 = pointer<BotApproachTorpedo>(value_015)->entityPose_4.get();
    const double value_C68 = entityPose_46->field_C68;
    if (value_C68 > 0.0) {
        local4.field_0 = float(value_C68);
    }
    else {
        local4.field_0 = float(-0.0 - value_C68);
    }
    do {
        if (0.800000011920929 > local4.field_0) {
            local3.field_0 = entityPose_46->field_C64;
            local4.field_0 = float(value_90 * 0.006000000052154064 - 0.800000011920929);
            const double value23 = !(local4.field_0 > -0.10000000149011612) ? local4.field_0 : -0.10000000149011612;
            local4.field_0 = float(value23);
            value22 = (value22 & 0xFF00FFFFu) | 0x10000u;
            if (local3.field_0 > local4.field_0) break;
        }
        value22 &= 0xFF00FFFFu;
    } while (false);
    const double value24 = floatOf(value2);
    double value25{};
    double value26{};
    if (0.800000011920929 > timeToTarget) {
        at<double>(&local4, 0) = value24;
        value25 = exe::Math_InterpolateClamped(s32(floatBits(0.3f)), 8e+01f, s32(floatBits(0.8f)), 5e+01f, timeToTarget) * 3.1415927410125732 / 180.0;
        value26 = at<double>(&local4, 0);
    }
    else {
        at<double>(&local4, 0) = value24;
        value25 = exe::Math_InterpolateClamped(s32(floatBits(0.8f)), 5e+01f, s32(floatBits(1.6f)), 15.0f, timeToTarget) * 3.1415927410125732 / 180.0;
        value26 = at<double>(&local4, 0);
    }
    const bool yes2 = value25 > value26;
    do {
        if (value22 >> 24 != 0u && u8(value22) != 0 && u8(value22 >> 8) != 0 && u8(value22 >> 16) != 0) {
            if (!yes2) break;
            auto* object_14 = g_E188A8.get();
            if (object_14 && object_14->world_19CC) {
                void* worldPositionRefreshed = pointer<void>(exe::EntityPose_GetWorldPositionRefreshed(pointer<BotApproachTorpedo>(value_015)->entityPose_4));
                exe::World_GroundHeightAt(g_E188A8->world_19CC, worldPositionRefreshed, &local4);
                if (1.0 > local4.field_0 && releaseTimer->field_C == 0) {
                    releaseTimer->field_10 = float(0.0);
                    releaseTimer->field_C = 1;
                }
            }
        }
        if (yes2 && 3.0 > timeToTarget) {
            at<float>(pointer<u8>(at<s32>(pointer<u8>(self->field_4.field_0), 28)), 64) = float(0.0);
            if (2.0 > timeToTarget) {
                at<s32>(pointer<u8>(self->field_4.field_0), 164) = 3;
            }
            else {
                at<s32>(pointer<u8>(self->field_4.field_0), 164) = 255;
            }
        }
    } while (false);
    const s32 value_016 = self->field_4.field_0;
    const double value27 = !(15.0 > pointer<BotApproachTorpedo>(value_016)->field_134) ? pointer<BotApproachTorpedo>(value_016)->field_7C : pointer<BotApproachTorpedo>(value_016)->field_80;
    at<double>(&local2, 0) = local2.field_0;
    local4.field_0 = float(value27);
    at<double>(&local3, 0) = value_90;
    local4.field_0 = float(local4.field_0 * 0.5);
    const double interpolateClamped6 = exe::Math_InterpolateClamped(0, 0, 1.0f, local4.field_0, timeToTarget);
    local4.field_0 = float(at<double>(&local3, 0) - interpolateClamped6);
    if (at<double>(&local2, 0) > local4.field_0 || floatOf(value2) > timeToTarget) part<u8>(self->field_2C, 0) = 1;
}

// 9D2570
s32 BotStateTorpedoDonePrepare_Exit(BotStateTorpedoDone* self) {
    if (self->field_98 >= 0.0f) {
        exe::Unit_RequestOrdnanceRelease(self->field_4->unit_4);
        auto* child_4 = self->field_4.get();
        --child_4->field_2C;
    }
    return exe::BotStateFollow_Exit(self);
}

// 9D3290
s32 BotTaskTorpedo_Slot10() {
    return 5;
}

// 9D32A0
s32 BotTaskTorpedo_GetName() {
    return kText_torpedo;
}

// 9D3E80
// to polish: 3 places without a name
Unit* BotTaskTorpedo_DumpRemainingRounds(BotTaskTorpedo* self) {
    auto* unit_3FC = self->unit_3FC.get();
    if (unit_3FC) {
        unit_3FC = callVirtual<Unit*>(advance(unit_3FC, 1836), 14);
        if (u8(addressOf(unit_3FC)) != 0 && self->field_424 > 0) {
            do {
                unit_3FC = exe::Unit_RequestOrdnanceRelease(self->unit_3FC);
                --self->field_424;
            } while (self->field_424 > 0);
        }
    }
    auto* child_310 = self->field_310.get();
    self->field_424 = 0;
    if (!child_310) return unit_3FC;
    return callVirtual<Unit*>(child_310, 2);
}

// 9D4A30
Object_20* BotTaskTorpedo_TargetRecord(BotTaskTorpedo* self, Object_20* object) {
    u32 local[3]{};
    auto* result = call<Vec3*>(u32(*self->field_3F8.get()), &self->field_3F8, {local});
    object->field_0 = result->x;
    object->field_C = 1;
    object->field_4 = result->y;
    object->field_8 = result->z;
    return object;
}

// 9D56A0
bool validate_NavigatorBot_parameters() {
    return true;
}

// 9D5E00
void function_9D5E00(u32) {

}

// 9D7780
float OrientedRect_DistanceToPoint(OrientedRect* self, Object_22* point) {
    const float x_0 = point->field_0;
    const float x_4 = point->field_4;
    const float x = -self->field_38;
    const float x2 = x_4 - self->field_24;
    const float x3 = x_0 - self->field_20;
    float x4 = self->field_28 * x3 + self->field_2C * x2;
    if (x > x4) {
        x4 = x;
    }
    else {
        const float x_38 = self->field_38;
        if (x4 > x_38) x4 = x_38;
    }
    const float x5 = -self->field_3C;
    float x6 = x3 * self->field_30 + x2 * self->field_34;
    if (x5 > x6) {
        x6 = x5;
    }
    else {
        const float x_3C = self->field_3C;
        if (x6 > x_3C) x6 = x_3C;
    }
    const float x7 = self->field_24 + x4 * self->field_2C + x6 * self->field_34 - x_4;
    const float x8 = self->field_20 + self->field_28 * x4 + self->field_30 * x6 - x_0;
    const float x9 = x7 * x7 + x8 * x8;
    if (!(x9 > 1e-10)) return 0.0f;
    return std::sqrt(x9);
}

// 9DAA60
void ShipAiState_DebugDrawNoOp(u32, u32) {

}

// 9DAA70
bool function_9DAA70() {
    return false;
}

// 9DAA80
bool function_9DAA80() {
    return false;
}

// 9DAA90
float function_9DAA90() {
    return 5.0f;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::function_9CDD00), "lanec_ai", "function_9CDD00", GAME_STDCALL(function_9CDD00)},
    {EXE_ROW(fn::ai::function_9CE150), "lanec_ai", "function_9CE150", GAME_STDCALL(function_9CE150)},
    {EXE_ROW(fn::ai::BotStateTakeoff_ExitNoOp), "lanec_ai", "BotStateTakeoff_ExitNoOp", GAME_STDCALL(BotStateTakeoff_ExitNoOp)},
    {EXE_ROW(fn::ai::BotTaskTakeoff_Slot30), "lanec_ai", "BotTaskTakeoff_Slot30", GAME_STDCALL(BotTaskTakeoff_Slot30)},
    {EXE_ROW(fn::ai::function_9CF9E0), "lanec_ai", "function_9CF9E0", GAME_STDCALL(function_9CF9E0)},
    {EXE_ROW(fn::ai::BotTaskTakeoff_Slot10), "lanec_ai", "BotTaskTakeoff_Slot10", GAME_STDCALL(BotTaskTakeoff_Slot10)},
    {EXE_ROW(fn::ai::BotTaskTakeoff_Slot24), "lanec_ai", "BotTaskTakeoff_Slot24", GAME_STDCALL(BotTaskTakeoff_Slot24)},
    {s32(game::exe::fn::shared::fn_9D0030), "lanec_ai", "sub_9D0030", enter_9D0030},
    {EXE_ROW(fn::ai::BotStateTorpedoAttackRun_Enter), "lanec_ai", "BotStateTorpedoAttackRun_Enter", GAME_MEMBER(BotStateTorpedoAttackRun_Enter)},
    {EXE_ROW(fn::ai::BotStateTorpedoAttackRun_Tick), "lanec_ai", "BotStateTorpedoAttackRun_Tick", GAME_MEMBER(BotStateTorpedoAttackRun_Tick)},
    {EXE_ROW(fn::ai::BotStateTorpedoGoAway_OnEnterNoop), "lanec_ai", "BotStateTorpedoGoAway_OnEnterNoop", GAME_STDCALL(BotStateTorpedoGoAway_OnEnterNoop)},
    {EXE_ROW(fn::ai::BotStateTorpedoGoAway_Tick), "lanec_ai", "BotStateTorpedoGoAway_Tick", GAME_MEMBER(BotStateTorpedoGoAway_Tick)},
    {EXE_ROW(fn::ai::BotStateTorpedoAim_Tick), "lanec_ai", "BotStateTorpedoAim_Tick", GAME_MEMBER(BotStateTorpedoAim_Tick)},
    {EXE_ROW(fn::ai::BotStateTorpedoDonePrepare_Exit), "lanec_ai", "BotStateTorpedoDonePrepare_Exit", GAME_MEMBER(BotStateTorpedoDonePrepare_Exit)},
    {EXE_ROW(fn::ai::BotTaskTorpedo_Slot10), "lanec_ai", "BotTaskTorpedo_Slot10", GAME_STDCALL(BotTaskTorpedo_Slot10)},
    {EXE_ROW(fn::ai::BotTaskTorpedo_GetName), "lanec_ai", "BotTaskTorpedo_GetName", GAME_STDCALL(BotTaskTorpedo_GetName)},
    {EXE_ROW(fn::ai::BotTaskTorpedo_DumpRemainingRounds), "lanec_ai", "BotTaskTorpedo_DumpRemainingRounds", GAME_MEMBER(BotTaskTorpedo_DumpRemainingRounds)},
    {EXE_ROW(fn::ai::BotTaskTorpedo_TargetRecord), "lanec_ai", "BotTaskTorpedo_TargetRecord", GAME_MEMBER(BotTaskTorpedo_TargetRecord)},
    {EXE_ROW(fn::ai::validate_NavigatorBot_parameters), "lanec_ai", "validate_NavigatorBot_parameters", GAME_STDCALL(validate_NavigatorBot_parameters)},
    {EXE_ROW(fn::ships::fn_9D5E00), "lanec_ai", "function_9D5E00", GAME_STDCALL(function_9D5E00)},
    {EXE_ROW(fn::ai::OrientedRect_DistanceToPoint), "lanec_ai", "OrientedRect_DistanceToPoint", GAME_MEMBER(OrientedRect_DistanceToPoint)},
    {EXE_ROW(fn::ai::ShipAiState_DebugDrawNoOp), "lanec_ai", "ShipAiState_DebugDrawNoOp", GAME_STDCALL(ShipAiState_DebugDrawNoOp)},
    {EXE_ROW(fn::ai::function_9DAA70), "lanec_ai", "function_9DAA70", GAME_STDCALL(function_9DAA70)},
    {EXE_ROW(fn::ai::function_9DAA80), "lanec_ai", "function_9DAA80", GAME_STDCALL(function_9DAA80)},
    {EXE_ROW(fn::ai::function_9DAA90), "lanec_ai", "function_9DAA90", GAME_STDCALL(function_9DAA90)},
};
extern "C" const x32::Fn k3a_009D5E00 = GAME_STDCALL(function_9D5E00); extern "C" void k3_009D5E00(x32::Cpu& c) { k3a_009D5E00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
