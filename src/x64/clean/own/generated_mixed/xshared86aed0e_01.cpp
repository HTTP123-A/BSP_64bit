// xshared86aed0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared86aed0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared86aed0e {
namespace {
// 86AED0
void NativeQwordVector_Destroy(Object_1* self) {
    if (self->field_8 < 0) exe::NativeQwordVector_Reserve(self, 0);
    while (self->field_4 > 0) --self->field_4;
    self->field_4 = 0;
    exe::free(self->field_0);
}

// 872160
void ForceEvent_CancelRequest(ConstantForceEvent* self) {
    auto* gamepadForce_1C = self->gamepadForce_1C.get();
    if (gamepadForce_1C) exe::GamepadForce_RemoveCurrentRequest(gamepadForce_1C);
    self->gamepadForce_1C.address = 0;
}

// 874740
void FixedStepCallbackRegistry_ClearSingleton_Unwind(FixedStepCallbackRegistry* self) {
    g_F878C8 = 0;
    self->field_0 = kText_A;
}

// 8748F0
void PendingRegistry_ClearPublicationAndResetBase(PendingRegistry* self) {
    g_F878CC = 0;
    self->field_0 = kText_A;
}

// 874F00
// to be polished: plain form, because: plain form asked for
void enter_874F00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    word8 = edi;
    esi = ecx;
    edi = 0;
    if (memory<u32>(esi + 8) == edi) goto at874F61;
    goto at874F10;
at874F10:
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx + 8);
    if (eax != edi) goto at874F28;
    if (memory<u32>(ecx + 0xC) != edi) goto at874F24;
    if (s32(memory<u32>(esi + 8)) > 1) goto at874F54;
at874F24:
    if (eax == edi) goto at874F30;
at874F28:
    edx = memory<u32>(ecx + 0xC);
    memory<u32>(eax + 0xC) = edx;
    goto at874F35;
at874F30:
    eax = memory<u32>(ecx + 0xC);
    memory<u32>(esi) = eax;
at874F35:
    eax = memory<u32>(ecx + 0xC);
    if (eax == edi) goto at874F44;
    edx = memory<u32>(ecx + 8);
    memory<u32>(eax + 8) = edx;
    goto at874F4A;
at874F44:
    eax = memory<u32>(ecx + 8);
    memory<u32>(esi + 4) = eax;
at874F4A:
    memory<u32>(ecx + 0xC) = edi;
    memory<u32>(ecx + 8) = edi;
    memory<u32>(esi + 8) += 0xFFFFFFFFu;
at874F54:
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx);
    wordC = 1;
    enter(c, entry - 0xC, eax, game::exe::fn::other::BSP_UnitTickElement_ClearSubList + 0x5C);
    if (memory<u32>(esi + 8) != edi) goto at874F10;
at874F61:
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

// 874FB0
Object_8* function_874FB0(StepJobWave3* self, u32 arg1) {
    auto* object = as<Object_8>(advance(self, -4));
    auto* p = !object ? nullptr : &object->field_4;
    g_F878D0 = 0;
    *p = kText_A;
    if (arg1 & 1) exe::free_BF65AC(object);
    return object;
}

// 875450
FixedStepCallbackRegistry* function_875450(FixedStepCallbackRegistry* self, u32 arg1) {
    self->field_0 = kTable_FixedStepCallbackRegistry;
    exe::CriticalSection_DestroyOwned(&self->field_4);
    g_F878C8 = 0;
    self->field_0 = kText_A;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 875850
PendingRegistry* PendingRegistry_ScalarRetire(PendingRegistry* self, u32 arg1) {
    self->field_0 = kTable_PendingRegistry;
    exe::CriticalSection_DestroyOwned(&self->field_4);
    g_F878CC = 0;
    self->field_0 = kText_A;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 875890
TickRegistration* TickRegistration_Construct(TickRegistration* self, PendingRegistry* payload, s32 group) {
    self->field_0 = kTable_UnitTickElement;
    self->field_14 = group;
    self->field_18 = 0;
    self->field_19 = 0;
    self->field_20 = 0;
    self->field_1C = 0;
    self->field_24 = 0;
    self->pendingRegistry_28.address = addressOf(payload);
    auto* get = exe::PendingRegistry_Get(payload);
    auto* child_4 = get->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    self->tickRegistration_4.address = g_E0B708.address;
    self->tickRegistration_8.address = addressOf(pointer<TickRegistration>(game::exe::var::data::data_E0B704));
    g_E0B708->tickRegistration_8.address = addressOf(self);
    g_E0B708.address = addressOf(self);
    self->field_2C = 0.0f;
    self->field_30 = -1.0f;
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
    return self;
}

// 875920
UnitTickElement* TickElement_ScalarDeletingDtor(UnitTickElement* self, u32 arg1) {
    self->field_0 = kTable_UnitTickElement;
    self->field_4->field_8.address = self->field_8.address;
    self->field_8->field_4.address = self->field_4.address;
    exe::UnitTickElement_ClearSubList(advance(self, 28));
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::NativeQwordVector_Destroy), "auto_mixed", "NativeQwordVector_Destroy", GAME_MEMBER(NativeQwordVector_Destroy)},
    {EXE_ROW(fn::mixed::ForceEvent_CancelRequest), "auto_mixed", "ForceEvent_CancelRequest", GAME_MEMBER(ForceEvent_CancelRequest)},
    {EXE_ROW(fn::mixed::FixedStepCallbackRegistry_ClearSingleton_Unwind), "auto_mixed", "FixedStepCallbackRegistry_ClearSingleton_Unwind", GAME_MEMBER(FixedStepCallbackRegistry_ClearSingleton_Unwind)},
    {EXE_ROW(fn::mixed::PendingRegistry_ClearPublicationAndResetBase), "auto_mixed", "PendingRegistry_ClearPublicationAndResetBase", GAME_MEMBER(PendingRegistry_ClearPublicationAndResetBase)},
    {s32(game::exe::fn::other::BSP_UnitTickElement_ClearSubList), "auto_mixed", "UnitTickElement_ClearSubList", enter_874F00},
    {EXE_ROW(fn::mixed::function_874FB0), "auto_mixed", "function_874FB0", GAME_MEMBER(function_874FB0)},
    {EXE_ROW(fn::mixed::function_875450), "auto_mixed", "function_875450", GAME_MEMBER(function_875450)},
    {EXE_ROW(fn::mixed::PendingRegistry_ScalarRetire), "auto_mixed", "PendingRegistry_ScalarRetire", GAME_MEMBER(PendingRegistry_ScalarRetire)},
    {EXE_ROW(fn::step::construct), "auto_mixed", "TickRegistration_Construct", GAME_MEMBER(TickRegistration_Construct)},
    {EXE_ROW(fn::mixed::TickElement_ScalarDeletingDtor), "auto_mixed", "TickElement_ScalarDeletingDtor", GAME_MEMBER(TickElement_ScalarDeletingDtor)},
};
extern "C" const x32::Fn k3a_00875890 = GAME_MEMBER(TickRegistration_Construct); extern "C" void k3_00875890(x32::Cpu& c) { k3a_00875890(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00874F00 = &::game::xshared86aed0e::enter_874F00; extern "C" void k3_00874F00(x32::Cpu& c) { k3a_00874F00(c); }   // K3 direct target (batch 6: adapter of this module)
