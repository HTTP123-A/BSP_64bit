// xscript968790e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript968790e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscript968790e {
namespace {
// 968790
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_968790(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = arg1;
    eax = memory<u32>(esi + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    word8 = edi;
    edi = ecx;
    if (zero) goto at9687A9;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at9687AE;
at9687A9:
    enter(c, entry - 8, 0xBF6713u, 0x9687AEu);  // LIBCRT_unmatched_00bf6713
at9687AE:
    esi = memory<u32>(esi + 4);
    eax = memory<u32>(esi);
    edx = memory<u32>(edi + 0xC);
    ecx = edi + 0xC;
    edi = word8;
    esi = word4;
    arg1 = eax;
    edx = memory<u32>(edx);
    { leaveTo(c, entry, edx); return; }
}

// 968810
s32 FailureSubscription_Matches(FailureSubscription* self, Object_2* object) {
    if (call<bool>(u32(*self->entity.get()), &self->entity, {object->field_4->field_0})) {
        if (call<bool>(u32(*self->failureType.get()), &self->failureType, {object->field_4->field_4})) {
            if (call<bool>(u32(*self->duration.get()), &self->duration, {object->field_4->field_8})) return 1;
        }
    }
    return 0;
}

// 96AA90
s32 EventSubscription_LoadCallback(KillSubscription* self, Object_5* reader) {
    return callVirtual<s32>(reader, 4, {0, kText_callback, 0, &self->values});
}

// 96AAD0
void Subscription_LoadMinMax(Subscription* self, s32 extra, s32 arg1, s32 arg2) {
    callVirtual(self, 1, {arg1, arg2});
    callVirtual(self, 3, {0, kText_min, 2, extra + 4, 2, -0x2FEAFD07});
    callVirtual(self, 3, {0, kText_max, 2, extra + 8, 2, 0x501502f9});
    callVirtual(self, 2);
}

// 96ACE0
bool KillSubscription_Matches(KillSubscription* self, Object_7* object) {
    const s32 result = call<s32>(u32(*self->conditions.get()), &self->conditions, {object->field_4->field_0});
    const s32 value = u8(result);
    const s32 value2 = u8(call<s32>(u32(*self->lastAttacker.get()), &self->lastAttacker, {object->field_4->field_4}));
    const s32 result2 = call<s32>(u32(*self->lastAttackerPlayerIndex.get()), &self->lastAttackerPlayerIndex, {object->field_4->field_8});
    if (u8(value) == 0 || u8(value2) == 0 || u8(result2) == 0) return false;
    s32 value_8 = self->field_8;
    if (value_8 == 0) value_8 = 0xf8a0c8;
    exe::function_4254B0(result2, kText_LuaListener_Kill_matched_s_callback_func, value_8);
    return true;
}

// 96D2B0
s32 EventSubscription_SaveCallback(KillSubscription* self, Object_9* writer) {
    Object_10 local{};
    local.field_0 = 0;
    s32 value_8 = self->field_8;
    if (value_8 == 0) value_8 = 0xf8a0c8;
    local.field_4 = value_8;
    return callVirtual<s32>(writer, 3, {0, kText_callback, local.field_0, local.field_4});
}

x32::Rep rows[] = {
    {0x968790, "auto_script", "sub_968790", enter_968790},
    {0x968810, "auto_script", "FailureSubscription_Matches", GAME_MEMBER(FailureSubscription_Matches)},
    {0x96AA90, "auto_script", "EventSubscription_LoadCallback", GAME_MEMBER(EventSubscription_LoadCallback)},
    {0x96AAD0, "auto_script", "Subscription_LoadMinMax", GAME_REGISTERS(Subscription_LoadMinMax)},
    {0x96ACE0, "auto_script", "KillSubscription_Matches", GAME_MEMBER(KillSubscription_Matches)},
    {0x96D2B0, "auto_script", "EventSubscription_SaveCallback", GAME_MEMBER(EventSubscription_SaveCallback)},
};
extern "C" const x32::Fn k3a_0096AAD0 = GAME_REGISTERS(Subscription_LoadMinMax); extern "C" void k3_0096AAD0(x32::Cpu& c) { k3a_0096AAD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
