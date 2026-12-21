// xai7b6a40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai7b6a40e_calls.h"
#include "own/weapons/director/state/orders.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai7b6a40e {
namespace {
// 7B6A40
BotTaskRocket* BotTaskRocket_Construct(BotTaskRocket* self, s32 arg1, s32 arg2) {
    exe::BotTask_ConstructBase(self, arg1, 11);
    auto* botApproachRocket = &self->field_3F8;
    exe::BotApproachRocket_Construct(botApproachRocket, arg1, arg2);
    auto* unit_3FC = self->unit_3FC.get();
    self->point = kTable_BotTaskRocket;
    botApproachRocket->field_0.address = addressOf(pointer<s32>(kTable_BotTaskRocket_));
    self->field_4D0.profileWord00 = kTable_BotTaskRocket__;
    const bool isSquadronFlightLeader = exe::Unit_IsSquadronFlightLeader(unit_3FC);
    auto* object = &self->field_4E4;
    if (!isSquadronFlightLeader) object = &self->field_520;
    self->field_310.address = addressOf(object);
    callVirtual(object, 1);
    exe::BotApproach_BindToTask(botApproachRocket, self);
    return self;
}

// 7B6CD0
s32 BotTaskRocket_CommandClass() {
    return s32(game::exe::var::ai::withValue3);
}

// 7B6CF0
s32 BotTaskRocket_GetName() {
    return kText_Rocket;
}

// 7B6EE0
void StateMachine_SetCurrentState(StateMachine* self, Object_8* object) {
    auto* child_4 = self->field_4.get();
    if (object != child_4) {
        if (child_4) callVirtual(child_4, 2);
        self->field_4.address = addressOf(object);
        callVirtual(object, 1);
    }
}

// 7B6F50
void BotTaskRocket_SetState(BotTaskRocket* self, Object_5* object) {
    auto* child_310 = self->field_310.get();
    if (object != child_310) {
        if (child_310) callVirtual(child_310, 2);
        self->field_310.address = addressOf(object);
        callVirtual(object, 1);
    }
}

// 7B6F90
s32 BotTaskRocket_StepResult(BotTaskRocket* self) {
    return ((self->field_310.get() != &self->field_674) - 1) & 2;
}

// 7B7200
s32 BotTaskRocket_IsStillValid(BotTaskRocket* self) {
    auto* child_404 = self->field_404.get();
    if (!child_404) return 2;
    auto* result = callVirtual<WeaponDirector*>(child_404, 69);
    if (result && (exe::WeaponDirector_CurrentCommand(result) == game::exe::var::ai::withValue3 || exe::WeaponDirector_CurrentCommand(result) == game::exe::var::attackMoveOrder)) {
        const s32 resolveObject = ::weapons::director::activeTarget(result).found().address;
        const s32 value_468 = self->field_468;
        if (value_468 == 0 || resolveObject == value_468) return 1;
    }
    return 0;
}

// 7B7830
Object_12* bot_task_point_result(BotTaskRocket* self, Object_12* object) {
    u32 local[3]{};
    auto* result = call<Vec3*>(u32(*self->field_3F8.field_0.get()), &self->field_3F8, {local});
    object->field_0 = result->x;
    object->field_C = 1;
    object->field_4 = result->y;
    object->field_8 = result->z;
    return object;
}

// 7B7870
void PilotBot_OpportunisticRocketSetTarget(PilotBot* self, Observer* observer, float x2, float x3, float x4) {
    if (self->field_24.observer_14.get() != observer) {
        auto* observer_14 = self->field_24.observer_14.get();
        auto* object = &self->field_24;
        if (observer_14 != observer) {
            if (observer_14) exe::Observer_UnregisterPair(observer_14, object);
            object->observer_14.address = addressOf(observer);
            if (observer) exe::Observer_RegisterPair(observer, object);
        }
    }
    self->field_18 = x2;
    self->field_1C = x3;
    self->field_20 = x4;
    if (!observer) {
        self->field_3C = 0;
        return;
    }
    self->field_3C = u8(callVirtual<s32>(observer, 23, {15}));
}

// 7B7BA0
void BotTaskRocket_Stop(BotTaskRocket* self) {
    auto* child_310 = self->field_310.get();
    if (child_310) callVirtual(child_310, 2);
    const float global_F87574 = g_F87574;
    const float global_F87578 = g_F87578;
    const float global_F8757C = g_F8757C;
    if (self->field_3B0.observer_14) {
        auto* observer_14 = self->field_3B0.observer_14.get();
        auto* object = &self->field_3B0;
        if (observer_14) {
            exe::Observer_UnregisterPair(observer_14, object);
            object->observer_14.address = 0;
        }
    }
    self->field_3A4 = global_F87574;
    self->field_3A8 = global_F87578;
    self->field_3AC = global_F8757C;
    self->field_3C8 = 0;
}

// 7B7E70
LegacySboString* BotTask_BuildDebugString(LegacySboString* legacySboString, s32 arg2, s32 arg3) {
    LegacySboString legacySboString2{};
    legacySboString2.field_18 = 15u;
    legacySboString2.field_14 = 0;
    legacySboString2.field_4 = 0;
    exe::LegacySboString_AssignSubstring(&legacySboString2, arg2, 0, -1);
    const s32 appendPtrCount = exe::STL_String_AppendPtrCount(&legacySboString2, arg3, s32(std::strlen(as<char>(pointer<void>(arg3)))));
    legacySboString->field_18 = 15u;
    legacySboString->field_14 = 0;
    legacySboString->field_4 = 0;
    exe::LegacySboString_AssignSubstring(legacySboString, appendPtrCount, 0, -1);
    if (legacySboString2.field_18 >= 16u) exe::free(at<s32>(&legacySboString2, 4));
    return legacySboString;
}

// 7B7F20
LegacySboString* BotTaskRocket_DebugName(BotTaskRocket* self, LegacySboString* legacySboString) {
    Object_16 local{};
    const s32 describeAvoidFlags = exe::BotTask_DescribeAvoidFlags(self, &local);
    exe::BotTask_BuildDebugString(legacySboString, describeAvoidFlags, exe::BotStateRegistry_NameOrUndefined(&self->field_4D0, self->field_310));
    if (local.field_18 >= 16u) exe::free(local.field_4);
    return legacySboString;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_BotTaskRocket_Construct), "auto_ai", "BotTaskRocket_Construct", GAME_MEMBER(BotTaskRocket_Construct)},
    {EXE_ROW(fn::ai::BotTaskRocket_CommandClass), "auto_ai", "BotTaskRocket_CommandClass", GAME_STDCALL(BotTaskRocket_CommandClass)},
    {EXE_ROW(fn::ai::BotTaskRocket_GetName), "auto_ai", "BotTaskRocket_GetName", GAME_STDCALL(BotTaskRocket_GetName)},
    {EXE_ROW(fn::stateMachine::setCurrentState), "auto_ai", "StateMachine_SetCurrentState", GAME_MEMBER(StateMachine_SetCurrentState)},
    {EXE_ROW(fn::ai::BotTaskRocket_SetState), "auto_ai", "BotTaskRocket_SetState", GAME_MEMBER(BotTaskRocket_SetState)},
    {EXE_ROW(fn::ai::BotTaskRocket_StepResult), "auto_ai", "BotTaskRocket_StepResult", GAME_MEMBER(BotTaskRocket_StepResult)},
    {EXE_ROW(fn::ai::BotTaskRocket_IsStillValid), "auto_ai", "BotTaskRocket_IsStillValid", GAME_MEMBER(BotTaskRocket_IsStillValid)},
    {EXE_ROW(fn::ai::bot_task_point_result), "auto_ai", "bot_task_point_result", GAME_MEMBER(bot_task_point_result)},
    {EXE_ROW(fn::weapons::BSP_PilotBot_OpportunisticRocketSetTarget), "auto_ai", "PilotBot_OpportunisticRocketSetTarget", GAME_MEMBER(PilotBot_OpportunisticRocketSetTarget)},
    {EXE_ROW(fn::ai::BotTaskRocket_Stop), "auto_ai", "BotTaskRocket_Stop", GAME_MEMBER(BotTaskRocket_Stop)},
    {EXE_ROW(fn::ai::BSP_BotTask_BuildDebugString), "auto_ai", "BotTask_BuildDebugString", GAME_CDECL(BotTask_BuildDebugString)},
    {EXE_ROW(fn::ai::BotTaskRocket_DebugName), "auto_ai", "BotTaskRocket_DebugName", GAME_MEMBER(BotTaskRocket_DebugName)},
};
extern "C" const x32::Fn k3a_007B7E70 = GAME_CDECL(BotTask_BuildDebugString); extern "C" void k3_007B7E70(x32::Cpu& c) { k3a_007B7E70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B6A40 = GAME_MEMBER(BotTaskRocket_Construct); extern "C" void k3_007B6A40(x32::Cpu& c) { k3a_007B6A40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B6EE0 = GAME_MEMBER(StateMachine_SetCurrentState); extern "C" void k3_007B6EE0(x32::Cpu& c) { k3a_007B6EE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B7870 = GAME_MEMBER(PilotBot_OpportunisticRocketSetTarget); extern "C" void k3_007B7870(x32::Cpu& c) { k3a_007B7870(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
