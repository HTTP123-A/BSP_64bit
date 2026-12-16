// xai9a31a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9a31a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9a31a0e {
namespace {
// 9A31A0
void BotApproachDepthCharge_PickAimOffset(BotApproachDepthCharge* self) {
    auto* aimAltBase3c = self->aimAltBase3c.get();
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, -0.0f - aimAltBase3c->field_C0, aimAltBase3c->field_C0);
    const float uniformFloatRange2 = exe::Random_UniformFloatRange(1, -0.0f - aimAltBase3c->field_C4, aimAltBase3c->field_C4);
    Vec3 place{};
    place.x = uniformFloatRange;
    auto* botApproachTargetRef = &self->field_7C;
    place.z = uniformFloatRange2;
    place.y = 0.0f;
    exe::BotApproachTargetRef_SetAimError(botApproachTargetRef, &place);
    const float x_D0 = self->aimAltBase3c->field_D0;
    botApproachTargetRef->field_50 = x_D0;
    botApproachTargetRef->field_4C = x_D0;
    botApproachTargetRef->field_48 = x_D0;
    botApproachTargetRef->field_41 = 1;
    exe::BotApproachTargetRef_PickBodyFrameAimOffset(botApproachTargetRef);
    auto* aimAltBase3c2 = self->aimAltBase3c.get();
    self->field_6C = exe::Random_UniformFloatRange(1, -0.0f - aimAltBase3c2->field_C8, aimAltBase3c2->field_C8);
}

// 9A3290
void BotApproachDepthCharge_UpdateStickHalfLength(BotApproachDepthCharge* self) {
    const float x = float(exe::Unit_CountRemainingOrdnanceRounds(self->dropBalance2c.unit_0)) * 0.4f;
    if (!(0.5f > x)) {
        self->field_58 = 0.5f * x * self->stickHalf58;
        return;
    }
    self->field_58 = 0.5f * 0.5f * self->stickHalf58;
}

// 9A3390
BotApproachDepthCharge* BotApproachDepthCharge_Construct(BotApproachDepthCharge* self, EntityPose* entityPose, s32 arg2) {
    auto* singleton = exe::GameTuning_GetSingleton(self);
    exe::BotApproach_ConstructSpeedReference(self, entityPose, singleton->field_4B8);
    auto* runSpeed30 = self->runSpeed30.get();
    self->speedRatio24 = kTable_BotApproachDepthCharge;
    self->elapsed54 = 0;
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, s32(floatBits(0.9f)), s32(floatBits(1.1f)));
    self->stickHalf58 = exe::PlaneClass_LevelFlightSpeed(runSpeed30) * uniformFloatRange;
    auto* singleton2 = exe::GameTuning_GetSingleton(0);
    auto* singleton3 = exe::GameTuning_GetSingleton(0);
    self->releaseBias5c = exe::Random_UniformFloatRange(1, 0, singleton2->field_498 - singleton3->field_494);
    auto* singleton4 = exe::GameTuning_GetSingleton(0);
    auto* singleton5 = exe::GameTuning_GetSingleton(0);
    self->runIn60 = exe::Random_UniformFloatRange(1, singleton5->field_49C, singleton4->field_4A0);
    auto* singleton6 = exe::GameTuning_GetSingleton(0);
    self->fallLead64 = singleton6->field_494;
    auto* singleton7 = exe::GameTuning_GetSingleton(0);
    auto* runSpeed302 = self->runSpeed30.get();
    const float uniformFloatRange2 = exe::Random_UniformFloatRange(1, s32(floatBits(1.1f)), s32(floatBits(1.3f)));
    const float x = uniformFloatRange2 * runSpeed302->field_268;
    const float x_4A8 = singleton7->field_4A8;
    self->field_4C = 0.0f;
    const float x2 = x + x_4A8 * self->bearing4c;
    self->offTrack68 = x2;
    const float x3 = x2 * 1.5f;
    self->projError6c = x3;
    self->lostTimer70 = x3;
    self->ref = 3.6e+03f;
    self->weaponSelect78 = 0.0f;
    self->field_58 = 3e+01f;
    self->field_5C = 0.0f;
    self->field_68 = 0.0f;
    self->field_70 = 0.0f;
    self->field_74 = 1;
    self->field_75 = 0;
    self->field_76 = 0;
    self->field_78 = 255;
    const s32 construct = exe::BotApproachTargetRef_Construct(&self->field_7C, arg2);
    if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, construct);
    self->field_F0 = entityPose->field_FC;
    self->field_F4 = entityPose->field_100;
    self->field_F8 = entityPose->field_104;
    exe::BotApproachDepthCharge_PickAimOffset(self);
    exe::BotApproachDepthCharge_UpdateFallLead(self);
    exe::BotApproachDepthCharge_UpdateStickHalfLength(self);
    return self;
}

// 9A35A0
Vec3* BotApproachDepthCharge_GetAimPoint(BotApproachDepthCharge* self, Vec3* to) {
    to->x = self->field_7C.field_1C;
    to->y = self->field_7C.field_20;
    to->z = self->field_7C.field_24;
    return to;
}

// 9A35D0
BotApproachDepthCharge* BotApproachDepthCharge_ConstructFromStream(BotApproachDepthCharge* self, EntityPose* entityPose, ArchiveReaderRef* archiveReaderRef) {
    auto* singleton = exe::GameTuning_GetSingleton(self);
    Object_9 local{};
    local.field_8 = bitsOf(singleton->field_4B8);
    exe::BotApproach_ConstructSpeedReference(self, entityPose, local.field_8);
    self->speedRatio24 = kTable_BotApproachDepthCharge;
    self->elapsed54 = 0;
    exe::ArchiveReaderRef_Open(archiveReaderRef, &local, 0, kText_targetLock);
    exe::BotApproachTargetRef_ConstructFromStream(&self->field_7C, local.field_0, local.field_4, local.field_8);
    exe::BotApproachDepthCharge_PickAimOffset(self);
    return self;
}

// 9A36A0
BotStateDepthChargeAttackRun* BotStateDepthChargeAttackRun_Construct(BotStateDepthChargeAttackRun* self, Unit* unit2) {
    self->field_4.unit_0.address = addressOf(unit2);
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_8 = 0;
    self->field_0 = kTable_BotStateDepthChargeAttackRun;
    self->field_18 = 1.0f;
    self->field_1C = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_20 = 0.0f;
    return self;
}

// 9A3770
void BotStateDepthChargeAttackRun_Tick(BotStateDepthChargeAttackRun* self, float x1) {
    const float x_1C = self->field_1C;
    auto* pilotBot = &self->field_4;
    const s32 value_4C = self->field_4.unit_0->field_4C;
    if (x1 >= x_1C) {
        const float x = self->field_18 - x1;
        Vec3 place2{};
        place2.x = 8e+01f;
        self->field_1C = x_1C + x;
        auto* unit_0 = pilotBot->unit_0.get();
        place2.y = 6e+01f;
        place2.z = 1.2e+02f;
        Vec3 place{};
        place.x = 0.0f;
        place.y = 0.0f;
        place.z = 0.0f;
        Vec3 place3{};
        float local[3]{};
        exe::Bot_NearFieldUnitAvoidanceProbe(unit_0->unit, unit_0->parent, &place2, local, &place3, &place, 1);
        self->field_20 = -*local * place3.y * place3.z * 0.5235988f;
    }
    else {
        self->field_1C = x_1C - x1;
    }
    const float addWrappedAngle = exe::Math_AddWrappedAngle(value_4C, self->field_20);
    auto* paletteRetains = pilotBot->unit_0->paletteRetains.get();
    paletteRetains->field_2C0 = addWrappedAngle;
    paletteRetains->field_2CC = 2;
    auto* unit_02 = pilotBot->unit_0.get();
    exe::PilotBot_CommandCruiseAltitude(pilotBot, unit_02->field_3C + unit_02->field_34, unit_02->field_40, unit_02->firstChild, s32(floatBits(0.9f)));
    auto* paletteRetains2 = pilotBot->unit_0->paletteRetains.get();
    paletteRetains2->field_278 = 0.98f;
    paletteRetains2->field_27C = 1;
    paletteRetains2->field_2A8 = 0.0f;
    paletteRetains2->field_2AC = 1;
    paletteRetains2->field_2D8 = 0;
    auto* singleton = exe::GameTuning_GetSingleton(0);
    pilotBot->unit_0->paletteModelsRemaining->field_40 = singleton->field_670;
    auto* unit_03 = pilotBot->unit_0.get();
    auto* paletteRetains3 = unit_03->paletteRetains.get();
    auto* paletteModelsRemaining = unit_03->paletteModelsRemaining.get();
    const float pitchTargetOrLive = exe::PilotCommand_GetPitchTargetOrLive(paletteRetains3);
    exe::Bot_SetDirectionFromHeadingPitch(paletteModelsRemaining, exe::BotTask_CommandedHeading(paletteRetains3), pitchTargetOrLive);
}

// 9A3930
void BotStateFollow_DestructBody(BotStateFollow* self, s32 extra) {
    exe::FollowObserverMember_Destroy(&self->field_18);
    exe::LandSharedState_Destroy(self, extra);
}

// 9A39C0
void BotStateDepthChargeLeave_Enter(BotApproachDepthCharge* self) {
    self->flyAbove40 = exe::Random_UniformFloatRange(1, 4.0f, 7.0f);
}

// 9A39F0
PilotCommand* BotStateDepthChargeLeave_Tick(BotApproachDepthCharge* self, float dt) {
    auto* pilotBot = &self->dropBalance2c;
    self->dropBalance2c.unit_0->field_78 = 3;
    self->flyAbove40 -= dt;
    exe::PilotBot_CommandPitchFromAltitude(pilotBot, 2e+03f, 1.5f);
    auto* paletteRetains = pilotBot->unit_0->paletteRetains.get();
    paletteRetains->field_2C4 = 0.0f;
    paletteRetains->field_2CC = 1;
    auto* paletteRetains2 = pilotBot->unit_0->paletteRetains.get();
    paletteRetains2->field_278 = 1.0f;
    paletteRetains2->field_27C = 1;
    paletteRetains2->field_2A8 = 0.0f;
    paletteRetains2->field_2AC = 1;
    paletteRetains2->field_2D8 = 0;
    return paletteRetains2;
}

// 9A3AE0
Unit* BotStateDepthChargeTurnTo_Enter(BotApproachDepthCharge* self) {
    auto* unit_0 = self->dropBalance2c.unit_0.get();
    const float x = !(unit_0->sessionNumber > 0.0f) ? 1.0f : -1.0f;
    auto* parent = unit_0->parent.get();
    float x2{};
    if (!callVirtual<bool>(parent, 23, {16}) && !callVirtual<bool>(parent, 23, {22})) {
        x2 = 1.3f;
    }
    else {
        x2 = 1.1f;
    }
    auto* unit_02 = self->dropBalance2c.unit_0.get();
    self->flyAbove40 = unit_02->right->field_25C * x * x2;
    return unit_02;
}

// 9A3B70
void BotStateDepthChargeTurnTo_Tick(BotApproachDepthCharge* self, u32) {
    self->dropBalance2c.unit_0->field_78 = 3;
    auto* paletteRetains = self->dropBalance2c.unit_0->paletteRetains.get();
    paletteRetains->field_2C4 = self->flyAbove40;
    auto* pilotBot = &self->dropBalance2c;
    paletteRetains->field_2CC = 1;
    auto* unit_0 = pilotBot->unit_0.get();
    auto* paletteRetains2 = unit_0->paletteRetains.get();
    const float x_190 = unit_0->right->field_190;
    paletteRetains2->field_2B0 = 0;
    paletteRetains2->field_2B4 = x_190;
    paletteRetains2->field_2D8 = 1;
    auto* unit_02 = pilotBot->unit_0.get();
    const s32 value_38 = unit_02->field_38;
    exe::PilotBot_CommandCruiseAltitude(pilotBot, value_38, unit_02->field_40 * 1.4f, unit_02->firstChild, s32(floatBits(0.6f)));
}

// ---- functions whose arguments come in registers
void enter_9A3930(Cpu& c) { enterPrivate(c, 0, [&] { return BotStateFollow_DestructBody(incoming<BotStateFollow*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotApproachDepthCharge_PickAimOffset), "auto_ai", "BotApproachDepthCharge_PickAimOffset", GAME_MEMBER(BotApproachDepthCharge_PickAimOffset)},
    {EXE_ROW(fn::other::BSP_BotApproachDepthCharge_UpdateStickHalfLength), "auto_ai", "BotApproachDepthCharge_UpdateStickHalfLength", GAME_MEMBER(BotApproachDepthCharge_UpdateStickHalfLength)},
    {EXE_ROW(fn::other::BSP_BotApproachDepthCharge_Construct), "auto_ai", "BotApproachDepthCharge_Construct", GAME_MEMBER(BotApproachDepthCharge_Construct)},
    {EXE_ROW(fn::ai::BotApproachDepthCharge_GetAimPoint), "auto_ai", "BotApproachDepthCharge_GetAimPoint", GAME_MEMBER(BotApproachDepthCharge_GetAimPoint)},
    {EXE_ROW(fn::files::BSP_BotApproachDepthCharge_ConstructFromStream), "auto_ai", "BotApproachDepthCharge_ConstructFromStream", GAME_MEMBER(BotApproachDepthCharge_ConstructFromStream)},
    {EXE_ROW(fn::ai::BSP_BotStateDepthChargeAttackRun_Construct), "auto_ai", "BotStateDepthChargeAttackRun_Construct", GAME_MEMBER(BotStateDepthChargeAttackRun_Construct)},
    {EXE_ROW(fn::ai::BotStateDepthChargeAttackRun_Tick), "auto_ai", "BotStateDepthChargeAttackRun_Tick", GAME_MEMBER(BotStateDepthChargeAttackRun_Tick)},
    {s32(game::exe::fn::other::BSP_BotStateFollow_DestructBody), "auto_ai", "BotStateFollow_DestructBody", enter_9A3930},
    {EXE_ROW(fn::ai::BotStateDepthChargeLeave_Enter), "auto_ai", "BotStateDepthChargeLeave_Enter", GAME_MEMBER(BotStateDepthChargeLeave_Enter)},
    {EXE_ROW(fn::ai::BotStateDepthChargeLeave_Tick), "auto_ai", "BotStateDepthChargeLeave_Tick", GAME_MEMBER(BotStateDepthChargeLeave_Tick)},
    {EXE_ROW(fn::ai::BotStateDepthChargeTurnTo_Enter), "auto_ai", "BotStateDepthChargeTurnTo_Enter", GAME_MEMBER(BotStateDepthChargeTurnTo_Enter)},
    {EXE_ROW(fn::ai::BotStateDepthChargeTurnTo_Tick), "auto_ai", "BotStateDepthChargeTurnTo_Tick", GAME_MEMBER(BotStateDepthChargeTurnTo_Tick)},
};
extern "C" const x32::Fn k3a_009A31A0 = GAME_MEMBER(BotApproachDepthCharge_PickAimOffset); extern "C" void k3_009A31A0(x32::Cpu& c) { k3a_009A31A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A3290 = GAME_MEMBER(BotApproachDepthCharge_UpdateStickHalfLength); extern "C" void k3_009A3290(x32::Cpu& c) { k3a_009A3290(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A3390 = GAME_MEMBER(BotApproachDepthCharge_Construct); extern "C" void k3_009A3390(x32::Cpu& c) { k3a_009A3390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A35D0 = GAME_MEMBER(BotApproachDepthCharge_ConstructFromStream); extern "C" void k3_009A35D0(x32::Cpu& c) { k3a_009A35D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A36A0 = GAME_MEMBER(BotStateDepthChargeAttackRun_Construct); extern "C" void k3_009A36A0(x32::Cpu& c) { k3a_009A36A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
