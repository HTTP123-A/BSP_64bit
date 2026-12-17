// xai9e4a00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9e4a00e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9e4a00e {
namespace {
// 9E4A00
ShipAiSubAttack* function_9E4A00(ShipAiSubAttack* self, u32 arg1) {
    exe::ShipAiObserverMember_DestructBody(&self->seeded);
    self->intervalC8 = kTable_Vt00D056D0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9E4DF0
ShipAiSubAttack* function_9E4DF0(ShipAiSubAttack* self, u32 arg1) {
    exe::ShipAiObserverMember_DestructBody(&self->seeded);
    self->intervalC8 = kTable_Vt00D056D0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9E50E0
ShipAiBrain* function_9E50E0(ShipAiSubAttack* self, u32 arg1) {
    auto* shipAiBrain = as<ShipAiBrain>(advance(self, -32));
    exe::ShipAiBrain_DestructMembers(shipAiBrain);
    if (arg1 & 1) exe::free(shipAiBrain);
    return shipAiBrain;
}

// 9E5110
void ShipAiListOwner_Destruct(ShipAiListOwner* self) {
    exe::STL_List_Destroy(&self->field_8);
    self->field_0 = kTable_Vt00D056D0;
}

// 9E5130
void ShipAiPlanner_Destruct(ShipAiPlanner* self) {
    auto* child_1508 = self->field_1508.get();
    self->field_1504 = kText_x;
    if (child_1508) callVirtual(child_1508, 2);
    self->field_14F4 = kTable_Vt00D056D0;
    self->field_14E0 = kTable_Vt00D056D0;
    self->field_14CC = kTable_Vt00D056D0;
    self->field_14C0 = kTable_Vt00D056D0;
    exe::STL_List_Destroy(&self->field_10);
    self->field_8 = kTable_Vt00D056D0;
    self->field_0 = kTable_Vt00D056D0;
}

// 9E52E0
// to polish: 13 places without a name
ShipAi* ShipAi_ObstacleNodeConstruct(ShipAi* self, Observer* observer, s32 arg2, float x3) {
    self->field_4.field_0 = 0;
    at<s32>(&self->field_4, 4) = 0;
    at<s32>(&self->field_4, 8) = 0;
    at<s32>(&self->field_4, 16) = 0;
    at<u8>(&self->field_4, 12) = 1;
    self->turnBudget08 = kTable_LandStateObserverVector;
    at<s32>(&self->field_4, 20) = 0;
    if (observer) {
        at<s32>(&self->field_4, 16) = addressOf(observer);
        exe::Observer_RegisterPair(observer, self);
    }
    at<s32>(&self->field_4, 24) = arg2;
    if (!observer) x3 = -1.0f;
    at<float>(&self->field_4.field_28.field_4C, 0) = x3;
    at<u8>(&self->field_4.field_28, 61) = 0;
    self->field_88 = 0;
    at<u8>(&self->field_4.field_28, 73) = 0;
    self->valueA18 = 0;
    at<u8>(&self->field_4.field_28, 72) = 0;
    at<u8>(&self->field_4.field_28, 60) = 1;
    self->field_7C = 0.0f;
    self->field_84 = -1e+03f;
    self->field_80 = -1e+03f;
    at<float>(&self->field_4.field_28, 68) = 0.0f;
    return self;
}

// 9E5460
void ShipAi_DestructBase(ShipAi* self) {
    self->turnBudget08 = kTable_ShipAi;
    const s32 value_AC4 = self->field_AC4;
    if (value_AC4 != 0) {
        exe::free(value_AC4);
        self->field_AC4 = 0;
    }
    exe::CriticalSection_DestroyOwned(&self->field_4);
    exe::ObserverMember9348_Destruct(&self->field_AF8);
    const s32 value_AE0 = self->field_AE0;
    if (value_AE0 != 0) exe::free(value_AE0);
    self->field_AE0 = 0;
    self->field_AE4 = 0;
    self->field_AE8 = 0;
    const s32 value_AD0 = self->field_AD0;
    if (value_AD0 != 0) exe::free(value_AD0);
    self->field_AD0 = 0;
    self->field_AD4 = 0;
    self->field_AD8 = 0;
    exe::Unknown_Dtor(advance(&self->field_4, 4));
}

// 9E5530
// to polish: 13 places without a name
ShipAi* ShipAi_AttackMoveRingConstruct(ShipAi* self, s32 arg1) {
    auto* criticalSection = &self->field_4;
    self->turnBudget08 = arg1;
    auto* object = &criticalSection->field_28;
    s32 value = 59;
    for (;;) {
        criticalSection->field_0 = 0;
        object->field_4 = 0.0f;
        object->field_0 = 0.0f;
        at<float>(object, -4) = 0.0f;
        at<float>(object, -8) = 0.0f;
        at<float>(object, -12) = 0.0f;
        at<float>(object, -16) = 0.0f;
        object->field_14 = 0.0f;
        object->field_8 = 0.0f;
        object->field_C = 0.0f;
        object->field_10 = 0.0f;
        object->field_18 = 0;
        object->field_20 = exe::Random_UniformFloatRange(1, 0, 2.0f);
        object->field_1C = 1e+03f;
        criticalSection = advance(criticalSection, 76);
        object = advance(object, 76);
        const s32 value2 = value - 1;
        if (value - 1 < 0) break;
        value = value2;
    }
    exe::ShipAi_RangeCurveClear(advance(self, 4800));
    exe::ShipAi_RangeCurveClear(advance(self, 5040));
    auto* object2 = &self->field_14A0;
    object2->field_4 = exe::ShipAiTraffic_ListHeadNode();
    object2->field_8 = 0;
    self->field_11D8 = 0.0f;
    self->field_1218 = 0.0f;
    self->field_1214 = 0.0f;
    self->field_1210 = 0.0f;
    self->field_11E8 = 0;
    self->field_121C = -1.0f;
    self->field_11D6 = 0;
    self->field_11D5 = 0;
    self->field_11D4 = 0;
    self->field_11F0 = 1e+02f;
    self->field_11FC = -1.0f;
    self->field_1200 = 60;
    self->field_1220 = -1.0f;
    self->field_1224 = -1.0f;
    self->field_1208 = 0;
    self->field_1209 = 0;
    auto* shipAi = as<ShipAi>(advance(&self->field_4, 20));
    s32 value3 = 0;
    for (;;) {
        at<s32>(shipAi, -20) = at<s32>(pointer<u8>(self->turnBudget08), 2728);
        at<s32>(shipAi, -16) = addressOf(self);
        float x = std::fmod(float(value3) / 6e+01f * 6.2831855f, 6.2831855f);
        if (-3.1415927f >= x) {
            x += 6.2831855f;
        }
        else if (x > 3.1415927f) x -= 6.2831855f;
        at<float>(shipAi, -12) = x;
        float x2 = 1.5707964f - x;
        if (0.0f > x2) x2 += 6.2831855f;
        at<float>(shipAi, -8) = float(std::cos(double(x2)));
        at<float>(shipAi, -4) = 0.0f;
        ++value3;
        shipAi->turnBudget08 = bitsOf(float(std::sin(double(x2))));
        shipAi = advance(shipAi, 76);
        if (value3 >= 60) return self;
    }
}

// 9E5CA0
ShipAi* ShipAi_AttackMoveApproachConstruct(ShipAi* self, s32 arg1) {
    self->field_4.field_0 = arg1;
    self->turnBudget08 = kTable_ShipAi_;
    exe::ShipAi_AttackMoveRingConstruct(advance(&self->field_4, 4), arg1);
    return self;
}

// 9E5DA0
// to polish: 6 places without a name
void ShipAi_ApproachRateSlotBearing(ShipAi* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, float x11, float x12, float x13, float x14, s32 arg15, s32 arg16, s32 arg17) {
    Object_13& local = argumentObject<Object_13>(1);
    const float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(local.field_14, at<s32>(&self->field_4, 4));
    const s32 turnBudget08 = self->turnBudget08;
    local.field_14 = subtractWrappedAngle;
    at<float>(&self->field_4, 20) = exe::Unit_RateExpectedWeaponDamage(turnBudget08, &local);
    at<float>(&self->field_4, 24) = local.field_30;
    at<float>(&self->field_4, 32) = local.field_28;
    at<float>(&self->field_4, 28) = local.field_2C;
    at<float>(&self->field_4, 36) = local.field_34;
}

// 9E8360
// to polish: 8 places without a name
ShipAi* ShipAi_TrafficRecord_Construct(ShipAi* self, Observer* observer) {
    self->field_4.field_0 = 0;
    at<s32>(&self->field_4, 4) = 0;
    at<s32>(&self->field_4, 8) = 0;
    at<s32>(&self->field_4, 16) = 0;
    at<u8>(&self->field_4, 12) = 1;
    self->turnBudget08 = kTable_HudWeaponGroupArray;
    exe::ShipAi_RangeCurveClear(advance(&self->field_4, 20));
    Observer* observer2 = pointer<Observer>(at<s32>(&self->field_4, 16));
    if (observer2 != observer) {
        if (observer2) exe::Observer_UnregisterPair(observer2, self);
        at<s32>(&self->field_4, 16) = addressOf(observer);
        if (observer) exe::Observer_RegisterPair(observer, self);
    }
    self->lookAheadFloor318 = -1.0f;
    self->field_120 = 1.0f;
    return self;
}

// 9E8420
ShipAi* function_9E8420(ShipAi* self, u32 arg1) {
    exe::STL_List_Destroy(advance(&self->field_4, 4));
    self->turnBudget08 = kTable_Vt00D056D0;
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::function_9E4A00), "auto_ai", "function_9E4A00", GAME_MEMBER(function_9E4A00)},
    {EXE_ROW(fn::ai::function_9E4DF0), "auto_ai", "function_9E4DF0", GAME_MEMBER(function_9E4DF0)},
    {EXE_ROW(fn::ai::function_9E50E0), "auto_ai", "function_9E50E0", GAME_MEMBER(function_9E50E0)},
    {EXE_ROW(fn::ai::ShipAiListOwner_Destruct), "auto_ai", "ShipAiListOwner_Destruct", GAME_MEMBER(ShipAiListOwner_Destruct)},
    {EXE_ROW(fn::ships::BSP_ShipAiPlanner_Destruct), "auto_ai", "ShipAiPlanner_Destruct", GAME_MEMBER(ShipAiPlanner_Destruct)},
    {EXE_ROW(fn::ships::BSP_ShipAi_ObstacleNodeConstruct), "auto_ai", "ShipAi_ObstacleNodeConstruct", GAME_MEMBER(ShipAi_ObstacleNodeConstruct)},
    {EXE_ROW(fn::ships::BSP_ShipAi_DestructBase), "auto_ai", "ShipAi_DestructBase", GAME_MEMBER(ShipAi_DestructBase)},
    {EXE_ROW(fn::ships::BSP_ShipAi_AttackMoveRingConstruct), "auto_ai", "ShipAi_AttackMoveRingConstruct", GAME_MEMBER(ShipAi_AttackMoveRingConstruct)},
    {EXE_ROW(fn::ships::BSP_ShipAi_AttackMoveApproachConstruct), "auto_ai", "ShipAi_AttackMoveApproachConstruct", GAME_MEMBER(ShipAi_AttackMoveApproachConstruct)},
    {EXE_ROW(fn::ai::ShipAi_ApproachRateSlotBearing), "auto_ai", "ShipAi_ApproachRateSlotBearing", GAME_MEMBER(ShipAi_ApproachRateSlotBearing)},
    {EXE_ROW(fn::shipAi::trafficRecordConstruct), "auto_ai", "ShipAi_TrafficRecord_Construct", GAME_MEMBER(ShipAi_TrafficRecord_Construct)},
    {EXE_ROW(fn::ai::function_9E8420), "auto_ai", "function_9E8420", GAME_MEMBER(function_9E8420)},
};
extern "C" const x32::Fn k3a_009E5530 = GAME_MEMBER(ShipAi_AttackMoveRingConstruct); extern "C" void k3_009E5530(x32::Cpu& c) { k3a_009E5530(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E5130 = GAME_MEMBER(ShipAiPlanner_Destruct); extern "C" void k3_009E5130(x32::Cpu& c) { k3a_009E5130(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E52E0 = GAME_MEMBER(ShipAi_ObstacleNodeConstruct); extern "C" void k3_009E52E0(x32::Cpu& c) { k3a_009E52E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E5460 = GAME_MEMBER(ShipAi_DestructBase); extern "C" void k3_009E5460(x32::Cpu& c) { k3a_009E5460(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E5CA0 = GAME_MEMBER(ShipAi_AttackMoveApproachConstruct); extern "C" void k3_009E5CA0(x32::Cpu& c) { k3a_009E5CA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E8360 = GAME_MEMBER(ShipAi_TrafficRecord_Construct); extern "C" void k3_009E8360(x32::Cpu& c) { k3a_009E8360(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
