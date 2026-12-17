// xai9a3c60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9a3c60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9a3c60e {
namespace {
// 9A3C60
void BotStateDepthChargeGoAway_Enter(BotApproachDepthCharge* self) {
    const s32 value = g_F876B0 & 0x80000001u;
    bool yes = value == 0;
    if (value < 0) yes = ((value - 1) | 0xFFFFFFFEu) == 0xFFFFFFFFu;
    const float x = yes ? 1.0f : -1.0f;
    auto* planeClass_0 = as<BotApproachDepthCharge>(self->dropBalance2c.planeClass_0.get());
    self->range48 = x;
    float x_394{};
    if (planeClass_0->field_74 == 0) {
        x_394 = planeClass_0->aimAltSpread34->field_394;
    }
    else {
        x_394 = planeClass_0->runIn60;
    }
    self->flyAbove40.field_0 = x_394;
    planeClass_0->field_76 = 0;
    auto* planeClass_8 = as<Object_10>(self->dropBalance2c.planeClass_0->planeClass_8.get());
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, 2e+02f, 4e+02f);
    self->attackRange44 = uniformFloatRange + planeClass_8->field_268;
}

// 9A3CF0
float BotStateDepthChargeGoAway_Heading(BotStateDepthChargeGoAway* self) {
    auto* child_4 = self->field_4.get();
    auto* entityPose_4 = child_4->entityPose_4.get();
    const s32 value_48 = child_4->field_48;
    const s32 value_1C = self->field_1C;
    Object_12 local{};
    const float flyToPointHeading = exe::Bot_FlyToPointHeading(self, callVirtual<s32>(child_4, 0, {&local}), entityPose_4, value_1C, &self->field_20, value_48, 1.0f);
    auto* child_42 = self->field_4.get();
    local.field_C.x = 6e+01f;
    local.field_C.y = 5e+01f;
    local.field_C.z = 8e+01f;
    local.field_0 = 0.0f;
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    exe::Bot_NearFieldUnitAvoidanceProbe(child_42->bot_C, child_42->entityPose_4, &local.field_C, &local.field_24, &local.field_18, &local, 1);
    const float x = -local.field_24.x * local.field_18.y * local.field_18.z;
    float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(flyToPointHeading, callVirtualFloat(self->field_4->entityPose_4.get(), 20));
    if (-0.43633232f > subtractWrappedAngle) {
        subtractWrappedAngle = -0.43633232f;
    }
    else if (subtractWrappedAngle > 0.43633232f) subtractWrappedAngle = 0.43633232f;
    if ((subtractWrappedAngle > 0.0f && 0.0f > x) || (0.0f > subtractWrappedAngle && x > 0.0f)) {
        subtractWrappedAngle = x * 0.5235988f + subtractWrappedAngle;
    }
    return exe::Math_AddWrappedAngle(callVirtualFloat(self->field_4->entityPose_4.get(), 20), subtractWrappedAngle);
}

// 9A3E70
void BotStateDepthChargeGoAway_Tick(BotApproachDepthCharge* self, u32) {
    const s32 pilotCommand_18 = self->dropBalance2c.planeClass_0->pilotCommand_18.address;
    auto* pilotBot = &self->dropBalance2c;
    pointer<Object_15>(pilotCommand_18)->field_278 = 1.0f;
    pointer<Object_15>(pilotCommand_18)->field_27C = 1;
    pointer<Object_15>(pilotCommand_18)->field_2AC = 1;
    pointer<Object_15>(pilotCommand_18)->field_2A8 = 0.0f;
    pointer<Object_15>(pilotCommand_18)->field_2D8 = 0;
    exe::PilotBot_CommandPitchFromAltitude(pilotBot, self->flyAbove40.field_0, 1.0f);
    auto* pilotCommand_182 = pilotBot->planeClass_0->pilotCommand_18.get();
    pilotCommand_182->field_2C0 = exe::BotStateDepthChargeGoAway_Heading(self);
    pilotCommand_182->field_2CC = 2;
    auto* singleton = exe::GameTuning_GetSingleton(0);
    pilotBot->planeClass_0->bot_1C->field_40 = singleton->field_674;
    auto* planeClass_0 = pilotBot->planeClass_0.get();
    auto* bot_1C = planeClass_0->bot_1C.get();
    const float pitchTargetOrLive = exe::PilotCommand_GetPitchTargetOrLive(planeClass_0->pilotCommand_18);
    exe::Bot_SetDirectionFromHeadingPitch(bot_1C, exe::BotStateDepthChargeGoAway_Heading(self), pitchTargetOrLive);
}

// 9A3FA0
bool BotApproachDepthCharge_InReleaseWindow(BotApproachDepthCharge* self) {
    if (!(self->field_5C + self->field_58 > self->field_60)) return false;
    return true;
}

// 9A3FE0
void BotStateDepthChargeAim_Enter(BotApproachDepthCharge* self) {
    part<u8>(self->flyAbove40.field_0, 0) = 0;
    self->attackRange44 = 0.0f;
    part<u8>(self->flyAbove40.field_0, 1) = 0;
    exe::BotApproachDepthCharge_PickAimOffset(self->dropBalance2c.planeClass_0);
    exe::BotApproachDepthCharge_UpdateStickHalfLength(self->dropBalance2c.planeClass_0);
}

// 9A4010
void BotStateDepthChargeAim_Tick(BotApproachDepthCharge* self, float x1) {
    auto* planeClass_0 = as<BotApproachDepthCharge>(self->dropBalance2c.planeClass_0.get());
    auto* pilotBot = &self->dropBalance2c;
    self->attackRange44 -= x1;
    const float x_60 = planeClass_0->field_60;
    const s32 value_4C = planeClass_0->field_4C;
    const float result = callVirtualFloat(planeClass_0->dropBalance2c.planeClass_0.get(), 20);
    const float interpolateClamped = exe::Math_InterpolateClamped(8e+01f, s32(floatBits(0.8f)), 3e+02f, 2.0f, x_60);
    const float interpolateClamped2 = exe::Math_InterpolateClamped(5e+01f, 0x3eb2b8c3, 3.5e+02f, s32(floatBits(1.308997f)), x_60);
    const float x = interpolateClamped * 1e+02f;
    auto* planeClass_02 = pilotBot->planeClass_0.get();
    Vec3 place{};
    place.x = x;
    place.y = 1.5e+02f;
    Object_12 local{};
    local.field_0 = x * 0.4f;
    place.z = 2.5e+02f;
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    Vec3 place2{};
    Vec3 place3{};
    exe::Bot_NearFieldUnitAvoidanceProbe(planeClass_02->bot_C, planeClass_02->entityPose_4, &place, &place2, &place3, &local, 1);
    float x2{};
    float x3{};
    if (std::fabs(place2.x) > 0.05f) {
        const float y = place3.y;
        const float x4 = -place2.x * y * place3.z;
        x2 = y * -place2.z * place3.x;
        float x5{};
        if (x4 > 0.5f) {
            const float x6 = x4 - 0.5f;
            x5 = x6 + x6;
        }
        else if (-0.5f > x4) {
            const float x7 = x4 + 0.5f;
            x5 = x7 + x7;
        }
        else {
            x5 = 0.0f;
        }
        x3 = exe::Math_InterpolateClamped(1e+02f, 0.25f, 3.5e+02f, 1.0f, x_60) * x5 * 0.2617994f;
    }
    else {
        x3 = 0.0f;
        x2 = 0.0f;
    }
    float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(exe::Math_AddWrappedAngle(value_4C, x3), result);
    const float x8 = -interpolateClamped2;
    if (x8 > subtractWrappedAngle) {
        subtractWrappedAngle = x8;
    }
    else if (subtractWrappedAngle > interpolateClamped2) subtractWrappedAngle = interpolateClamped2;
    const float addWrappedAngle = exe::Math_AddWrappedAngle(result, subtractWrappedAngle);
    auto* pilotCommand_18 = pilotBot->planeClass_0->pilotCommand_18.get();
    pilotCommand_18->field_2C0 = addWrappedAngle;
    pilotCommand_18->field_2CC = 2;
    const float interpolateClamped3 = exe::Math_InterpolateClamped(2.5e+02f, s32(floatBits(0.2f)), 5e+02f, s32(floatBits(1.2f)), x_60);
    pilotBot->planeClass_0->pilotCommand_18->field_2C8 = interpolateClamped3;
    auto* planeClass_03 = pilotBot->planeClass_0.get();
    auto* entityPose_4 = planeClass_03->entityPose_4.get();
    float x9 = x_60 - (planeClass_03->field_5C + planeClass_03->field_58 + 1.5e+02f);
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, planeClass_03);
    auto* planeClass_04 = pilotBot->planeClass_0.get();
    if (1.0f > x9) x9 = 1.0f;
    const float x10 = (entityPose_4->field_100 - (planeClass_04->field_3C + planeClass_04->field_34 - 3e+01f)) / x9;
    const float interpolateClamped4 = exe::Math_InterpolateClamped(s32(floatBits(0.01f)), s32(floatBits(0.8f)), s32(floatBits(0.35f)), s32(floatBits(1.8f)), x10);
    exe::PilotBot_CommandCruiseAltitude(pilotBot, planeClass_04->field_3C + planeClass_04->field_34, planeClass_04->field_40, planeClass_04->field_48, interpolateClamped4);
    auto* planeClass_05 = pilotBot->planeClass_0.get();
    auto* planeClass_8 = planeClass_05->planeClass_8.get();
    const float interpolateClamped5 = exe::Math_InterpolateClamped(1e+02f, planeClass_05->field_30, 4.5e+02f, planeClass_8->travelSpeed, x_60);
    const float interpolateClamped6 = exe::Math_InterpolateClamped(s32(floatBits(0.15f)), 0, s32(floatBits(0.7f)), 2.0f, x10);
    const float interpolateClamped7 = exe::Math_InterpolateClamped(4.5e+02f, s32(floatBits(1.2f)), 1e+03f, 0, x_60);
    auto* entityPose_42 = planeClass_05->entityPose_4.get();
    const float x11 = interpolateClamped7 * interpolateClamped6;
    if (entityPose_42->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_42, planeClass_8);
    auto* planeClass_06 = pilotBot->planeClass_0.get();
    const float x12 = planeClass_06->field_3C + planeClass_06->field_34 + 8e+01f;
    const float interpolateClamped8 = exe::Math_InterpolateClamped(x12, 0, planeClass_06->field_3C + planeClass_06->field_34 + 1.8e+02f, 1.0f, entityPose_42->field_100);
    const float interpolateClamped9 = exe::Math_InterpolateClamped(0, interpolateClamped5, 1.0f, exe::PlaneClass_LevelFlightSpeed(planeClass_06->planeClass_8), interpolateClamped8 * x11);
    auto* pilotCommand_182 = pilotBot->planeClass_0->pilotCommand_18.get();
    pilotCommand_182->field_2B0 = 0;
    pilotCommand_182->field_2D8 = 1;
    pilotCommand_182->field_2B4 = x2 * 15.0f + interpolateClamped9;
    auto* planeClass_07 = pilotBot->planeClass_0.get();
    const bool yes = planeClass_07->field_50 > 1.5f;
    part<u8>(self->flyAbove40.field_0, 0) = yes;
    if (!(2e+02f > x_60 - (planeClass_07->field_5C + planeClass_07->field_58))) {
        planeClass_07->field_76 = 0;
        return;
    }
    planeClass_07->field_76 = 1;
    pilotBot->planeClass_0->field_78 = 3;
    auto* planeClass_08 = pilotBot->planeClass_0.get();
    auto* child_94 = planeClass_08->field_94.get();
    if (child_94 && child_94->field_5D == 0 && planeClass_08->field_74 != 0 && 0.0f > self->attackRange44 && exe::BotApproachDepthCharge_InReleaseWindow(planeClass_08)) {
        const float x13 = planeClass_08->field_3C + planeClass_08->field_34;
        auto* worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(planeClass_08->entityPose_4);
        if (x13 + 1.5e+02f > worldPositionRefreshed->field_4) {
            exe::Unit_RequestOrdnanceRelease(pilotBot->planeClass_0->entityPose_4);
            auto* planeClass_09 = pilotBot->planeClass_0.get();
            --planeClass_09->field_2C;
            self->attackRange44 = exe::Random_UniformFloatRange(1, s32(floatBits(0.9f)), s32(floatBits(1.1f))) * 0.4f;
        }
    }
}

// 9A4680
// to polish: 3 places without a name
void BotTaskDepthCharge_DestructApproachBlock(BotTaskDepthCharge* self, s32 extra) {
    exe::LandSharedState_Destroy(&self->field_38C.field_1C, extra);
    exe::LandSharedState_Destroy(&self->field_38C, extra);
    auto* landSharedState = advance(&self->field_284, 104);
    exe::FollowObserverMember_Destroy(&landSharedState->field_18);
    exe::LandSharedState_Destroy(landSharedState, extra);
    exe::LandSharedState_Destroy(advance(&self->field_284, 72), extra);
    exe::LandSharedState_Destroy(advance(&self->field_284, 36), extra);
    exe::LandSharedState_Destroy(&self->field_284, extra);
    auto* landSharedState2 = as<LandSharedState>(&self->field_14C.field_98);
    exe::FollowObserverMember_Destroy(&landSharedState2->field_18);
    exe::LandSharedState_Destroy(landSharedState2, extra);
    auto* landSharedState3 = &self->field_14C;
    exe::FollowObserverMember_Destroy(&landSharedState3->field_18);
    exe::LandSharedState_Destroy(landSharedState3, extra);
    exe::LandMoveToState_Destroy(&self->field_110);
    auto* botStateRegistry = !self ? nullptr : &self->tt;
    exe::BotStateRegistry_Destroy(botStateRegistry);
    exe::CallbackOwner_Destroy(&self->field_7C);
}

// 9A4890
void BotStateDepthChargeDone_Enter(BotApproachDepthCharge* self) {
    self->field_98 = -1.0f;
    exe::BotStateFollow_Enter_Provisional(self);
    auto* bot_C = as<PlaneSquadron>(self->dropBalance2c.planeClass_0->bot_C.get());
    bot_C->field_3E4 = 4;
    exe::PlaneSquadron_AssignFormationIndices(bot_C);
    self->field_8C = 1.0f;
}

// 9A48D0
s32 BotStateDepthChargeDone_Exit(BotApproachDepthCharge* self) {
    if (self->field_98 >= 0.0f) {
        exe::Unit_RequestOrdnanceRelease(self->dropBalance2c.planeClass_0->entityPose_4);
        auto* planeClass_0 = as<BotApproachDepthCharge>(self->dropBalance2c.planeClass_0.get());
        --planeClass_0->elapsed54;
    }
    return exe::BotStateFollow_Exit(self);
}

// 9A4CE0
BotApproachDepthCharge* function_9A4CE0(BotApproachDepthCharge* self, s32 extra, u32 arg1) {
    exe::FollowObserverMember_Destroy(&self->flyAbove40);
    exe::LandSharedState_Destroy(self, extra);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9A4DC0
BotApproachDepthCharge* BotApproachDepthCharge_ConstructWithStates(BotApproachDepthCharge* self, Object_25* object, s32 arg2) {
    exe::BotApproachDepthCharge_Construct(self, object->field_50, arg2);
    auto* botStateRegistry = &self->field_FC;
    exe::BotStateRegistry_Construct(botStateRegistry);
    const s32 offTrack68 = self->offTrack68;
    const float x = self->fallLead64 + self->releaseBias5c;
    self->table = kTable_BotApproachDepthCharge;
    botStateRegistry->profileWord00 = kTable_BotApproachDepthCharge_;
    exe::BotStateMoveTo_Construct(&self->field_110, self, arg2, x, x, offTrack68);
    exe::BotStateFollow_Construct(&self->field_14C, self, 1e+02f);
    auto* botStateFollow = as<BotStateFollow>(&self->field_14C.field_98);
    exe::BotStateFollow_Construct(botStateFollow, self, 1e+02f);
    botStateFollow->field_0 = kTable_BotApproachDepthCharge__;
    botStateFollow->field_98 = -1.0f;
    botStateFollow->field_9C = 0;
    exe::BotStateDepthChargeAttackRun_Construct(&self->field_284, self);
    self->botApproachDepthCharge_2AC.address = addressOf(self);
    self->field_2B4 = 0;
    self->field_2B8 = 0;
    self->field_2BC = 0;
    self->field_2B0 = 0;
    self->field_2A8 = kTable_BotApproachDepthCharge___;
    self->botApproachDepthCharge_2D0.address = addressOf(self);
    self->field_2D8 = 0;
    self->field_2DC = 0;
    self->field_2E0 = 0;
    self->field_2D4 = 0;
    self->field_2CC = kTable_BotApproachDepthCharge____;
    self->field_2E4 = 0;
    self->field_2E5 = 0;
    self->field_2E8 = 0.0f;
    auto* botStateFollow2 = &self->field_2EC;
    exe::BotStateFollow_Construct(botStateFollow2, self, 1e+02f);
    botStateFollow2->field_0 = kTable_BotApproachDepthCharge__;
    botStateFollow2->field_98 = -1.0f;
    botStateFollow2->field_9C = 0;
    self->botApproachDepthCharge_390.address = addressOf(self);
    self->field_398 = 0;
    self->field_39C = 0;
    self->field_3A0 = 0;
    self->field_394 = 0;
    self->field_38C = kTable_BotApproachDepthCharge_____;
    self->field_3A4 = 5.0f;
    self->botApproachDepthCharge_3AC.address = addressOf(self);
    self->field_3B4 = 0;
    self->field_3B8 = 0;
    self->field_3BC = 0;
    self->field_3B0 = 0;
    self->field_3A8 = kTable_BotApproachDepthCharge______;
    self->field_3C0 = 0.0f;
    exe::BotTaskDepthCharge_RegisterStateNames(self);
    return self;
}

// 9A5000
// to polish: 22 places without a name
BotTaskDepthCharge* BotTaskDepthCharge_ConstructApproachBlockFromStream(BotTaskDepthCharge* self, Object_26* object, ArchiveReaderRef* archiveReaderRef) {
    exe::BotApproachDepthCharge_ConstructFromStream(self, object->field_50, archiveReaderRef);
    auto* botStateRegistry = &self->tt;
    exe::BotStateRegistry_Construct(botStateRegistry);
    self->state = kTable_BotApproachDepthCharge;
    botStateRegistry->profileWord00 = kTable_BotApproachDepthCharge_;
    Object_28 local{};
    exe::ArchiveReaderRef_Open(archiveReaderRef, &local, 0, kText_state_moveTo);
    exe::BotState_ConstructBase(&self->field_110, self, local.field_0, local.field_4, local.field_8);
    local.field_8 = bitsOf(1e+02f);
    exe::BotStateFollow_Construct(&self->field_14C, self, local.field_8);
    local.field_8 = bitsOf(1e+02f);
    auto* landSharedState = as<LandSharedState>(&self->field_14C.field_98);
    exe::BotStateFollow_Construct(landSharedState, self, local.field_8);
    landSharedState->field_0 = kTable_BotApproachDepthCharge__;
    landSharedState->field_98 = -1.0f;
    landSharedState->field_9C = 0;
    exe::BotStateDepthChargeAttackRun_Construct(&self->field_284, self);
    at<s32>(&self->field_284, 40) = addressOf(self);
    at<s32>(&self->field_284, 48) = 0;
    at<s32>(&self->field_284, 52) = 0;
    at<s32>(&self->field_284, 56) = 0;
    at<s32>(&self->field_284, 44) = 0;
    at<s32>(&self->field_284, 36) = kTable_BotApproachDepthCharge___;
    at<s32>(&self->field_284, 76) = addressOf(self);
    at<s32>(&self->field_284, 84) = 0;
    at<s32>(&self->field_284, 88) = 0;
    at<s32>(&self->field_284, 92) = 0;
    at<s32>(&self->field_284, 80) = 0;
    at<s32>(&self->field_284, 72) = kTable_BotApproachDepthCharge____;
    at<u8>(&self->field_284, 96) = 0;
    at<u8>(&self->field_284, 97) = 0;
    at<float>(&self->field_284, 100) = 0.0f;
    local.field_8 = bitsOf(1e+02f);
    auto* landSharedState2 = advance(&self->field_284, 104);
    exe::BotStateFollow_Construct(landSharedState2, self, local.field_8);
    landSharedState2->field_0 = kTable_BotApproachDepthCharge__;
    landSharedState2->field_98 = -1.0f;
    landSharedState2->field_9C = 0;
    self->field_38C.botTaskDepthCharge_4.address = addressOf(self);
    self->field_38C.field_C = 0;
    self->field_38C.field_10 = 0;
    self->field_38C.field_14 = 0;
    self->field_38C.field_8 = 0;
    self->field_38C.field_0 = kTable_BotApproachDepthCharge_____;
    self->field_38C.field_18.field_0 = 5.0f;
    at<s32>(&self->field_38C, 32) = addressOf(self);
    at<s32>(&self->field_38C, 40) = 0;
    at<s32>(&self->field_38C, 44) = 0;
    at<s32>(&self->field_38C, 48) = 0;
    at<s32>(&self->field_38C, 36) = 0;
    self->field_38C.field_1C = 1.9282052e-38f;
    at<float>(&self->field_38C, 52) = 0.0f;
    exe::BotTaskDepthCharge_RegisterStateNames(self);
    return self;
}

// ---- functions whose arguments come in registers
void enter_9A4680(Cpu& c) { enterPrivate(c, 0, [&] { return BotTaskDepthCharge_DestructApproachBlock(incoming<BotTaskDepthCharge*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_9A4CE0(Cpu& c) { enterPrivate(c, 1, [&] { return function_9A4CE0(incoming<BotApproachDepthCharge*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateDepthChargeGoAway_Enter), "auto_ai", "BotStateDepthChargeGoAway_Enter", GAME_MEMBER(BotStateDepthChargeGoAway_Enter)},
    {EXE_ROW(fn::other::BSP_BotStateDepthChargeGoAway_Heading), "auto_ai", "BotStateDepthChargeGoAway_Heading", GAME_MEMBER(BotStateDepthChargeGoAway_Heading)},
    {EXE_ROW(fn::ai::BotStateDepthChargeGoAway_Tick), "auto_ai", "BotStateDepthChargeGoAway_Tick", GAME_MEMBER(BotStateDepthChargeGoAway_Tick)},
    {EXE_ROW(fn::other::BSP_BotApproachDepthCharge_InReleaseWindow), "auto_ai", "BotApproachDepthCharge_InReleaseWindow", GAME_MEMBER(BotApproachDepthCharge_InReleaseWindow)},
    {EXE_ROW(fn::ai::BotStateDepthChargeAim_Enter), "auto_ai", "BotStateDepthChargeAim_Enter", GAME_MEMBER(BotStateDepthChargeAim_Enter)},
    {EXE_ROW(fn::ai::BotStateDepthChargeAim_Tick), "auto_ai", "BotStateDepthChargeAim_Tick", GAME_MEMBER(BotStateDepthChargeAim_Tick)},
    {s32(game::exe::fn::ai::BSP_BotTaskDepthCharge_DestructApproachBlock), "auto_ai", "BotTaskDepthCharge_DestructApproachBlock", enter_9A4680},
    {EXE_ROW(fn::ai::BotStateDepthChargeDone_Enter), "auto_ai", "BotStateDepthChargeDone_Enter", GAME_MEMBER(BotStateDepthChargeDone_Enter)},
    {EXE_ROW(fn::ai::BotStateDepthChargeDone_Exit), "auto_ai", "BotStateDepthChargeDone_Exit", GAME_MEMBER(BotStateDepthChargeDone_Exit)},
    {s32(game::exe::fn::AI::fn_9A4CE0), "auto_ai", "function_9A4CE0", enter_9A4CE0},
    {EXE_ROW(fn::other::BSP_BotApproachDepthCharge_ConstructWithStates), "auto_ai", "BotApproachDepthCharge_ConstructWithStates", GAME_MEMBER(BotApproachDepthCharge_ConstructWithStates)},
    {EXE_ROW(fn::ai::BSP_BotTaskDepthCharge_ConstructApproachBlockFro), "auto_ai", "BotTaskDepthCharge_ConstructApproachBlockFromStream", GAME_MEMBER(BotTaskDepthCharge_ConstructApproachBlockFromStream)},
};
extern "C" const x32::Fn k3a_009A3CF0 = GAME_MEMBER(BotStateDepthChargeGoAway_Heading); extern "C" void k3_009A3CF0(x32::Cpu& c) { k3a_009A3CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A5000 = GAME_MEMBER(BotTaskDepthCharge_ConstructApproachBlockFromStream); extern "C" void k3_009A5000(x32::Cpu& c) { k3a_009A5000(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A4DC0 = GAME_MEMBER(BotApproachDepthCharge_ConstructWithStates); extern "C" void k3_009A4DC0(x32::Cpu& c) { k3a_009A4DC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A3FA0 = GAME_MEMBER(BotApproachDepthCharge_InReleaseWindow); extern "C" void k3_009A3FA0(x32::Cpu& c) { k3a_009A3FA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009A4680 = &::game::xai9a3c60e::enter_9A4680; extern "C" void k3_009A4680(x32::Cpu& c) { k3a_009A4680(c); }   // K3 direct target (batch 6: adapter of this module)
