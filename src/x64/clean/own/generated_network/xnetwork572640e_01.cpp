// xnetwork572640e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork572640e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork572640e {
namespace {
// 572640
void function_572640(SessionRecord* sessionRecord, SessionRecord* sessionRecord2, s32 arg3) {
    for (; sessionRecord != sessionRecord2; sessionRecord = advance(sessionRecord, 160)) {
        exe::SessionRecord_Assign(sessionRecord, arg3);
    }
}

// 572670
SessionRecord* TMPL_SessionRecord_CopyRet(s32 arg1, SessionRecord* sessionRecord, s32 arg3) {
    exe::TMPL_SessionRecord_Copy(arg1, sessionRecord, arg3);
    const s32 value = (s32(addressOf(sessionRecord)) - arg1) / 160;
    return pointer<SessionRecord>(value * 160 + arg3);
}

// 572720
s32 TMPL_SessionRecord_CopyBackwardRet(s32 arg1, s32 arg2, s32 arg3) {
    exe::TMPL_SessionRecord_CopyBackward(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 160;
    return arg3 - value * 160;
}

// 572790
void TMPL_SessionRecord_Med3(SessionRecord* self, SessionRecord* sessionRecord, SessionRecord* sessionRecord2, s32 arg2) {
    SessionRecord sessionRecord3{};
    sessionRecord3.kind04 = arg2;
    if (exe::SessionRecord_LessBySortKey(&sessionRecord3, sessionRecord, self)) exe::SessionRecord_Swap(sessionRecord, self);
    if (exe::SessionRecord_LessBySortKey(&sessionRecord3, sessionRecord2, sessionRecord)) {
        exe::SessionRecord_Swap(sessionRecord2, sessionRecord);
    }
    if (exe::SessionRecord_LessBySortKey(&sessionRecord3, sessionRecord, self)) exe::SessionRecord_Swap(sessionRecord, self);
}

// 5727F0
// to be polished: plain form, because: plain form asked for
void enter_5727F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg42 = memory<u32>(entry + 0xA8), &arg10 = memory<u32>(entry + 0x28), &arg5 = memory<u32>(entry + 0x14), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &wordC8 = memory<u32>(entry - 0xC8);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::TMPL_SessionRecordHeap_AdjustHeap_005727f0;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = ebx;
    word18 = ebp;
    word1C = esi;
    word20 = edi;
    edi = edx;
    ebx = ecx;
    ebp = arg1;
    esi = edi + edi + 2;
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    word4 = 0;
    word10 = edi;
    if (!less) goto at572869;
at572826:
    eax = esi + esi * 4;
    eax = eax << 5;
    eax += ebx;
    ecx = eax - 0xA0;
    word24 = ecx;
    word28 = eax;
    ecx = entry + 0xA8;
    enter(c, entry - 0x28, game::exe::fn::network::BSP_SessionRecord_LessBySortKey, game::exe::fn::network::TMPL_SessionRecordHeap_AdjustHeap_005727f0 + 0x52);  // SessionRecord_LessBySortKey
    if (u8(eax) == 0) goto at572849;
    esi -= 1;
at572849:
    edx = esi + esi * 4;
    edx = edx << 5;
    ecx = edi + edi * 4;
    edx += ebx;
    ecx = ecx << 5;
    word24 = edx;
    ecx += ebx;
    enter(c, entry - 0x24, game::exe::fn::network::BSP_SessionRecord_Assign, game::exe::fn::network::TMPL_SessionRecordHeap_AdjustHeap_005727f0 + 0x6F);  // SessionRecord_Assign
    edi = esi;
    esi = esi + esi + 2;
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (less) goto at572826;
at572869:
    if (!zero) goto at57288A;
    eax = ebp + ebp * 4;
    eax = eax << 5;
    ecx = eax + ebx - 0xA0;
    word24 = ecx;
    ecx = edi + edi * 4;
    ecx = ecx << 5;
    ecx += ebx;
    enter(c, entry - 0x24, game::exe::fn::network::BSP_SessionRecord_Assign, game::exe::fn::network::TMPL_SessionRecordHeap_AdjustHeap_005727f0 + 0x97);  // SessionRecord_Assign
    edi = ebp - 1;
at57288A:
    edx = arg42;
    word24 = edx;
    eax = entry + 8;
    ecx = (entry - 0xC4);
    arg42 = (entry - 0xC4);
    wordC8 = eax;
    enter(c, entry - 0xC8, game::exe::fn::network::BSP_SessionRecord_CopyConstruct, game::exe::fn::network::TMPL_SessionRecordHeap_AdjustHeap_005727f0 + 0xBE);  // SessionRecord_CopyConstruct
    ecx = word10;
    wordC8 = ecx;
    edx = edi;
    ecx = ebx;
    enter(c, entry - 0xC8, game::exe::fn::network::TMPL_SessionRecordHeap_PushHeap_00571c30, game::exe::fn::network::TMPL_SessionRecordHeap_AdjustHeap_005727f0 + 0xCF);  // TMPL_SessionRecordHeap_PushHeap_00571c30
    if (arg10 < 8) goto at5728D3;
    edx = arg5;
    word24 = edx;
    enter(c, entry - 0x24, game::exe::fn::ship::deleteSlot, game::exe::fn::network::TMPL_SessionRecordHeap_AdjustHeap_005727f0 + 0xE0);  // _free
at5728D3:
    ecx = wordC;
    edi = word20;
    esi = word1C;
    ebp = word18;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word14;
    c.esp = entry + 0xAC; return;
}

// 5729B0
void TMPL_SessionRecordHeap_PopHeap(s32 value, s32 extra, SessionRecord* sessionRecord, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, u32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21, s32 arg22, s32 arg23, s32 arg24, s32 arg25, s32 arg26, s32 arg27, s32 arg28, s32 arg29, s32 arg30, s32 arg31, s32 arg32, s32 arg33, s32 arg34, s32 arg35, s32 arg36, s32 arg37, s32 arg38, s32 arg39, s32 arg40, s32 arg41, s32 arg42, s32 arg43) {
    Object_2& local = argumentObject<Object_2>(2);
    exe::SessionRecord_Assign(sessionRecord, value);
    OnGameStack<SessionRecord, 164> sessionRecord2_;
    SessionRecord& sessionRecord2 = *sessionRecord2_.get();
    sessionRecord2.field_A0 = local.field_A0;
    exe::SessionRecord_CopyConstruct(&sessionRecord2, &local);
    const s32 value2 = (extra - value) / 160;
    const s32 value3 = value2;
    exe::TMPL_SessionRecordHeap_AdjustHeap_placed(value, 0, value3, &sessionRecord2);
    if (local.field_20 >= 8u) exe::free(local.field_C);
}

// 573030
// to polish: 3 places without a name
void TMPL_SessionRecord_Median(SessionRecord* self, SessionRecord* sessionRecord, SessionRecord* sessionRecord2, s32 arg2) {
    const s32 value = s32(addressOf(sessionRecord2) - addressOf(self)) / 160;
    const s32 value2 = value;
    if (value2 <= 40) {
        exe::TMPL_SessionRecord_Med3(self, sessionRecord, sessionRecord2, arg2);
        return;
    }
    const s32 value3 = value2 + 1;
    const s32 value4 = value3 + s32((value3 >> 31) & 7) >> 3;
    const s32 value5 = value4 * 320;
    const s32 value6 = value4 * 160;
    auto* sessionRecord3 = advance(self, value6);
    exe::TMPL_SessionRecord_Med3(self, sessionRecord3, advance(self, value5), arg2);
    exe::TMPL_SessionRecord_Med3(s32(addressOf(sessionRecord)) - value6, sessionRecord, advance(sessionRecord, value6), arg2);
    SessionRecord* sessionRecord4 = pointer<SessionRecord>(s32(addressOf(sessionRecord2)) - value6);
    exe::TMPL_SessionRecord_Med3(s32(addressOf(sessionRecord2)) - value5, sessionRecord4, sessionRecord2, arg2);
    exe::TMPL_SessionRecord_Med3(sessionRecord3, sessionRecord, sessionRecord4, arg2);
}

// 5730E0
void TMPL_SessionRecordHeap_MakeHeap(s32 value, s32 extra, s32 arg1, u32, u32) {
    const s32 value2 = (extra - value) / 160;
    const s32 value3 = value2;
    s32 value4 = value3 - (value3 >> 31) >> 1;
    Object_2* object = pointer<Object_2>(value4 * 160 + value);
    OnGameStack<SessionRecord, 164> sessionRecord_;
    SessionRecord& sessionRecord = *sessionRecord_.get();
    while (value4 > 0) {
        sessionRecord.field_A0 = arg1;
        object = advance(object, -160);
        --value4;
        exe::SessionRecord_CopyConstruct(&sessionRecord, object);
        exe::TMPL_SessionRecordHeap_AdjustHeap_placed(value, value4, value3, &sessionRecord);
    }
}

// 573220
// to polish: 2 places without a name
Object_4* SessionRecordVector_Erase(SessionRecordVector* self, Object_4* object, s32 arg2, s32 arg3) {
    exe::TMPL_SessionRecord_CopyRet(arg3 + 160, self->sessionRecord_8, arg3);
    auto* sessionRecord_8 = self->sessionRecord_8.get();
    exe::SessionRecord_DestroyRange(advance(sessionRecord_8, -160), sessionRecord_8, self, object);
    self->sessionRecord_8.address = addressOf(advance(self->sessionRecord_8.get(), -160));
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

// 5732C0
void* function_5732C0(Object_5* self, s32* to) {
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
    struct { Object_6 part; u8 rest[4]; } local_{};
    Object_6& local = local_.part;
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local.field_0 = *to;
        local.field_4 = 0;
        auto* result = exe::function_572B00(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    return &child_4->field_10;
}

// 573410
void* function_573410(Object_9* self, s32* to) {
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
    struct { Object_10 part; u8 rest[4]; } local_{};
    Object_10& local = local_.part;
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local.field_0 = *to;
        local.field_4 = 0;
        auto* result = exe::function_572D00(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    return &child_4->field_10;
}

// 573490
Object_4* function_573490(SessionRecordVector* self, Object_4* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (arg3 != arg5) {
        auto* copyRet = exe::TMPL_SessionRecord_CopyRet(arg5, self->sessionRecord_8, arg3);
        exe::SessionRecord_DestroyRange(copyRet, self->sessionRecord_8, self, object);
        self->sessionRecord_8.address = addressOf(copyRet);
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_572640), "auto_network", "function_572640", GAME_CDECL(function_572640)},
    {EXE_ROW(fn::network::TMPL_SessionRecord_CopyRet_00572670), "auto_network", "TMPL_SessionRecord_CopyRet", GAME_CDECL(TMPL_SessionRecord_CopyRet)},
    {EXE_ROW(fn::network::TMPL_SessionRecord_CopyBackwardRet), "auto_network", "TMPL_SessionRecord_CopyBackwardRet", GAME_CDECL(TMPL_SessionRecord_CopyBackwardRet)},
    {EXE_ROW(fn::network::TMPL_SessionRecord_Med3_00572790), "auto_network", "TMPL_SessionRecord_Med3", GAME_REGISTERS(TMPL_SessionRecord_Med3)},
    {s32(game::exe::fn::network::TMPL_SessionRecordHeap_AdjustHeap_005727f0), "auto_network", "TMPL_SessionRecordHeap_AdjustHeap", enter_5727F0},
    {EXE_ROW(fn::network::TMPL_SessionRecordHeap_PopHeap_005729b0), "auto_network", "TMPL_SessionRecordHeap_PopHeap", GAME_REGISTERS(TMPL_SessionRecordHeap_PopHeap)},
    {EXE_ROW(fn::network::TMPL_SessionRecord_Median_00573030), "auto_network", "TMPL_SessionRecord_Median", GAME_REGISTERS(TMPL_SessionRecord_Median)},
    {EXE_ROW(fn::network::TMPL_SessionRecordHeap_MakeHeap_005730e0), "auto_network", "TMPL_SessionRecordHeap_MakeHeap", GAME_REGISTERS(TMPL_SessionRecordHeap_MakeHeap)},
    {EXE_ROW(fn::network::BSP_SessionRecordVector_Erase), "auto_network", "SessionRecordVector_Erase", GAME_MEMBER(SessionRecordVector_Erase)},
    {EXE_ROW(fn::network::fn_5732C0), "auto_network", "function_5732C0", GAME_MEMBER(function_5732C0)},
    {EXE_ROW(fn::network::fn_573410), "auto_network", "function_573410", GAME_MEMBER(function_573410)},
    {EXE_ROW(fn::network::fn_573490), "auto_network", "function_573490", GAME_MEMBER(function_573490)},
};
extern "C" const x32::Fn k3a_00573220 = GAME_MEMBER(SessionRecordVector_Erase); extern "C" void k3_00573220(x32::Cpu& c) { k3a_00573220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00572640 = GAME_CDECL(function_572640); extern "C" void k3_00572640(x32::Cpu& c) { k3a_00572640(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00572670 = GAME_CDECL(TMPL_SessionRecord_CopyRet); extern "C" void k3_00572670(x32::Cpu& c) { k3a_00572670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00572790 = GAME_REGISTERS(TMPL_SessionRecord_Med3); extern "C" void k3_00572790(x32::Cpu& c) { k3a_00572790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00573030 = GAME_REGISTERS(TMPL_SessionRecord_Median); extern "C" void k3_00573030(x32::Cpu& c) { k3a_00573030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005730E0 = GAME_REGISTERS(TMPL_SessionRecordHeap_MakeHeap); extern "C" void k3_005730E0(x32::Cpu& c) { k3a_005730E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005732C0 = GAME_MEMBER(function_5732C0); extern "C" void k3_005732C0(x32::Cpu& c) { k3a_005732C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00573410 = GAME_MEMBER(function_573410); extern "C" void k3_00573410(x32::Cpu& c) { k3a_00573410(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00573490 = GAME_MEMBER(function_573490); extern "C" void k3_00573490(x32::Cpu& c) { k3a_00573490(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
