// xai9df760_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9df760_calls.h"
#include "../auto/plain_support.h"

namespace game::xai9df760 {
namespace {
// 9DF760
Vt00D056D0* function_9DF760(Vt00D056D0* self, u32 arg1) {
    self->field_0 = kTable_Vt00D056D0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9DF780
ShipAi* function_9DF780(ShipAi* self, u32 arg1) {
    self->turnBudget08 = kTable_Vt00D056D0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9DF7A0
ShipAi* function_9DF7A0(ShipAi* self, u32 arg1) {
    self->turnBudget08 = kTable_Vt00D056D0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9DF7C0
ShipAi* function_9DF7C0(ShipAi* self, u32 arg1) {
    self->turnBudget08 = kTable_Vt00D056D0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9DF7E0
ShipAi* function_9DF7E0(ShipAi* self, u32 arg1) {
    self->turnBudget08 = kTable_Vt00D056D0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9DFC30
bool function_9DFC30(u32) {
    return false;
}

// 9DFC40
TickSubnodeOwner* function_9DFC40(ShipAiGunBot* self, u32 arg1) {
    auto* tickSubnodeOwner = as<TickSubnodeOwner>(advance(self, -28));
    exe::TickSubnodeOwner_DestructBase(tickSubnodeOwner);
    if (arg1 & 1) exe::free(tickSubnodeOwner);
    return tickSubnodeOwner;
}

// 9DFC70
NamedObject* CG_scalar_deleting_dtor(NamedObject* self, u32 arg1) {
    self->field_0 = kTable_RobotConfig;
    const s32 value_8 = self->field_8;
    if (value_8 != 0) {
        exe::free_BF6989(value_8);
        self->field_8 = 0;
    }
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9DFF40
void ShipAi_SetHeadingAndDropPath(ShipAi* self, float x1) {
    auto* shipAi = advance(self, 8);
    if (shipAi->field_1C4 != 1) {
        shipAi->field_368 = 0.0f;
        shipAi->field_360 = 0.0f;
        shipAi->field_1C4 = 1;
    }
    exe::ShipAi_ClearPathPlan(shipAi);
    auto* math = &shipAi->field_1D8;
    math->field_0 = x1;
    exe::Math_WrapAngleInPlace_Provisional(math);
    shipAi->field_1CC = 0;
}

// 9E2D10
void ObserverRef_OnObservedReleased_9E2D10(ShipAi* self, Object_7* object) {
    auto* result = callVirtual<Observer*>(object, 1);
    if (result == self->deadline158.get()) {
        self->deadline158.address = 0;
        exe::Observer_UnregisterPair(result, self);
    }
}

// 9E2DC0
void ObserverRef_OnObservedReleased_9E2DC0(ShipAiSubAttack* self, Object_10* object) {
    auto* result = callVirtual<Observer*>(object, 1);
    if (result == self->fire.get()) {
        self->fire.address = 0;
        exe::Observer_UnregisterPair(result, self);
    }
}

// 9E4910
bool function_9E4910() {
    return true;
}

// 9E49F0
s32 ShipAiState218F0_Command() {
    return s32(game::exe::var::attackMoveOrder);
}

// 9E4CA0
s32 ShipAiState21920_Command() {
    return s32(game::exe::var::attackMoveOrder);
}

// 9E50C0
void function_9E50C0() {

}

// 9E50D0
s32 ShipAiState2195C_Command() {
    return s32(game::exe::var::attackMoveOrder);
}

// 9E6060
s32 ShipAiState21994_Command() {
    return s32(game::exe::var::attackMoveOrder);
}

// 9E7F60
Object_11* STL_List_BuyNode(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_11>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 9E8540
s32 ShipAi_AttackMoveCommandObject() {
    return s32(game::exe::var::attackMoveOrder);
}

// 9F3F00
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_9F3F00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::weapons::BSP_ShipAiGunBot_DestructBody, game::exe::fn::shared::fn_9F3F00 + 0x8);  // ShipAiGunBot_DestructBody
    if ((part<u8>(arg1, 0) & 1) == 0) goto at9F3F18;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_9F3F00 + 0x15);  // _free
at9F3F18:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 9F5DA0
void WeaponDirector_AutoTargetTick(WeaponDirectorAutoTarget* self, float x1) {
    const float x_38 = self->field_38;
    if (!(x1 >= x_38)) {
        self->field_38 = x_38 - x1;
        return;
    }
    self->field_38 = x_38 + self->state - x1;
    if (exe::Unit_IsFormationFollower(self->unit_8)) {
        const s32 order = self->weaponDirector_C->order;
        if (order != 0 && order != game::exe::var::data::data_E08F60) exe::UnitGroup_ReleaseMember(self->unit_8, 0);
        return;
    }
    if (self->unit_8->cannotLaunch != 0) return;
    const bool autoTargetEnabled = exe::WeaponDirector_AutoTargetEnabled(self);
    auto* weaponDirector_C = self->weaponDirector_C.get();
    if (!autoTargetEnabled) {
        if (weaponDirector_C->stance == 2) exe::WeaponDirector_RaiseOverrideStage(weaponDirector_C, 2);
        return;
    }
    const s32 result = callVirtual<s32>(weaponDirector_C, 11 /* GetFireTarget */);
    struct { CommandTarget part; u8 rest[20]; } commandTarget_{};
    CommandTarget& commandTarget = commandTarget_.part;
    s32 value_28{};
    if (result != 0 && self->weaponDirector_C->field_23C != 0 && exe::WeaponDirector_CommandAcceptsTarget(game::exe::var::attackMoveOrder, exe::CommandTarget_FromEntity(&commandTarget, result, 0))) {
        value_28 = result;
    }
    else {
        if (self->weaponDirector_C->stance != 2) self->field_3C = 3.4028235e+38f;
        exe::AutoTarget_ScanPartyList(&self->field_10);
        value_28 = self->field_28;
        if (value_28 == 0) return;
        const float x_2C = self->field_2C;
        if (!exe::AutoTarget_SwitchAllowed(x_2C, self->field_3C)) return;
        self->field_3C = x_2C;
    }
    if (value_28 != exe::CommandTarget_ResolveObject(&self->weaponDirector_C->guard) && exe::WeaponDirector_AcceptsNewTarget(self->weaponDirector_C)) {
        if (self->field_30 != 0) {
            const s32 fromEntity = exe::CommandTarget_FromEntity(&commandTarget, value_28, 0);
            exe::WeaponDirector_SendOverrideCommand(self->weaponDirector_C, game::exe::var::attackMoveOrder, fromEntity);
        }
        if ((result == value_28 || callVirtual<s32>(self->weaponDirector_C.get(), 11 /* GetFireTarget */) != 0) && self->weaponDirector_C->field_23C != 0) {
            return;
        }
        exe::WeaponDirector_SetFireTarget(self->weaponDirector_C, value_28, 0);
    }
}

// 9F6C10
bool SquadronFilter_Enabled() {
    return true;
}

// 9F7070
bool SquadronFilter_Disabled() {
    return false;
}

// 9F7080
float function_9F7080(u32) {
    return 0.0f;
}

// 9F7090
bool AutoTargetFilterHold_Slot4False() {
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::function_9DF760), "lanec_ai", "function_9DF760", GAME_MEMBER(function_9DF760)},
    {EXE_ROW(fn::ai::function_9DF780), "lanec_ai", "function_9DF780", GAME_MEMBER(function_9DF780)},
    {EXE_ROW(fn::ai::function_9DF7A0), "lanec_ai", "function_9DF7A0", GAME_MEMBER(function_9DF7A0)},
    {EXE_ROW(fn::ai::function_9DF7C0), "lanec_ai", "function_9DF7C0", GAME_MEMBER(function_9DF7C0)},
    {EXE_ROW(fn::ai::function_9DF7E0), "lanec_ai", "function_9DF7E0", GAME_MEMBER(function_9DF7E0)},
    {EXE_ROW(fn::ai::function_9DFC30), "lanec_ai", "function_9DFC30", GAME_STDCALL(function_9DFC30)},
    {EXE_ROW(fn::ai::function_9DFC40), "lanec_ai", "function_9DFC40", GAME_MEMBER(function_9DFC40)},
    {EXE_ROW(fn::ai::CG_scalar_deleting_dtor_9DFC70), "lanec_ai", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {EXE_ROW(fn::shipAi::setHeadingAndDropPath), "lanec_ai", "ShipAi_SetHeadingAndDropPath", GAME_MEMBER(ShipAi_SetHeadingAndDropPath)},
    {EXE_ROW(fn::ai::ObserverRef_OnObservedReleased_9E2D10), "lanec_ai", "ObserverRef_OnObservedReleased_9E2D10", GAME_MEMBER(ObserverRef_OnObservedReleased_9E2D10)},
    {EXE_ROW(fn::ai::ObserverRef_OnObservedReleased_9E2DC0), "lanec_ai", "ObserverRef_OnObservedReleased_9E2DC0", GAME_MEMBER(ObserverRef_OnObservedReleased_9E2DC0)},
    {EXE_ROW(fn::ai::function_9E4910), "lanec_ai", "function_9E4910", GAME_STDCALL(function_9E4910)},
    {EXE_ROW(fn::ai::ShipAiState218F0_Command), "lanec_ai", "ShipAiState218F0_Command", GAME_STDCALL(ShipAiState218F0_Command)},
    {EXE_ROW(fn::ai::ShipAiState21920_Command), "lanec_ai", "ShipAiState21920_Command", GAME_STDCALL(ShipAiState21920_Command)},
    {EXE_ROW(fn::ai::function_9E50C0), "lanec_ai", "function_9E50C0", GAME_STDCALL(function_9E50C0)},
    {EXE_ROW(fn::ai::ShipAiState2195C_Command), "lanec_ai", "ShipAiState2195C_Command", GAME_STDCALL(ShipAiState2195C_Command)},
    {EXE_ROW(fn::ai::ShipAiState21994_Command), "lanec_ai", "ShipAiState21994_Command", GAME_STDCALL(ShipAiState21994_Command)},
    {EXE_ROW(fn::ai::STL_List_BuyNode), "lanec_ai", "STL_List_BuyNode", GAME_STDCALL(STL_List_BuyNode)},
    {EXE_ROW(fn::ai::ShipAi_AttackMoveCommandObject), "lanec_ai", "ShipAi_AttackMoveCommandObject", GAME_STDCALL(ShipAi_AttackMoveCommandObject)},
    {s32(game::exe::fn::shared::fn_9F3F00), "lanec_ai", "sub_9F3F00", enter_9F3F00},
    {EXE_ROW(fn::ai::WeaponDirector_AutoTargetTick), "lanec_ai", "WeaponDirector_AutoTargetTick", GAME_MEMBER(WeaponDirector_AutoTargetTick)},
    {EXE_ROW(fn::ai::SquadronFilter_Enabled), "lanec_ai", "SquadronFilter_Enabled", GAME_STDCALL(SquadronFilter_Enabled)},
    {EXE_ROW(fn::ai::SquadronFilter_Disabled), "lanec_ai", "SquadronFilter_Disabled", GAME_STDCALL(SquadronFilter_Disabled)},
    {EXE_ROW(fn::ai::function_9F7080), "lanec_ai", "function_9F7080", GAME_STDCALL(function_9F7080)},
    {EXE_ROW(fn::ai::AutoTargetFilterHold_Slot4False), "lanec_ai", "AutoTargetFilterHold_Slot4False", GAME_STDCALL(AutoTargetFilterHold_Slot4False)},
};
const bool installed = install(rows);
}  // namespace
}
