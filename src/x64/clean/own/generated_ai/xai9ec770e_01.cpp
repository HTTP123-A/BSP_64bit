// xai9ec770e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ai/driver_state.h"
#include "own/ai/tube_cache.h"
#include "own/ships/lever_rates.h"
#include "own/ships/role_state.h"   // the unit group of a unit lives in the owner of the role owner layer
#include "xai9ec770e_calls.h"
#include "own/weapons/director/state/settings.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9ec770e {
namespace {
// 9EC7C0
// to polish: block left with break
float UnitBot_ComputeThrottleCeiling(UnitBot* self, float x1, float x2, float x3) {
    const s32 singleton = exe::GameSettings_GetSingleton(self);
    float x = exe::Math_InterpolateClamped(0, 1.0f, 1.0f, pointer<Entity>(singleton)->field_6EC, x2) * x1;
    const float x4 = !(x > 0.0f) ? -0.0f - x : x;
    const s32 singleton2 = exe::GameSettings_GetSingleton(0);
    const s32 singleton3 = exe::GameSettings_GetSingleton(0);
    const float interpolateClamped = exe::Math_InterpolateClamped(pointer<Entity>(singleton3)->field_6CC, 1.0f, pointer<Entity>(singleton2)->field_6D0, 0, x4);
    if (!(x > 0.0f)) x = -0.0f - x;
    const s32 singleton4 = exe::GameSettings_GetSingleton(0);
    const s32 singleton5 = exe::GameSettings_GetSingleton(0);
    const float interpolateClamped2 = exe::Math_InterpolateClamped(pointer<Entity>(singleton5)->field_6E0, 1.0f, pointer<Entity>(singleton4)->field_6E4, 0, x);
    const s32 singleton6 = exe::GameSettings_GetSingleton(0);
    const float interpolateClamped3 = exe::Math_InterpolateClamped(1.0f, x3, 0, pointer<Entity>(singleton6)->field_6D4, interpolateClamped);
    const s32 singleton7 = exe::GameSettings_GetSingleton(0);
    float interpolateClamped4 = exe::Math_InterpolateClamped(1.0f, x3, 0, pointer<Entity>(singleton7)->field_6E8, interpolateClamped2);
    auto* child_3FC = self->field_3FC.get();
    float x_980 = ::ships::controlsOf(child_3FC).throttle;
    if (!(x_980 > 0.0f)) x_980 = -0.0f - x_980;
    if (interpolateClamped3 > x_980) {
        interpolateClamped4 = interpolateClamped3;
    }
    else if (!(x_980 > interpolateClamped4)) interpolateClamped4 = x_980;
    float x5{};
    do {
        auto* child_73C = child_3FC->field_73C.get();
        if (child_73C->field_28 >= 0.0f) {
            x5 = child_73C->field_24 / self->field_3C4;
            if (interpolateClamped4 > x5) break;
        }
        x5 = interpolateClamped4;
    } while (false);
    if (self->field_364 != 0) return x5;
    const float x6 = -x5;
    if (!(-0.625f > x6)) return x6;
    return -0.625f;
}

// 9F0AD0
// to polish: 12 places without a name
void ShipAi_AdmitTorpedoContactTrack_Provisional(ShipAi* self, s32 arg1) {
    const s32 value_400 = self->field_400;
    if (value_400 >= 128) return;
    if (value_400 > 0) {
        auto* object = &self->field_404;
        s32 value = 0;
        do {
            auto* gameSettings_0 = object->gameSettings_0.get();
            if (gameSettings_0->field_48 == arg1) {
                const s32 singleton = exe::GameSettings_GetSingleton(gameSettings_0);
                at<float>(pointer<u8>(at<s32>(&self->field_404, value * 4)), 20) = pointer<Entity>(singleton)->field_1F0 + 1.0f;
                return;
            }
            ++value;
            object = advance(object, 4);
        } while (value < self->field_400);
    }
    auto* object_24 = g_F8A688.get();
    const s32 value2 = self->unitInstance_3FC->field_390 * 36;
    float uniformFloatRange = exe::Random_UniformFloatRange(1, at<s32>(&object_24->items_0, value2 + 16), at<s32>(&object_24->items_0, value2 + 20));
    auto* object_242 = g_F8A688.get();
    const float x = at<float>(&object_242->items_0, value2 + 24);
    const float x_9C8 = floatOf(self->unitInstance_3FC->field_9C8);
    if (x_9C8 > x) uniformFloatRange = x_9C8 / x * uniformFloatRange;
    float uniformFloatRange2 = exe::Random_UniformFloatRange(1, at<s32>(&object_242->items_0, value2 + 28), at<s32>(&object_242->items_0, value2 + 32));
    auto* object_243 = g_F8A688.get();
    if (pointer<EntityPose>(arg1)->field_49C != 0) uniformFloatRange2 = at<float>(object_243, value2 + 36) + uniformFloatRange2;
    const float uniformFloatRange3 = exe::Random_UniformFloatRange(1, at<s32>(object_243, value2 + 40), at<s32>(object_243, value2 + 44));
    if (pointer<EntityPose>(arg1)->recon_54.get() == self->unitInstance_3FC->recon_54.get()) {
        if (uniformFloatRange > 25.0f) {
            uniformFloatRange2 = 0.0f;
        }
        else {
            uniformFloatRange2 = 0.0f;
            uniformFloatRange = 25.0f;
        }
    }
    auto* allocate2 = as<ShipAi>(allocate(104u));
    Object_27* provisional{};
    if (!allocate2) {
        provisional = nullptr;
    }
    else {
        provisional = exe::ShipAi_ContactTrackConstruct_Provisional(allocate2, 5.0f, 12.0f, (uniformFloatRange3 + pointer<EntityPose>(arg1)->field_314->field_E4) * uniformFloatRange, arg1, uniformFloatRange2, uniformFloatRange3, 1);
    }
    at<s32>(&self->field_404, self->field_400 * 4) = addressOf(provisional);
    ++self->field_400;
}

// 9F39C0
// to polish: 4 places without a name
ShipAi* ShipAi_BrainConstruct(ShipAi* self, s32 arg1) {
    exe::ShipAi_BrainRecordConstruct(self, arg1);
    auto* botStateRegistry = &self->field_B5C;
    exe::BotStateRegistry_Construct(botStateRegistry);
    auto* shipAi = advance(self, 2928);
    self->turnBudget08 = kTable_ShipAi__;
    botStateRegistry->profileWord00 = kTable_ShipAi___;
    shipAi->shipAi_4.address = addressOf(self);
    shipAi->turnBudget08 = kTable_ShipAi____;
    shipAi->navigation = -99.0f;
    shipAi->value14c = -99.0f;
    self->shipAi_B84.address = addressOf(self);
    self->field_B80 = kTable_ShipAi_____;
    self->shipAi_B90.address = addressOf(self);
    self->field_B8C = kTable_ShipAi______;
    self->field_BB8 = 1;
    self->field_B94 = 0;
    auto* shipAi2 = advance(self, 3040);
    shipAi2->shipAi_4.address = addressOf(self);
    shipAi2->turnBudget08 = kTable_ShipAi_______;
    shipAi2->value14c = 1.0f;
    shipAi2->value170 = 0;
    shipAi2->field_11 = 0;
    self->shipAi_C08.address = addressOf(self);
    self->field_C04 = kTable_ShipAi________;
    self->shipAi_C10.address = addressOf(self);
    self->field_C0C = kTable_ShipAi_________;
    self->field_C14 = 0;
    exe::ShipAi_AttackMoveConstruct(advance(self, 3096), self);
    exe::ShipAiSubAttack_Construct(&self->field_2124, self);
    self->shipAi_2200.address = addressOf(self);
    self->field_21FC = kTable_ShipAi__________;
    self->field_2204 = 0;
    exe::BotStateRegistry_Add(botStateRegistry, kText_cruise, shipAi);
    exe::BotStateRegistry_Add(botStateRegistry, kText_stop, &self->field_B80);
    exe::BotStateRegistry_Add(botStateRegistry, kText_follow, &self->field_B8C);
    exe::BotStateRegistry_Add(botStateRegistry, kText_land, shipAi2);
    exe::BotStateRegistry_Add(botStateRegistry, kText_movetopos, &self->field_C04);
    exe::BotStateRegistry_Add(botStateRegistry, kText_moveonpath, &self->field_C0C);
    exe::BotStateRegistry_Add(botStateRegistry, kText_attackmove, advance(self, 3096));
    exe::BotStateRegistry_Add(botStateRegistry, kText_sub_attack, &self->field_2124);
    exe::BotStateRegistry_Add(botStateRegistry, kText_kamikaze_attack, &self->field_21FC);
    return self;
}

// ---- functions whose arguments come in registers

// Hand-written lifetime rows for the captain and its embedded records.
ShipAi* constructBrain(ShipAi* self, s32 shipAddress) {
    self->turnBudget08 = kTable_ShipAi;
    exe::ShipAi_NavigationBlockConstruct(&self->navigation, shipAddress);
    self->ship = shipAddress;
    auto* ship = pointer<EntityPose>(shipAddress);
    self->type.address = ship->field_538.address;
    self->skill = ship->field_73C;
    self->submarine = callVirtual<bool>(ship, 23, {8}) ? shipAddress : 0;
    self->director.address = ship->entityCommand_738.address;
    auto* link = self->submarine ? as<ShipAi>(allocate(4u)) : nullptr;
    if (link) link->turnBudget08 = self->submarine;
    self->shipAi_AC4.address = addressOf(link);

    // The two tube lists are filled on first use.
    game::ai::startTubes(self);
    self->mostThrottle = 1.0f;
    self->field_AF4 = 3;
    self->field_AFC = 0;
    self->field_B00 = 0;
    self->field_B04 = 0;
    self->field_B0C = 0;
    self->field_B08 = 1;
    self->field_AF8 = kTable_ShipAi_;
    self->target = 0;
    self->field_B24 = 0;
    self->knowsGoal = 1;
    self->goal = g_F87574;
    self->field_B30 = g_F87578;
    self->field_B34 = g_F8757C;
    self->field_B38 = 0;

    // Keep the random draws in the original order.
    const float interval = exe::Random_UniformFloatRange(1, 1.0f, 2.0f);
    auto& warnings = game::ai::startWarnings(self, interval);
    warnings.left = -exe::Random_UniformFloatRange(1, 0, interval);
    self->field_B44 = 1.0f;
    self->field_B48 = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_B4C = 1.0f;
    self->field_B50 = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_B54 = 2.0f;
    self->field_B58 = -exe::Random_UniformFloatRange(1, 0, 2.0f);
    const s32 singleton = exe::GameSettings_GetSingleton(0);
    const s32 singleton2 = exe::GameSettings_GetSingleton(0);
    self->field_B44 = exe::Random_UniformFloatRange(1, pointer<Entity>(singleton2)->field_1EC, pointer<Entity>(singleton)->field_1F0);
    const s32 singleton3 = exe::GameSettings_GetSingleton(0);
    const s32 singleton4 = exe::GameSettings_GetSingleton(0);
    self->field_B4C = exe::Random_UniformFloatRange(1, pointer<Entity>(singleton4)->field_180.field_10, pointer<Entity>(singleton3)->field_180.field_14);
    self->shipAi_4.address = addressOf(exe::CriticalSection_Create());
    return self;
}

x32::Rep lifetimeRows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAi_BrainRecordConstruct), "ai_ships", "constructBrain", GAME_MEMBER(constructBrain)},
};
extern "C" const x32::Fn k3a_009F1160 = GAME_MEMBER(constructBrain); extern "C" void k3_009F1160(x32::Cpu& c) { k3a_009F1160(c); }   // K3 direct target
const bool lifetimeInstalled = install(lifetimeRows);

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_UnitBot_ComputeThrottleCeiling), "auto_ai", "UnitBot_ComputeThrottleCeiling", GAME_MEMBER(UnitBot_ComputeThrottleCeiling)},
    {EXE_ROW(fn::weapons::BSP_ShipAi_AdmitTorpedoContactTrack_Provisional), "auto_ai", "ShipAi_AdmitTorpedoContactTrack_Provisional", GAME_MEMBER(ShipAi_AdmitTorpedoContactTrack_Provisional)},
    {EXE_ROW(fn::ships::BSP_ShipAi_BrainConstruct), "auto_ai", "ShipAi_BrainConstruct", GAME_MEMBER(ShipAi_BrainConstruct)},
};
extern "C" const x32::Fn k3a_009F39C0 = GAME_MEMBER(ShipAi_BrainConstruct); extern "C" void k3_009F39C0(x32::Cpu& c) { k3a_009F39C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009EC7C0 = GAME_MEMBER(UnitBot_ComputeThrottleCeiling); extern "C" void k3_009EC7C0(x32::Cpu& c) { k3a_009EC7C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F0AD0 = GAME_MEMBER(ShipAi_AdmitTorpedoContactTrack_Provisional); extern "C" void k3_009F0AD0(x32::Cpu& c) { k3a_009F0AD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
