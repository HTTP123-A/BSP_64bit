// xai7b4170e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai7b4170e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai7b4170e {
namespace {
// 7B4170
Object_1* bot_task_clear_point_valid(Object_1* object) {
    object->field_C = 0;
    return object;
}

// 7B4180
void bot_task_notify_current_state(TakeoffTask* self) {
    auto* child_310 = self->field_310.get();
    if (child_310) callVirtual(child_310, 2);
}

// 7B4390
Vec3* BotApproachRocket_AimPoint(BotApproachRocket* self, Vec3* to) {
    auto* rocket_D4 = self->rocket_D4.get();
    float ignitionLift{};
    if (!rocket_D4) {
        ignitionLift = 0.0f;
    }
    else {
        ignitionLift = exe::RocketClass_IgnitionLift(rocket_D4->rocketClass_314);
    }
    const float x_20 = self->field_58.field_20;
    const float x_24 = self->field_58.field_24;
    to->x = self->field_58.field_1C + 0.0f;
    to->y = ignitionLift + x_20;
    to->z = 0.0f + x_24;
    return to;
}

// 7B4500
// to polish: 4 places without a name
void LandStateObserverVector_Resize(LandStateObserverVector* self, s32 arg1) {
    if (arg1 > self->field_8) exe::LandStateObserverVector_Reserve(self, arg1);
    const s32 value_4 = self->field_4;
    if (value_4 < arg1) {
        s32 value = value_4 * 24;
        s32 value2 = arg1 - value_4;
        for (;;) {
            auto* object = as<Object_9>(advance(self->field_0.get(), value));
            if (object) {
                object->field_4 = 0;
                object->field_8 = 0;
                object->field_C = 0;
                object->field_14 = 0;
                object->field_10 = 1;
                object->field_0 = kTable_LandStateObserverVector;
            }
            value += 24;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        auto* child_0 = self->field_0.get();
        const s32 value4 = self->field_4 * 3;
        call(u32(at<s32>(pointer<u8>(at<s32>(child_0, value4 * 8)), 0)), advance(child_0, value4 * 8), {0});
    }
    self->field_4 = arg1;
}

// 7B45F0
void LandSharedState_Destroy(LandSharedState* self) {
    auto* landStateObserverVector = &self->field_C;
    exe::LandStateObserverVector_Resize(landStateObserverVector, 0);
    exe::free(landStateObserverVector->field_0);
    self->field_0 = kTable_Vt00D056D0;
}

// 7B48E0
void BotStateRocketGoTowards_Enter(BotApproachRocket* self) {
    self->field_20 = 0;
    exe::BotApproachRocket_SeedGlide(self->botApproachRocket_4);
    auto* botApproachRocket_4 = self->botApproachRocket_4.get();
    auto* child_8 = botApproachRocket_4->field_8.get();
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, s32(floatBits(0.8f)), s32(floatBits(1.1f)));
    botApproachRocket_4->field_48 = uniformFloatRange * child_8->field_18C;
    auto* botApproachRocket_42 = self->botApproachRocket_4.get();
    const float x_104 = botApproachRocket_42->field_14->field_104;
    auto* botApproachTargetRef = &botApproachRocket_42->field_58;
    botApproachTargetRef->field_50 = x_104;
    botApproachTargetRef->field_4C = x_104;
    botApproachTargetRef->field_48 = x_104;
    botApproachTargetRef->field_41 = 1;
    auto* child_14 = botApproachRocket_42->field_14.get();
    const float x_128 = child_14->field_128;
    const float x_12C = child_14->field_12C;
    const float x_130 = child_14->field_130;
    botApproachTargetRef->field_64 = child_14->field_124;
    botApproachTargetRef->field_68 = x_128;
    botApproachTargetRef->field_6C = x_12C;
    botApproachTargetRef->field_70 = x_130;
    exe::BotApproachTargetRef_PickBodyFrameAimOffset(botApproachTargetRef);
}

// 7B4D90
BotStateRocketAttackRun* BotStateRocketAttackRun_Construct(BotStateRocketAttackRun* self, s32 arg1) {
    self->field_4 = arg1;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_8 = 0;
    self->field_0 = kTable_BotStateRocketAttackRun;
    self->field_18 = 1.0f;
    self->field_1C = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_20 = 0.0f;
    return self;
}

// 7B4ED0
void PilotPlan_SetDirectThrottle(PilotPlan* self, float x1) {
    float x = -0.0f - x1;
    if (0.0f > x) {
        x = 0.0f;
    }
    else if (x > 1.0f) x = 1.0f;
    if (0.0f > x1) {
        x1 = 0.0f;
    }
    else if (x1 > 1.0f) x1 = 1.0f;
    self->field_278 = x1;
    self->field_27C = 1;
    self->field_2A8 = x;
    self->field_2AC = 1;
    self->field_2D8 = 0;
}

// 7B4F40
void BotStateRocketAttackRun_Enter(BotStateRocketAttackRun* self) {
    self->field_20 = 0.0f;
    self->field_18 = 0.4f;
}

// 7B5300
void BotStateRocketAim_Enter(BotApproachRocket* self) {
    self->field_1D = 0;
    self->field_1C = 0;
    self->field_18 = exe::Random_UniformFloatRange(1, s32(floatBits(0.2f)), 1.0f);
}

// 7B5390
void BotApproachRocket_SetLeadFromFlightTime(BotApproachRocket* self, float x1) {
    auto* rocket_D4 = self->rocket_D4.get();
    if (rocket_D4) {
        const float flightTimeToRange = exe::Rocket_FlightTimeToRange(rocket_D4, x1);
        if (0.0f > flightTimeToRange) {
            self->field_58.field_44 = 0.0f;
            return;
        }
        if (!(flightTimeToRange > 3e+01f)) {
            self->field_58.field_44 = flightTimeToRange;
            return;
        }
        self->field_58.field_44 = 3e+01f;
    }
}

// 7B5400
Vec3* BotApproachRocket_GetBodyAimOffset(BotApproachRocket* self, Vec3* to) {
    to->x = self->field_58.field_28;
    to->y = self->field_58.field_2C;
    to->z = self->field_58.field_30;
    return to;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::bot_task_clear_point_valid), "auto_ai", "bot_task_clear_point_valid", GAME_STDCALL(bot_task_clear_point_valid)},
    {EXE_ROW(fn::ai::bot_task_notify_current_state), "auto_ai", "bot_task_notify_current_state", GAME_MEMBER(bot_task_notify_current_state)},
    {EXE_ROW(fn::ai::BotApproachRocket_AimPoint), "auto_ai", "BotApproachRocket_AimPoint", GAME_MEMBER(BotApproachRocket_AimPoint)},
    {EXE_ROW(fn::other::BSP_LandStateObserverVector_Resize), "auto_ai", "LandStateObserverVector_Resize", GAME_MEMBER(LandStateObserverVector_Resize)},
    {EXE_ROW(fn::other::BSP_LandSharedState_Destroy), "auto_ai", "LandSharedState_Destroy", GAME_MEMBER(LandSharedState_Destroy)},
    {EXE_ROW(fn::ai::BotStateRocketGoTowards_Enter), "auto_ai", "BotStateRocketGoTowards_Enter", GAME_MEMBER(BotStateRocketGoTowards_Enter)},
    {EXE_ROW(fn::weapons::BSP_BotStateRocketAttackRun_Construct), "auto_ai", "BotStateRocketAttackRun_Construct", GAME_MEMBER(BotStateRocketAttackRun_Construct)},
    {EXE_ROW(fn::planes::BSP_PilotPlan_SetDirectThrottle), "auto_ai", "PilotPlan_SetDirectThrottle", GAME_MEMBER(PilotPlan_SetDirectThrottle)},
    {EXE_ROW(fn::ai::BotStateRocketAttackRun_Enter), "auto_ai", "BotStateRocketAttackRun_Enter", GAME_MEMBER(BotStateRocketAttackRun_Enter)},
    {EXE_ROW(fn::ai::BotStateRocketAim_Enter), "auto_ai", "BotStateRocketAim_Enter", GAME_MEMBER(BotStateRocketAim_Enter)},
    {EXE_ROW(fn::render::BSP_BotApproachRocket_SetLeadFromFlightTime), "auto_ai", "BotApproachRocket_SetLeadFromFlightTime", GAME_MEMBER(BotApproachRocket_SetLeadFromFlightTime)},
    {EXE_ROW(fn::weapons::BSP_BotApproachRocket_GetBodyAimOffset), "auto_ai", "BotApproachRocket_GetBodyAimOffset", GAME_MEMBER(BotApproachRocket_GetBodyAimOffset)},
};
extern "C" const x32::Fn k3a_007B4500 = GAME_MEMBER(LandStateObserverVector_Resize); extern "C" void k3_007B4500(x32::Cpu& c) { k3a_007B4500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B45F0 = GAME_MEMBER(LandSharedState_Destroy); extern "C" void k3_007B45F0(x32::Cpu& c) { k3a_007B45F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B4D90 = GAME_MEMBER(BotStateRocketAttackRun_Construct); extern "C" void k3_007B4D90(x32::Cpu& c) { k3a_007B4D90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B5390 = GAME_MEMBER(BotApproachRocket_SetLeadFromFlightTime); extern "C" void k3_007B5390(x32::Cpu& c) { k3a_007B5390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B4ED0 = GAME_MEMBER(PilotPlan_SetDirectThrottle); extern "C" void k3_007B4ED0(x32::Cpu& c) { k3a_007B4ED0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B5400 = GAME_MEMBER(BotApproachRocket_GetBodyAimOffset); extern "C" void k3_007B5400(x32::Cpu& c) { k3a_007B5400(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
