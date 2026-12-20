// xweapons429b00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xweapons429b00e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons429b00e {
namespace {
// 429B00
void VoiceDataPayload_WriteBits(VoiceDataPayload* self, Object_2* payload) {
    Object_3 local2{};
    local2.field_0.address = addressOf(payload);
    auto* child_0 = local2.field_0.get();
    auto* child_02 = child_0->field_0.get();
    Object_3 local{};
    local.field_4 = child_0->field_4;
    local.field_0.address = addressOf(child_02);
    exe::BitCursor_WriteBits(self, &local, 64);
    const s32 value_C = child_0->field_C;
    s32 value{};
    if (value_C == 0) {
        value = 0;
    }
    else {
        const s32 value2 = (child_0->field_10 - value_C) / 10;
        value = u8(value2);
    }
    part<u8>(local2.field_0, 0) = u8(value);
    exe::BitCursor_WriteBits(self, &local2, 8);
    if (u8(value) != 0) {
        s32 value3 = u8(value);
        s32 value4 = 0;
        s32 value5 = 0;
        for (;;) {
            checked::checkIndex<10>(advance(child_0, 8), value4);
            exe::BitCursor_WriteBits(self, child_0->field_C + value5, 80);
            ++value4;
            value5 += 10;
            const s32 value6 = value3 - 1;
            if (value3 == 1) break;
            value3 = value6;
        }
    }
}

// 429E50
Object_5* function_429E50(Object_4* self, Object_5* object, Object_4* object2, s32 arg3, Object_4* object3, s32 arg5) {
    checked::checkIteratorOwner(addressOf(object2), addressOf(object3));
    if (arg3 != arg5) self->field_8 = exe::STL_Pod10Range_Copy(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0.address = addressOf(object2);
    return object;
}

// 429EB0
s32 function_429EB0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_Pod10Range_UninitializedFillN(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 10;
}

// 42A380
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_42A380(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    word4 = ebx;
    word8 = ebp;
    wordC = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    word10 = edi;
    if (!zero) goto at42A391;
    eax = 0;
    goto at42A3A7;
at42A391:
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at42A3A7:
    ebx = arg1;
    if (eax >= ebx) goto at42A3F1;
    if (ecx != 0) goto at42A3B7;
    edi = 0;
    goto at42A3CD;
at42A3B7:
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    edi = edx;
    edi = edi >> 31;
    edi += edx;
at42A3CD:
    ebp = memory<u32>(esi + 8);
    if (ecx <= ebp) goto at42A3D9;
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::fn_42A380 + 0x59);  // LIBCRT_unmatched_00bf6713
at42A3D9:
    eax = entry + 8;
    word14 = eax;
    ebx -= edi;
    word18 = ebx;
    word1C = ebp;
    word20 = esi;
    ecx = esi;
    enter(c, entry - 0x20, game::exe::fn::other::STL_Pod10Vector_InsertN_0042A0E0, game::exe::fn::weapons::fn_42A380 + 0x6A);  // STL_Pod10Vector_InsertN_0042A0E0
    edi = word10;
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 0x14; return;
at42A3F1:
    if (ecx == 0) goto at42A451;
    edi = memory<u32>(esi + 8);
    edx = edi;
    edx -= ecx;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx >= eax) goto at42A451;
    if (ecx <= edi) goto at42A41A;
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::fn_42A380 + 0x9A);  // LIBCRT_unmatched_00bf6713
at42A41A:
    ebp = memory<u32>(esi + 4);
    if (ebp <= memory<u32>(esi + 8)) goto at42A427;
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::fn_42A380 + 0xA7);  // LIBCRT_unmatched_00bf6713
at42A427:
    ecx = ebx + ebx * 4;
    ebx = ebp + ecx * 2;
    { const u32 left = ebx, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    arg3 = ebp;
    if (!carry && !zero) goto at42A43C;
    if (ebx >= memory<u32>(esi + 4)) goto at42A441;
at42A43C:
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::fn_42A380 + 0xC1);  // LIBCRT_unmatched_00bf6713
at42A441:
    word14 = edi;
    word18 = esi;
    word1C = ebx;
    word20 = esi;
    edx = entry + 8;
    word24 = edx;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::weapons::fn_429E50, game::exe::fn::weapons::fn_42A380 + 0xD1);
at42A451:
    edi = word10;
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 0x14; return;
}

// 42A380 typed name kept for callers in this unit
Object_5* function_42A380(Object_4* self, u32 arg1, Object_4* object, s32 arg3, s32 arg4) { return callVia<Object_5*>(enter_42A380, ::game::exe::fn::weapons::fn_42A380, self, {arg1, object, arg3, arg4}); }   // lane F 17.12: forwards to the plain form at 42A380 (direct), one path; typed text in tools/_retired/laneF_gen

// 42A480
void VoiceDataPayload_ReadBits(VoiceDataPayload* self, Object_6* payload) {
    Object_7 local2{};
    local2.field_0.address = addressOf(payload);
    Object_7 local{};
    exe::BitCursor_ReadBits(self, &local, 64);
    auto* child_0 = local2.field_0.get();
    const s32 value_4 = local.field_4;
    child_0->field_0.address = local.field_0.address;
    child_0->field_4 = value_4;
    part<u8>(local2.field_0, 0) = 0;
    exe::BitCursor_ReadBits(self, &local2, 8);
    const s32 value = part<u8>(local2.field_0, 0);
    u32 value2 = u8(value);
    auto* object = &child_0->field_8;
    exe::function_42A380(object, value2, 0, 0, 0);
    if (u8(value) != 0) {
        s32 value3 = 0;
        s32 value4 = 0;
        for (;;) {
            exe::BitCursor_ReadBits(self, &local, 80);
            checked::checkIndex<10>(object, value3);
            const s32 value_43 = local.field_4;
            Object_8* object2 = pointer<Object_8>(object->field_4 + value4);
            object2->field_0.address = local.field_0.address;
            const s32 value_8 = local.field_8;
            ++value3;
            value4 += 10;
            const u32 value5 = value2 - 1;
            object2->field_4 = value_43;
            object2->field_8 = u16(value_8);
            if (value2 == 1u) break;
            value2 = value5;
        }
    }
}

// 42ECA0
ObserverRef* ObserverRef_Set(ObserverRef* self, Observer* object) {
    auto* observer_14 = self->observer_14.get();
    if (observer_14 != object) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, self);
        self->observer_14.address = addressOf(object);
        if (object) exe::Observer_RegisterPair(object, self);
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_VoiceDataPayload_WriteBits), "auto_weapons", "VoiceDataPayload_WriteBits", GAME_MEMBER(VoiceDataPayload_WriteBits)},
    {EXE_ROW(fn::weapons::fn_429E50), "auto_weapons", "function_429E50", GAME_MEMBER(function_429E50)},
    {EXE_ROW(fn::weapons::fn_429EB0), "auto_weapons", "function_429EB0", GAME_MEMBER(function_429EB0)},
    {EXE_ROW(fn::weapons::fn_42A380), "auto_weapons", "function_42A380", enter_42A380},
    {EXE_ROW(fn::weapons::BSP_VoiceDataPayload_ReadBits), "auto_weapons", "VoiceDataPayload_ReadBits", GAME_MEMBER(VoiceDataPayload_ReadBits)},
    {EXE_ROW(fn::other::BSP_ObserverRef_Set_0042ECA0), "auto_weapons", "ObserverRef_Set", GAME_MEMBER(ObserverRef_Set)},
};
extern "C" const x32::Fn k3a_00429B00 = GAME_MEMBER(VoiceDataPayload_WriteBits); extern "C" void k3_00429B00(x32::Cpu& c) { k3a_00429B00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429E50 = GAME_MEMBER(function_429E50); extern "C" void k3_00429E50(x32::Cpu& c) { k3a_00429E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429EB0 = GAME_MEMBER(function_429EB0); extern "C" void k3_00429EB0(x32::Cpu& c) { k3a_00429EB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042A380 = enter_42A380; extern "C" void k3_0042A380(x32::Cpu& c) { k3a_0042A380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042A480 = GAME_MEMBER(VoiceDataPayload_ReadBits); extern "C" void k3_0042A480(x32::Cpu& c) { k3a_0042A480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042ECA0 = GAME_MEMBER(ObserverRef_Set); extern "C" void k3_0042ECA0(x32::Cpu& c) { k3a_0042ECA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
