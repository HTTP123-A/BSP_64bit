// xai7b5780e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai7b5780e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai7b5780e {
namespace {
// 7B5780
BotStateRocketGoAway* BotStateRocketGoAway_Construct(BotStateRocketGoAway* self, BotApproachRocket* botApproachRocket) {
    self->field_4.botApproachRocket_0.address = addressOf(botApproachRocket);
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_8 = 0;
    self->field_0 = kTable_BotStateRocketGoAway;
    self->field_24 = 0;
    self->field_28 = 2.0f;
    self->field_2C = 5.0f;
    self->field_30 = exe::Random_UniformFloatRange(1, 0, 5.0f);
    self->field_34 = 2.0f;
    self->field_38 = 5.0f;
    self->field_3C = exe::Random_UniformFloatRange(1, 0, 5.0f);
    self->field_40 = 1.0f;
    self->field_44 = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_18 = exe::Random_UniformFloatRange(1, s32(floatBits(0.3f)), s32(floatBits(0.9f)));
    self->field_4C = 1e+03f;
    return self;
}

// 7B59D0
void BotStateRocketGoAway_ReplanPitch(BotStateRocketGoAway* self) {
    auto* botApproachRocket_0 = self->field_4.botApproachRocket_0.get();
    auto* pilotBot = &self->field_4;
    if (botApproachRocket_0->entityPose_70) {
        auto* entityPose_4 = botApproachRocket_0->entityPose_4.get();
        if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, botApproachRocket_0);
        if (!(3e+01f > entityPose_4->field_100)) {
            auto* botApproachRocket_02 = pilotBot->botApproachRocket_0.get();
            auto* entityPose_70 = botApproachRocket_02->entityPose_70.get();
            if (entityPose_70->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_70, botApproachRocket_02);
            const float pitchForAltitude = exe::PilotBot_PitchForAltitude(pilotBot, entityPose_70->field_100 + pilotBot->botApproachRocket_0->field_40);
            const float x = !(pitchForAltitude > 0.0f) ? pitchForAltitude : 0.0f;
            const float x2 = pitchForAltitude + 0.17453294f;
            float x_1EC = pilotBot->botApproachRocket_0->field_8->field_1EC;
            if (x_1EC > x2) x_1EC = x2;
            self->field_20 = exe::Random_UniformFloatRange(1, x, x_1EC);
            return;
        }
    }
    self->field_20 = pilotBot->botApproachRocket_0->field_8->field_1EC;
}

// 7B5AF0
void BotStateRocketGoAway_ReplanBank(BotStateRocketGoAway* self) {
    auto* botApproachRocket_0 = self->field_4.botApproachRocket_0.get();
    auto* entityPose_4 = botApproachRocket_0->entityPose_4.get();
    const s32 value_54 = botApproachRocket_0->field_54;
    const s32 value_4C = bitsOf(self->field_4C);
    u32 local[3]{};
    const float flyToPointHeading = exe::Bot_FlyToPointHeading(self, callVirtual<s32>(botApproachRocket_0, 0 /* AimPoint */, {local}), entityPose_4, value_4C, &self->field_48, value_54, 1.0f);
    float x = exe::Math_SubtractWrappedAngle(flyToPointHeading, callVirtualFloat(self->field_4.botApproachRocket_0->entityPose_4.get(), 20)) / 0.5235988f;
    if (-1.0f > x) {
        x = -1.0f;
    }
    else if (x > 1.0f) x = 1.0f;
    self->field_1C = exe::Random_UniformFloatRange(1, x - 1.0f, x + 1.0f) * 0.34906587f * -1.0f;
}

// 7B5C70
BotCondition* BotCondition_ConstructBase(BotCondition* self, s32 arg1) {
    auto* interfaceRequest = &self->field_4;
    self->field_0 = kTable_BotCondition;
    exe::InterfaceRequest_Construct(interfaceRequest, arg1);
    interfaceRequest->field_0 = kTable_FrontEndManager;
    return self;
}

// 7B5CD0
BotCondition* BotCondition_DeletingDtor(BotCondition* self, u32 arg1) {
    exe::TargetObserver_Destruct(&self->field_4);
    self->field_0 = kTable_BotCondition_;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7B5D30
BotCondition* BotCondition_PointOffNose_Construct(BotCondition* self, s32 arg1, float x2, float x3, float x4) {
    exe::BotCondition_ConstructBase(self, arg1);
    self->field_0 = kTable_BotCondition__;
    self->field_1C = x2;
    self->field_20 = x3;
    self->field_24 = x4;
    return self;
}

// 7B5DC0
BotCondition* BotCondition_PointOffNose_DeletingDtor(BotCondition* self, u32 arg1) {
    exe::TargetObserver_Destruct(&self->field_4);
    self->field_0 = kTable_BotCondition_;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7B5E20
BotCondition* BotCondition_PointDistance_Construct(BotCondition* self, s32 arg1, Vec3* to, float x3) {
    exe::BotCondition_ConstructBase(self, arg1);
    self->field_0 = kTable_BotCondition___;
    self->field_1C = to->x;
    self->field_20 = to->y;
    self->field_24 = to->z;
    self->field_28 = x3 * x3;
    return self;
}

// 7B5EB0
BotCondition* BotCondition_PointDistance_DeletingDtor(BotCondition* self, u32 arg1) {
    exe::TargetObserver_Destruct(&self->field_4);
    self->field_0 = kTable_BotCondition_;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7B65E0
void LandMoveToState_Destroy(LandMoveToState* self, s32 extra) {
    auto* callbackOwner = !self ? nullptr : &self->field_18;
    exe::CallbackOwner_Destroy(callbackOwner);
    exe::LandSharedState_Destroy(self, extra);
}

// 7B6630
void LandFollowState_Destroy(LandFollowState* self, s32 extra) {
    exe::FollowObserverMember_Destroy(&self->field_18);
    exe::LandSharedState_Destroy(self, extra);
}

// 7B6830
BotApproachRocket* BotApproachRocket_Construct(BotApproachRocket* self, Object_16* object, s32 arg2) {
    exe::BotApproachRocket_ConstructBase(self, object->field_50, arg2);
    auto* botStateRegistry = &self->field_D8;
    exe::BotStateRegistry_Construct(botStateRegistry);
    const float x_40 = self->field_40;
    const s32 value_38 = self->field_38;
    self->table = kTable_BotApproachRocket;
    botStateRegistry->profileWord00 = kTable_BotApproachRocket_;
    exe::BotStateMoveTo_Construct(as<BotStateMoveTo>(self->items_EC), self, arg2, x_40, x_40, value_38);
    exe::BotStateFollow_Construct(&self->field_128, self, 1e+02f);
    exe::BotStateFollow_Construct(&self->field_1C0, self, 1e+02f);
    auto* botStateMoveTo = as<BotStateMoveTo>(self->items_258);
    botStateMoveTo->botApproachRocket_4.address = addressOf(self);
    botStateMoveTo->field_C = 0;
    botStateMoveTo->field_10 = 0;
    botStateMoveTo->field_14 = 0;
    botStateMoveTo->field_8 = 0;
    botStateMoveTo->widgets = kTable_BotApproachRocket__;
    botStateMoveTo->field_18 = 1.4e+03f;
    botStateMoveTo->field_1C = 1.4e+03f;
    botStateMoveTo->field_20 = 0;
    auto* botStateMoveTo2 = as<BotStateMoveTo>(self->items_27C);
    botStateMoveTo2->botApproachRocket_4.address = addressOf(self);
    botStateMoveTo2->field_C = 0;
    botStateMoveTo2->field_10 = 0;
    botStateMoveTo2->field_14 = 0;
    botStateMoveTo2->field_8 = 0;
    botStateMoveTo2->widgets = kTable_BotApproachRocket___;
    botStateMoveTo2->field_18 = 0.0f;
    exe::BotStateRocketGoAway_Construct(advance(self, 668), self);
    exe::BotStateRocketAttackRun_Construct(&self->field_2EC, self);
    exe::BotStateRegistry_Add(botStateRegistry, kText_moveto_Rocket, as<BotStateMoveTo>(self->items_EC));
    exe::BotStateRegistry_Add(botStateRegistry, kText_follow_Rocket, &self->field_128);
    exe::BotStateRegistry_Add(botStateRegistry, kText_Rocket_prepare, &self->field_1C0);
    exe::BotStateRegistry_Add(botStateRegistry, kText_Rocket_gotowards, botStateMoveTo);
    exe::BotStateRegistry_Add(botStateRegistry, kText_Rocket_aim, botStateMoveTo2);
    exe::BotStateRegistry_Add(botStateRegistry, kText_Rocket_goaway, advance(self, 668));
    exe::BotStateRegistry_Add(botStateRegistry, kText_Rocket_attackrun, &self->field_2EC);
    return self;
}

// ---- functions whose arguments come in registers
void enter_7B65E0(Cpu& c) { enterPrivate(c, 0, [&] { return LandMoveToState_Destroy(incoming<LandMoveToState*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_7B6630(Cpu& c) { enterPrivate(c, 0, [&] { return LandFollowState_Destroy(incoming<LandFollowState*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_BotStateRocketGoAway_Construct), "auto_ai", "BotStateRocketGoAway_Construct", GAME_MEMBER(BotStateRocketGoAway_Construct)},
    {EXE_ROW(fn::weapons::BSP_BotStateRocketGoAway_ReplanPitch), "auto_ai", "BotStateRocketGoAway_ReplanPitch", GAME_MEMBER(BotStateRocketGoAway_ReplanPitch)},
    {EXE_ROW(fn::weapons::BSP_BotStateRocketGoAway_ReplanBank), "auto_ai", "BotStateRocketGoAway_ReplanBank", GAME_MEMBER(BotStateRocketGoAway_ReplanBank)},
    {EXE_ROW(fn::other::BSP_BotCondition_ConstructBase), "auto_ai", "BotCondition_ConstructBase", GAME_MEMBER(BotCondition_ConstructBase)},
    {EXE_ROW(fn::ai::BotCondition_DeletingDtor), "auto_ai", "BotCondition_DeletingDtor", GAME_MEMBER(BotCondition_DeletingDtor)},
    {EXE_ROW(fn::other::BSP_BotCondition_PointOffNose_Construct), "auto_ai", "BotCondition_PointOffNose_Construct", GAME_MEMBER(BotCondition_PointOffNose_Construct)},
    {EXE_ROW(fn::ai::BotCondition_PointOffNose_DeletingDtor), "auto_ai", "BotCondition_PointOffNose_DeletingDtor", GAME_MEMBER(BotCondition_PointOffNose_DeletingDtor)},
    {EXE_ROW(fn::other::BSP_BotCondition_PointDistance_Construct), "auto_ai", "BotCondition_PointDistance_Construct", GAME_MEMBER(BotCondition_PointDistance_Construct)},
    {EXE_ROW(fn::ai::BotCondition_PointDistance_DeletingDtor), "auto_ai", "BotCondition_PointDistance_DeletingDtor", GAME_MEMBER(BotCondition_PointDistance_DeletingDtor)},
    {s32(game::exe::fn::other::BSP_LandMoveToState_Destroy), "auto_ai", "LandMoveToState_Destroy", enter_7B65E0},
    {s32(game::exe::fn::other::BSP_LandFollowState_Destroy), "auto_ai", "LandFollowState_Destroy", enter_7B6630},
    {EXE_ROW(fn::weapons::BSP_BotApproachRocket_Construct), "auto_ai", "BotApproachRocket_Construct", GAME_MEMBER(BotApproachRocket_Construct)},
};
extern "C" const x32::Fn k3a_007B5780 = GAME_MEMBER(BotStateRocketGoAway_Construct); extern "C" void k3_007B5780(x32::Cpu& c) { k3a_007B5780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B59D0 = GAME_MEMBER(BotStateRocketGoAway_ReplanPitch); extern "C" void k3_007B59D0(x32::Cpu& c) { k3a_007B59D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B5AF0 = GAME_MEMBER(BotStateRocketGoAway_ReplanBank); extern "C" void k3_007B5AF0(x32::Cpu& c) { k3a_007B5AF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B5C70 = GAME_MEMBER(BotCondition_ConstructBase); extern "C" void k3_007B5C70(x32::Cpu& c) { k3a_007B5C70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B5D30 = GAME_MEMBER(BotCondition_PointOffNose_Construct); extern "C" void k3_007B5D30(x32::Cpu& c) { k3a_007B5D30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B5E20 = GAME_MEMBER(BotCondition_PointDistance_Construct); extern "C" void k3_007B5E20(x32::Cpu& c) { k3a_007B5E20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B6830 = GAME_MEMBER(BotApproachRocket_Construct); extern "C" void k3_007B6830(x32::Cpu& c) { k3a_007B6830(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_007B65E0 = &::game::xai7b5780e::enter_7B65E0; extern "C" void k3_007B65E0(x32::Cpu& c) { k3a_007B65E0(c); }   // K3 direct target (batch 6: adapter of this module)
