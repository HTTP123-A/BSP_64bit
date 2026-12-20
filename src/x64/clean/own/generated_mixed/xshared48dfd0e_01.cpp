// xshared48dfd0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xshared48dfd0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared48dfd0e {
namespace {
// 48DFD0
void Unknown_VtCE66E0_Destruct(Unknown* self) {
    self->vtable = kTable_Unknown;
    for (s32 i = 0; i < self->field_4C; ++i) {
        auto* object = self->field_48.data.get()[i].get();
        if (object) callVirtual(object, 0, {1});
    }
    exe::LandingTroop_KillAllMemberEntities(self);
    exe::destroyArray(&self->field_B4, 12, 3, kFunction_thunk_STL_List_Tidy);
    auto* podPointerArray = &self->field_48;
    exe::PodPointerArray_Resize(podPointerArray, 0);
    exe::free(podPointerArray->data);
    exe::ListNode_Destruct(self);
}

// 48E0A0
void NamedBuffer_Clear(NamedBuffer* self) {
    self->field_0 = 0;
    const s32 value_8 = self->field_8;
    if (value_8 != 0) exe::free_BF65AC(value_8);
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
}

// 48E960
s32 EnumTable_ReadWord(EnumTable* self, s32 arg1) {
    s32 local{};
    local = arg1;
    String string{};
    exe::NativeString_Assign(&string, local);
    auto* node = exe::EnumTable_FindNode(advance(self, 4), &string, &local);
    const s32 value_8 = node->field_8;
    string.destroy();
    return value_8;
}

// 48F930
Object_9* function_48F930(Object_8* self, Object_9* object, s32 arg2) {
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(value_8, at<u32>(self, 12));
    Object_10 local{};
    local.field_4 = value_8;
    local.field_8 = 0;
    checked::checkIterator(addressOf(self) != 0);
    local.field_0.address = addressOf(self);
    u32 local2[3]{};
    auto* copyAdvance = exe::STL_CheckedBitIterator_CopyAdvance(&local, local2, arg2);
    const bool validOwner = copyAdvance->field_0 != 0;
    const s32 value_4 = copyAdvance->field_4;
    const s32 value_82 = copyAdvance->field_8;
    object->field_0 = 0;
    object->field_4 = value_4;
    object->field_8 = value_82;
    checked::checkIterator(validOwner);
    object->field_0 = copyAdvance->field_0;
    return object;
}

// 4946E0
s32 function_4946E0(s32 arg1, s32 arg2, s32 arg3, Object_12* object, s32 arg5, s32 arg6, s32* to) {
    Object_14 local2{};
    local2.field_0.address = 0;
    local2.field_4 = arg5;
    local2.field_8 = arg6;
    checked::checkIterator(addressOf(object) != 0);
    local2.field_0.address = addressOf(object);
    Object_13 local{};
    local.field_0 = 0;
    local.field_4 = arg2;
    local.field_8 = arg3;
    checked::checkIterator(arg1 != 0);
    local.field_0 = arg1;
    return exe::function_4913B0(local.field_0, local.field_4, local.field_8, local2.field_0, local2.field_4, local2.field_8, to);
}

// 494770
void function_494770(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    Object_18& local4 = argumentObject<Object_18>(2);
    Object_19& local5 = argumentObject<Object_19>(8);
    const s32 value_14 = local4.field_14;
    const s32 value_10 = local4.field_10;
    const s32 value = (value_10 - local4.field_4 >> 2) * 32 - local4.field_8 + value_14;
    exe::STL_CheckedBitIterator_CopyAdvance(&local5, arg1, value);
    const s32 value_0 = local5.field_0;
    Object_17 local3{};
    local3.field_0 = 0;
    local3.field_4 = local5.field_4;
    local3.field_8 = local5.field_8;
    checked::checkIterator(value_0 != 0);
    local3.field_0 = value_0;
    Object_16 local2{};
    local2.field_4 = value_10;
    const s32 value_C = local4.field_C;
    local2.field_0 = 0;
    local2.field_8 = value_14;
    checked::checkIterator(value_C != 0);
    local2.field_0 = value_C;
    const s32 value_02 = local4.field_0;
    Object_15 local{};
    local.field_0 = 0;
    local.field_4 = local4.field_4;
    local.field_8 = local4.field_8;
    checked::checkIterator(value_02 != 0);
    local.field_0 = value_02;
    const s32 value_03 = local3.field_0;
    const s32 value_4 = local3.field_4;
    const s32 value_8 = local3.field_8;
    exe::STL_BitVector_CopyRange(&local4, local.field_0, local.field_4, local.field_8, local2.field_0, local2.field_4, local2.field_8, value_03, value_4, value_8);
}

// 499030
void* function_499030(Object_25* self, s32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const s32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_26 part; u8 rest[4]; } local_{};
    Object_26& local = local_.part;
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local.field_0 = *to;
        local.field_4 = 0.0f;
        auto* insertHint = exe::STL_Tree_InsertHint(self, &local.field_8, self, child_4, &local);
        self = insertHint->field_0.get();
        child_4 = insertHint->field_4.get();
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// 499AC0
s32 function_499AC0(Object_12* self, Object_12* object, s32 arg2, s32 arg3, u32 arg4) {
    Object_32& local5 = argumentObject<Object_32>(1);
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(value_8, at<u32>(self, 12));
    void* p = &self->field_4;
    checked::checkIterator(addressOf(self) != 0);
    const u32 value_C = local5.field_C;
    const s32 value = (local5.field_4 - value_8 >> 2) * 32 + local5.field_8;
    if (value_C == 0u) return value;
    const u32 value_0 = self->field_0;
    if (u32(-1 - s32(value_0)) < value_C) exe::function_490CE0();
    exe::function_494220(p, value_0 + value_C + 31 >> 5, 0);
    if (self->field_0 == 0u) {
        self->field_0 = value_C;
        return value;
    }
    exe::STL_CheckedBitVector_End(self, &local5);
    self->field_0 += value_C;
    Object_31 local3{};
    exe::STL_CheckedBitVector_End(self, &local3);
    Object_30 local2{};
    exe::function_488B80(&local2, &local5);
    Object_29 local{};
    u32 local4[3]{};
    exe::STL_CheckedBitIterator_CopyAdvance(exe::function_48D100(self, local4), &local, value);
    const s32 value_02 = local3.field_0;
    const s32 value_4 = local3.field_4;
    const s32 value_82 = local3.field_8;
    exe::function_496720(&local5, local.field_0, local.field_4, local.field_8, local2.field_0, local2.field_4, local2.field_8, value_02, value_4, value_82);
    return value;
}

// 49CC50
s32 function_49CC50(Object_12* self, Object_12* object, s32 arg2, s32 arg3, u32 arg4, s32 arg5) {
    Object_36& local4 = argumentObject<Object_36>(1);
    s32 local5{};
    local5 = arg5;
    auto* child_0 = local4.field_0.get();
    const u32 value_C = local4.field_C;
    Object_34 local2{};
    local2.field_0.address = 0;
    local2.field_4 = local4.field_4;
    local2.field_8 = local4.field_8;
    checked::checkIterator(addressOf(child_0) != 0);
    local2.field_0.address = addressOf(child_0);
    const s32 result = exe::function_499AC0(self, local2.field_0, local2.field_4, local2.field_8, value_C);
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(value_8, at<u32>(self, 12));
    local4.field_4 = value_8;
    local4.field_8 = 0;
    checked::checkIterator(addressOf(self) != 0);
    const s32 value_82 = self->field_8;
    local4.field_0.address = addressOf(self);
    checked::checkIteratorRange(value_82, at<u32>(self, 12));
    Object_35 local3{};
    local3.field_4 = value_82;
    local3.field_8 = 0;
    checked::checkIterator(addressOf(self) != 0);
    local3.field_0.address = addressOf(self);
    exe::STL_CheckedBitIterator_CopyAdvance(&local4, &local2, result + s32(value_C));
    Object_33 local{};
    exe::STL_CheckedBitIterator_CopyAdvance(&local3, &local, result);
    return exe::function_4946E0(local.field_0, local.field_4, local.field_8, local2.field_0, local2.field_4, local2.field_8, &local5);
}

// 49E150
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_49E150(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ebx;
    word8 = ebp;
    wordC = esi;
    ebx = ecx;
    word10 = edi;
    edi = memory<u32>(ebx + 8);
    if (edi <= memory<u32>(ebx + 0xC)) goto at49E163;
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_49E150 + 0x13);  // LIBCRT_unmatched_00bf6713
at49E163:
    if (ebx != 0) goto at49E16C;
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_49E150 + 0x1C);  // LIBCRT_unmatched_00bf6713
at49E16C:
    eax = arg3;
    edx = arg5;
    ecx = arg4;
    ebp = arg2;
    esi = eax;
    esi -= edi;
    word14 = edx;
    esi = u32(s32(esi) >> 2);
    word18 = 1;
    esi = esi << 5;
    edi = (entry - 0x24);
    esi += ecx;
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u32>(edi) = 0;
    memory<u32>(edi + 4) = eax;
    memory<u32>(edi + 8) = ecx;
    if (!zero) goto at49E1A5;
    enter(c, entry - 0x24, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_49E150 + 0x55);  // LIBCRT_unmatched_00bf6713
at49E1A5:
    ecx = ebx;
    memory<u32>(edi) = ebp;
    enter(c, entry - 0x24, game::exe::fn::shared::fn_49CC50, game::exe::fn::shared::fn_49E150 + 0x5E);
    edi = memory<u32>(ebx + 8);
    if (edi <= memory<u32>(ebx + 0xC)) goto at49E1BB;
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_49E150 + 0x6B);  // LIBCRT_unmatched_00bf6713
at49E1BB:
    { const u32 result = u32(ebx); zero = result == 0; }
    arg3 = edi;
    arg4 = 0;
    if (!zero) goto at49E1D0;
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_49E150 + 0x80);  // LIBCRT_unmatched_00bf6713
at49E1D0:
    word14 = esi;
    esi = arg1;
    word18 = esi;
    ecx = entry + 8;
    arg2 = ebx;
    enter(c, entry - 0x18, game::exe::fn::other::STL_CheckedBitIterator_CopyAdvance_0048F2E0, game::exe::fn::shared::fn_49E150 + 0x93);  // STL_CheckedBitIterator_CopyAdvance_0048F2E0
    edi = word10;
    eax = esi;
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 0x18; return;
}

// 4A02E0
void SoldierType_Destruct(SoldierType* self) {
    const s32 value_4 = self->field_6C.field_4;
    auto* object = &self->field_6C;
    if (value_4 != 0) {
        exe::STL_NativeStringRange_Destroy(value_4, object->field_8, object, self);
        exe::free_BF65AC(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    const s32 value_42 = self->field_5C.field_4;
    auto* object2 = &self->field_5C;
    if (value_42 != 0) {
        exe::STL_NativeStringRange_Destroy(value_42, object2->field_8, object2, self);
        exe::free_BF65AC(object2->field_4);
    }
    object2->field_4 = 0;
    object2->field_8 = 0;
    object2->field_C = 0;
    const s32 value_43 = self->field_4C.field_4;
    auto* object3 = &self->field_4C;
    if (value_43 != 0) {
        exe::STL_NativeStringRange_Destroy(value_43, object3->field_8, object3, self);
        exe::free_BF65AC(object3->field_4);
    }
    object3->field_4 = 0;
    object3->field_8 = 0;
    object3->field_C = 0;
    const s32 value_44 = self->field_3C.field_4;
    auto* object4 = &self->field_3C;
    if (value_44 != 0) {
        exe::STL_NativeStringRange_Destroy(value_44, object4->field_8, object4, self);
        exe::free_BF65AC(object4->field_4);
    }
    object4->field_4 = 0;
    object4->field_8 = 0;
    object4->field_C = 0;
    exe::TrafficPathSet_Destruct(self, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::Unknown_VtCE66E0_Destruct), "auto_mixed", "Unknown_VtCE66E0_Destruct", GAME_MEMBER(Unknown_VtCE66E0_Destruct)},
    {EXE_ROW(fn::other::BSP_NamedBuffer_Clear), "auto_mixed", "NamedBuffer_Clear", GAME_MEMBER(NamedBuffer_Clear)},
    {EXE_ROW(fn::other::BSP_EnumTable_ReadWord), "auto_mixed", "EnumTable_ReadWord", GAME_MEMBER(EnumTable_ReadWord)},
    {EXE_ROW(fn::shared::fn_48F930), "auto_mixed", "function_48F930", GAME_MEMBER(function_48F930)},
    {EXE_ROW(fn::shared::fn_4946E0), "auto_mixed", "function_4946E0", GAME_CDECL(function_4946E0)},
    {EXE_ROW(fn::shared::fn_494770), "auto_mixed", "function_494770", GAME_CDECL(function_494770)},
    {EXE_ROW(fn::shared::fn_499030), "auto_mixed", "function_499030", GAME_MEMBER(function_499030)},
    {EXE_ROW(fn::shared::fn_499AC0), "auto_mixed", "function_499AC0", GAME_MEMBER(function_499AC0)},
    {EXE_ROW(fn::shared::fn_49CC50), "auto_mixed", "function_49CC50", GAME_MEMBER(function_49CC50)},
    {EXE_ROW(fn::shared::fn_49E150), "auto_mixed", "function_49E150", enter_49E150},
    {EXE_ROW(fn::mixed::SoldierType_Destruct), "auto_mixed", "SoldierType_Destruct", GAME_MEMBER(SoldierType_Destruct)},
};
extern "C" const x32::Fn k3a_0048F930 = GAME_MEMBER(function_48F930); extern "C" void k3_0048F930(x32::Cpu& c) { k3a_0048F930(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004946E0 = GAME_CDECL(function_4946E0); extern "C" void k3_004946E0(x32::Cpu& c) { k3a_004946E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00494770 = GAME_CDECL(function_494770); extern "C" void k3_00494770(x32::Cpu& c) { k3a_00494770(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00499030 = GAME_MEMBER(function_499030); extern "C" void k3_00499030(x32::Cpu& c) { k3a_00499030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00499AC0 = GAME_MEMBER(function_499AC0); extern "C" void k3_00499AC0(x32::Cpu& c) { k3a_00499AC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0049CC50 = GAME_MEMBER(function_49CC50); extern "C" void k3_0049CC50(x32::Cpu& c) { k3a_0049CC50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0049E150 = enter_49E150; extern "C" void k3_0049E150(x32::Cpu& c) { k3a_0049E150(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
