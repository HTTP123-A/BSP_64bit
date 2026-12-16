// xai9c3f3fe_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9c3f3fe_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai9c3f3fe {
namespace {
// 9C40F0
void BotStateDiveBomb_DestructMembers(BotStateDiveBomb* self, s32 extra) {
    exe::FollowObserverMember_Destroy(&self->field_18);
    exe::LandSharedState_Destroy(self, extra);
}

// 9C4140
BotStateDiveBombAttackRun* BotStateDiveBombAttackRun_Construct(BotStateDiveBombAttackRun* self, Object_5* object) {
    self->field_4.field_0.address = addressOf(object);
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_8 = 0;
    self->field_0 = kTable_BotStateDiveBombAttackRun;
    self->field_18 = 1.0f;
    self->field_1C = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_20 = 0.0f;
    return self;
}

// 9C4220
void BotStateDiveBombAttackRun_Tick(BotStateDiveBombAttackRun* self, float x1) {
    const float x_1C = self->field_1C;
    auto* pilotBot = &self->field_4;
    const s32 value_C0 = self->field_4.field_0->field_C0;
    if (x1 >= x_1C) {
        const float x = self->field_18 - x1;
        Vec3 place2{};
        place2.x = 8e+01f;
        self->field_1C = x_1C + x;
        auto* child_0 = pilotBot->field_0.get();
        place2.y = 6e+01f;
        place2.z = 1.2e+02f;
        Vec3 place{};
        place.x = 0.0f;
        place.y = 0.0f;
        place.z = 0.0f;
        Vec3 place3{};
        float local[3]{};
        exe::Bot_NearFieldUnitAvoidanceProbe(child_0->bot_C, child_0->entityPose_4, &place2, local, &place3, &place, 1);
        self->field_20 = -*local * place3.y * place3.z * 0.5235988f;
    }
    else {
        self->field_1C = x_1C - x1;
    }
    const float addWrappedAngle = exe::Math_AddWrappedAngle(value_C0, self->field_20);
    auto* pilotCommand_18 = pilotBot->field_0->pilotCommand_18.get();
    pilotCommand_18->field_2C0 = addWrappedAngle;
    pilotCommand_18->field_2CC = 2;
    auto* child_02 = pilotBot->field_0.get();
    const float x_BC = child_02->field_BC;
    const float x2 = !(2e+03f > x_BC) ? 2e+03f : x_BC;
    auto* entityPose_4 = child_02->entityPose_4.get();
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, pilotCommand_18);
    float x3 = 1.4e+03f - entityPose_4->field_100;
    if (5e+01f > x3) x3 = 5e+01f;
    auto* child_03 = pilotBot->field_0.get();
    const float interpolateClamped = exe::Math_InterpolateClamped(s32(floatBits(0.1f)), s32(floatBits(0.4f)), s32(floatBits(0.35f)), 1.0f, x3 / x2);
    exe::PilotBot_CommandCruiseAltitude(pilotBot, child_03->field_AC + child_03->field_50, child_03->field_B4, x_BC, interpolateClamped);
    auto* pilotCommand_182 = pilotBot->field_0->pilotCommand_18.get();
    pilotCommand_182->field_278 = 1.0f;
    pilotCommand_182->field_27C = 1;
    pilotCommand_182->field_2A8 = 0.0f;
    pilotCommand_182->field_2AC = 1;
    pilotCommand_182->field_2D8 = 0;
    auto* singleton = exe::GameTuning_GetSingleton(0);
    pilotBot->field_0->bot_1C->field_40 = singleton->field_670;
    auto* child_04 = pilotBot->field_0.get();
    auto* pilotCommand_183 = child_04->pilotCommand_18.get();
    auto* bot_1C = child_04->bot_1C.get();
    const float pitchTargetOrLive = exe::PilotCommand_GetPitchTargetOrLive(pilotCommand_183);
    exe::Bot_SetDirectionFromHeadingPitch(bot_1C, exe::BotTask_CommandedHeading(pilotCommand_183), pitchTargetOrLive);
}

// 9C44C0
bool BotStateDiveBombTurnDown_Enter(BotTaskDiveBomb* self) {
    self->heading1c->closeToCameraDist->field_844 = 0;
    self->field_1C = 0;
    return false;
}

// 9C44F0
// result not known: no caller was found that shows whether it is used. Written as void; the test does not compare it
void BotStateDiveBombTurnDown_Tick(BotTaskDiveBomb* self, u32) {
    self->heading1c->planeCameraFovMaxAccel = 0;
    auto* heading1c = self->heading1c.get();
    auto* deathModeChancesSpinning = heading1c->deathModeChancesSpinning.get();
    deathModeChancesSpinning->field_2B4 = exe::PlaneClass_LevelFlightSpeed(heading1c->moveDetailLodError);
    deathModeChancesSpinning->field_2B0 = 0;
    deathModeChancesSpinning->field_2D8 = 1;
    auto* heading1c2 = self->heading1c.get();
    float x = std::fmod(heading1c2->closeToCameraDist->field_C68, 6.2831855f);
    if (-3.1415927f >= x) {
        x += 6.2831855f;
    }
    else if (x > 3.1415927f) x -= 6.2831855f;
    if (!(x > 0.0f)) x = -0.0f - x;
    if (self->field_1C != 0) {
        auto* deathModeChancesSpinning2 = heading1c2->deathModeChancesSpinning.get();
        deathModeChancesSpinning2->field_2C4 = 3.1415927f;
        deathModeChancesSpinning2->field_2CC = 1;
        auto* deathModeChancesSpinning3 = self->heading1c->deathModeChancesSpinning.get();
        deathModeChancesSpinning3->field_29C = exe::Math_InterpolateClamped(s32(floatBits(0.5235988f)), 0, s32(floatBits(0.05235988f)), 1.0f, 3.1415927f - x);
        deathModeChancesSpinning3->field_2A0 = 1;
        deathModeChancesSpinning3->field_2D0 = 0;
        return;
    }
    if (0.8f > x) {
        float x2 = 3.1415927f - x;
        if (0.0f > x2) x2 = 0.0f;
        auto* deathModeChancesSpinning4 = heading1c2->deathModeChancesSpinning.get();
        const float interpolateClamped = exe::Math_InterpolateClamped(s32(floatBits(0.5235988f)), 1.0f, 0, 0, x2);
        deathModeChancesSpinning4->field_290 = interpolateClamped * self->field_18;
        deathModeChancesSpinning4->field_294 = 1;
        deathModeChancesSpinning4->field_2CC = 0;
    }
    else {
        auto* deathModeChancesSpinning5 = heading1c2->deathModeChancesSpinning.get();
        deathModeChancesSpinning5->field_2C4 = 3.1415927f;
        deathModeChancesSpinning5->field_2CC = 1;
    }
    if (x > 2.617994f) self->field_1C = 1;
    auto* heading1c3 = self->heading1c.get();
    float x_C64 = heading1c3->closeToCameraDist->field_C64;
    if (!(x_C64 > 0.0f)) x_C64 = -0.0f - x_C64;
    if (!(0.34906587f > x_C64)) {
        auto* deathModeChancesSpinning6 = heading1c3->deathModeChancesSpinning.get();
        deathModeChancesSpinning6->field_2BC = 0.0f;
        deathModeChancesSpinning6->field_2D0 = 2;
        return;
    }
    auto* deathModeChancesSpinning7 = heading1c3->deathModeChancesSpinning.get();
    deathModeChancesSpinning7->field_2A0 = 1;
    deathModeChancesSpinning7->field_29C = 0.0f;
    deathModeChancesSpinning7->field_2D0 = 0;
}

// 9C4950
void BotStateDiveBombGoAway_Enter(BotTaskDiveBomb* self) {
    const s32 value = g_F876B0 & 0x80000001u;
    bool yes = value == 0;
    if (value < 0) yes = ((value - 1) | 0xFFFFFFFEu) == 0xFFFFFFFFu;
    const float x = yes ? 1.0f : -1.0f;
    auto* heading1c = self->heading1c.get();
    self->field_18 = x;
    self->field_24 = 15.0f;
    const float planeCameraCockpitGunfireEffectTime = heading1c->planeCameraCockpitGunfireEffectTime;
    self->field_20 = planeCameraCockpitGunfireEffectTime + planeCameraCockpitGunfireEffectTime;
    auto* soundFallPitchMaxSpdRatio = heading1c->soundFallPitchMaxSpdRatio.get();
    if (soundFallPitchMaxSpdRatio && callVirtual<bool>(soundFallPitchMaxSpdRatio, 23, {5})) {
        float largestAaGunRange = exe::Unit_LargestAaGunRange(soundFallPitchMaxSpdRatio);
        const float x_20 = self->field_20;
        if (x_20 > largestAaGunRange) largestAaGunRange = x_20;
        self->field_20 = largestAaGunRange;
    }
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, 1.0f, 1.25f);
    const float x2 = uniformFloatRange * self->field_20;
    self->field_20 = x2;
    if (self->heading1c->moveDetailRadius->field_369 != 0 && g_E17BF2 != 0) self->field_20 = x2 * 1.5f;
}

// 9C4A40
void BotStateDiveBombGoAway_Tick(BotTaskDiveBomb* self, float x1) {
    auto* heading1c = self->heading1c.get();
    auto* closeToCameraDist = heading1c->closeToCameraDist.get();
    const u32 value = -0.08726647f > closeToCameraDist->field_C64 ? 0x1000000u : 0u;
    if (self->field_20 - 1e+02f > heading1c->planeCameraFovMaxSpeed) self->field_24 -= x1;
    const float x = x1 + self->field_28;
    self->field_28 = x;
    if (1.0f > heading1c->planeCameraFovMaxSpdMul && x > self->field_2C + 6.0f) self->field_24 = -1.0f;
    float x_398 = heading1c->moveDetailRadius->field_398;
    const float x2 = heading1c->planeCameraCockpitMaxHeadMoveDist + heading1c->soundFallPitchMax;
    if (x_398 > x2) x_398 = x2;
    auto* closeToCameraDist2 = heading1c->closeToCameraDist.get();
    if (closeToCameraDist2->worldValid == 0) exe::EntityPose_RefreshWorld(closeToCameraDist2, closeToCameraDist);
    auto* heading1c2 = self->heading1c.get();
    auto* moveDetailLodError = heading1c2->moveDetailLodError.get();
    float interpolateClamped = exe::Math_InterpolateClamped(-5e+01f, 0, 3e+02f, moveDetailLodError->field_1EC, x_398 - closeToCameraDist2->field_100);
    auto* closeToCameraDist3 = heading1c2->closeToCameraDist.get();
    if (closeToCameraDist3->worldValid == 0) exe::EntityPose_RefreshWorld(closeToCameraDist3, moveDetailLodError);
    auto* heading1c3 = self->heading1c.get();
    const float interpolateClamped2 = exe::Math_InterpolateClamped(6e+01f, heading1c3->moveDetailLodError->field_1EC, 3e+02f, 0, closeToCameraDist3->field_100);
    if (!(interpolateClamped > interpolateClamped2)) interpolateClamped = interpolateClamped2;
    auto* deathModeChancesSpinning = heading1c3->deathModeChancesSpinning.get();
    deathModeChancesSpinning->field_2BC = interpolateClamped;
    deathModeChancesSpinning->field_2D0 = 1;
    if (value >> 24 != 0u) {
        auto* deathModeChancesSpinning2 = self->heading1c->deathModeChancesSpinning.get();
        deathModeChancesSpinning2->field_2C4 = 0.0f;
        deathModeChancesSpinning2->field_2CC = 1;
        auto* heading1c4 = self->heading1c.get();
        auto* deathModeChancesSpinning3 = heading1c4->deathModeChancesSpinning.get();
        float interpolateClamped3 = exe::Math_InterpolateClamped(-0.5f, -1.0f, 0, 1.0f, heading1c4->closeToCameraDist->field_C64);
        float x3 = -0.0f - interpolateClamped3;
        if (0.0f > x3) {
            x3 = 0.0f;
        }
        else if (x3 > 1.0f) x3 = 1.0f;
        if (0.0f > interpolateClamped3) {
            interpolateClamped3 = 0.0f;
        }
        else if (interpolateClamped3 > 1.0f) interpolateClamped3 = 1.0f;
        deathModeChancesSpinning3->field_27C = 1;
        deathModeChancesSpinning3->field_278 = interpolateClamped3;
        deathModeChancesSpinning3->field_2AC = 1;
        deathModeChancesSpinning3->field_2A8 = x3;
        deathModeChancesSpinning3->field_2D8 = 0;
        return;
    }
    auto* deathModeChancesSpinning4 = self->heading1c->deathModeChancesSpinning.get();
    deathModeChancesSpinning4->field_278 = 1.0f;
    deathModeChancesSpinning4->field_27C = 1;
    deathModeChancesSpinning4->field_2A8 = 0.0f;
    deathModeChancesSpinning4->field_2AC = 1;
    deathModeChancesSpinning4->field_2D8 = 0;
    if (0.0f > self->field_24) {
        self->field_2C = exe::Random_UniformFloatRange(1, 3.0f, 6.0f);
        const float uniformFloatRange = exe::Random_UniformFloatRange(1, 12.0f, 15.0f);
        self->field_24 = uniformFloatRange + self->field_2C;
        auto* closeToCameraDist4 = self->heading1c->closeToCameraDist.get();
        if (closeToCameraDist4->worldValid == 0) exe::EntityPose_RefreshWorld(closeToCameraDist4, 0);
        const float interpolateClamped4 = exe::Math_InterpolateClamped(1e+02f, 1.0f, 4e+02f, 1.5f, closeToCameraDist4->field_100);
        self->field_24 = interpolateClamped4 * self->field_24;
        self->field_28 = -(self->field_2C * 0.5f);
    }
    const float x_28 = self->field_28;
    if (self->field_2C > x_28) {
        const float x4 = x_28 * self->field_18;
        float x5 = x4 + x4;
        if (-1.2f > x5) {
            x5 = -1.2f;
        }
        else if (x5 > 1.2f) x5 = 1.2f;
        auto* deathModeChancesSpinning5 = self->heading1c->deathModeChancesSpinning.get();
        deathModeChancesSpinning5->field_2CC = 1;
        deathModeChancesSpinning5->field_2C4 = x5;
        return;
    }
    exe::BotStateDiveBombGoAway_UpdateTurnHeading(self);
    auto* heading1c5 = self->heading1c.get();
    auto* deathModeChancesSpinning6 = heading1c5->deathModeChancesSpinning.get();
    deathModeChancesSpinning6->field_2C0 = at<float>(self, 28);
    deathModeChancesSpinning6->field_2CC = 2;
    auto* singleton = exe::GameTuning_GetSingleton(heading1c5);
    self->heading1c->deathModeChancesPowerloss->field_40 = singleton->field_674;
    auto* heading1c6 = self->heading1c.get();
    auto* deathModeChancesPowerloss = heading1c6->deathModeChancesPowerloss.get();
    const float pitchTargetOrLive = exe::PilotCommand_GetPitchTargetOrLive(heading1c6->deathModeChancesSpinning);
    exe::Bot_SetDirectionFromHeadingPitch(deathModeChancesPowerloss, at<s32>(self, 28), pitchTargetOrLive);
}

// 9C4F00
s32 BotStateDiveBombAimGlide_Enter(BotTaskDiveBomb* self) {
    auto* heading1c = self->heading1c.get();
    part<u8>(self->field_18, 0) = 0;
    at<float>(self, 28) = 0.0f;
    const float planeCameraCockpitViewVMax = heading1c->planeCameraCockpitViewVMax;
    const s32 value = exe::Unit_CountRemainingOrdnanceRounds(heading1c->closeToCameraDist) - 1;
    const float x = float(value) * 0.07f * planeCameraCockpitViewVMax;
    if (!(5.0f > x)) {
        self->field_20 = x;
        return value;
    }
    self->field_20 = 5.0f;
    return value;
}

// 9C5870
EntityPose* BotStateDiveBombAimDive_Enter(BotTaskDiveBomb* self) {
    auto* heading1c = self->heading1c.get();
    at<float>(self, 28) = 0.0f;
    part<u8>(self->field_18, 0) = heading1c->field_D1 == 0;
    auto* closeToCameraDist = heading1c->closeToCameraDist.get();
    closeToCameraDist->field_844 = 0;
    return closeToCameraDist;
}

// 9C6270
s32 BotStateDiveBombFlyAbove_Enter(BotTaskDiveBomb* self) {
    exe::BotTaskDiveBombApproach_RedrawAimError(self->heading1c);
    self->heading1c->closeToCameraDist->field_844 = 0;
    self->field_20 = 0.0f;
    part<u8>(self->field_18, 3) = 0;
    part<u8>(self->field_18, 1) = 0;
    part<u8>(self->field_18, 0) = 0;
    const s32 value_D1 = self->heading1c->field_D1;
    self->field_1C = 0;
    part<u8>(self->field_18, 2) = value_D1 == 0;
    return 0;
}

// 9C7240
void BotStateDiveBombDonePrepare_Enter(BotTaskDiveBomb* self) {
    self->field_9C = 0;
    self->field_98 = -1.0f;
    exe::BotStateFollow_Enter_Provisional(self);
}

// ---- functions whose arguments come in registers
void enter_9C40F0(Cpu& c) { enterPrivate(c, 0, [&] { return BotStateDiveBomb_DestructMembers(incoming<BotStateDiveBomb*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::weapons::BSP_BotStateDiveBomb_DestructMembers), "auto_ai", "BotStateDiveBomb_DestructMembers", enter_9C40F0},
    {EXE_ROW(fn::weapons::BSP_BotStateDiveBombAttackRun_Construct), "auto_ai", "BotStateDiveBombAttackRun_Construct", GAME_MEMBER(BotStateDiveBombAttackRun_Construct)},
    {EXE_ROW(fn::ai::BotStateDiveBombAttackRun_Tick), "auto_ai", "BotStateDiveBombAttackRun_Tick", GAME_MEMBER(BotStateDiveBombAttackRun_Tick)},
    {EXE_ROW(fn::ai::BotStateDiveBombTurnDown_Enter), "auto_ai", "BotStateDiveBombTurnDown_Enter", GAME_MEMBER(BotStateDiveBombTurnDown_Enter)},
    {EXE_ROW(fn::ai::BotStateDiveBombTurnDown_Tick), "auto_ai", "BotStateDiveBombTurnDown_Tick", GAME_MEMBER(BotStateDiveBombTurnDown_Tick)},
    {EXE_ROW(fn::ai::BotStateDiveBombGoAway_Enter), "auto_ai", "BotStateDiveBombGoAway_Enter", GAME_MEMBER(BotStateDiveBombGoAway_Enter)},
    {EXE_ROW(fn::ai::BotStateDiveBombGoAway_Tick), "auto_ai", "BotStateDiveBombGoAway_Tick", GAME_MEMBER(BotStateDiveBombGoAway_Tick)},
    {EXE_ROW(fn::ai::BotStateDiveBombAimGlide_Enter), "auto_ai", "BotStateDiveBombAimGlide_Enter", GAME_MEMBER(BotStateDiveBombAimGlide_Enter)},
    {EXE_ROW(fn::ai::BotStateDiveBombAimDive_Enter), "auto_ai", "BotStateDiveBombAimDive_Enter", GAME_MEMBER(BotStateDiveBombAimDive_Enter)},
    {EXE_ROW(fn::ai::BotStateDiveBombFlyAbove_Enter), "auto_ai", "BotStateDiveBombFlyAbove_Enter", GAME_MEMBER(BotStateDiveBombFlyAbove_Enter)},
    {EXE_ROW(fn::ai::BotStateDiveBombDonePrepare_Enter), "auto_ai", "BotStateDiveBombDonePrepare_Enter", GAME_MEMBER(BotStateDiveBombDonePrepare_Enter)},
};
extern "C" const x32::Fn k3a_009C4140 = GAME_MEMBER(BotStateDiveBombAttackRun_Construct); extern "C" void k3_009C4140(x32::Cpu& c) { k3a_009C4140(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
