// xscenebb8bb0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebb8bb0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscenebb8bb0 {
namespace {
// BB8BB0
PhysicalStream* function_BB8BB0(PhysicalStream* self, u32 arg1) {
    self->vtable = kTable_PhysicalStream;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// BB8FF0
void TaggedLeaf_NoOpPop0C(u32, u32, u32) {

}

// BB9D30
bool MPKG_RejectPendingOpen(u32, u32, u32, u32) {
    return false;
}

// BB9D40
void MPKG_TickNoOp() {

}

// BB9D50
Object_2* MpkgProvider_GetEmptyFileDate(Object_2* object, u32) {
    object->field_10 = 0;
    object->field_C = 0;
    object->field_8 = 0;
    object->field_4 = 0;
    object->field_0 = 0;
    return object;
}

// BBA080
bool MsarProvider_ProbeName(u32) {
    return false;
}

// BBA490
s32 function_BBA490(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 24u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 24)));
}

// BBAA60
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_BBAA60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18);
    word4 = ebx;
    ebx = arg1;
    word8 = esi;
    esi = arg2;
    if (ebx == esi) goto atBBAAC3;
    wordC = edi;
    edi = arg3;
atBBAA73:
    esi -= 0x18u;
    edi -= 0x18u;
    if (edi == esi) goto atBBAAA1;
    eax = memory<u32>(esi);
    word10 = 1;
    word14 = eax;
    ecx = edi;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_BBAA60 + 0x29);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto atBBAAA1;
    ecx = memory<u32>(edi);
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(edi + 4);
    word10 = ecx;
    word14 = edx;
    word18 = eax;
    enter(c, entry - 0x18, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_BBAA60 + 0x3E);  // _memcpy
atBBAAA1:
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 8);
    memory<u32>(edi + 8) = ecx;
    edx = memory<u32>(esi + 0xC);
    memory<u32>(edi + 0xC) = edx;
    setLow(eax, memory<u8>(esi + 0x10));
    memory<u8>(edi + 0x10) = u8(u8(eax));
    ecx = memory<u32>(esi + 0x14);
    memory<u32>(edi + 0x14) = ecx;
    if (!zero) goto atBBAA73;
    eax = edi;
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
atBBAAC3:
    eax = arg3;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

// BBAC20
// to be polished: plain form, because: argument nobody takes at BBAC48
void enter_BBAC20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    edx = arg3;
    wordC = ebx;
    ebx = arg1;
    word10 = esi;
    esi = arg2;
    word14 = edi;
    edi = arg3;
    setLow(eax, 0);
    part<u8>(word4, 0) = u8(u8(eax));
    ecx = word4;
    part<u8>(word8, 0) = u8(u8(eax));
    eax = word8;
    word18 = eax;
    word1C = ecx;
    word20 = edx;
    word24 = edi;
    word28 = esi;
    word2C = ebx;
    enter(c, entry - 0x2C, game::exe::fn::shared::fn_BBAA60, game::exe::fn::shared::fn_BBAC20 + 0x33);
    esi -= ebx;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(esi); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    eax = eax + eax * 2;
    eax += eax;
    eax += eax;
    eax += eax;
    ecx = eax;
    eax = edi;
    edi = word14;
    esi = word10;
    eax -= ecx;
    ebx = wordC;
    c.esp = entry + 4; return;
}

// BBB620
bool TaggedLeaf_ZeroALPop10(u32, u32, u32, u32) {
    return false;
}

// BBB630
void TaggedLeaf_NoOp() {

}

// BBB640
Object_5* MSARProvider_GetEmptyFileDate(Object_5* object, u32) {
    object->field_10 = 0;
    object->field_C = 0;
    object->field_8 = 0;
    object->field_4 = 0;
    object->field_0 = 0;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::function_BB8BB0), "lanec_scene", "function_BB8BB0", GAME_MEMBER(function_BB8BB0)},
    {EXE_ROW(fn::scene::TaggedLeaf_NoOpPop0C), "lanec_scene", "TaggedLeaf_NoOpPop0C", GAME_STDCALL(TaggedLeaf_NoOpPop0C)},
    {EXE_ROW(fn::scene::MPKG_RejectPendingOpen), "lanec_scene", "MPKG_RejectPendingOpen", GAME_STDCALL(MPKG_RejectPendingOpen)},
    {EXE_ROW(fn::scene::MPKG_TickNoOp), "lanec_scene", "MPKG_TickNoOp", GAME_STDCALL(MPKG_TickNoOp)},
    {EXE_ROW(fn::scene::MpkgProvider_GetEmptyFileDate), "lanec_scene", "MpkgProvider_GetEmptyFileDate", GAME_STDCALL(MpkgProvider_GetEmptyFileDate)},
    {EXE_ROW(fn::scene::MsarProvider_ProbeName), "lanec_scene", "MsarProvider_ProbeName", GAME_STDCALL(MsarProvider_ProbeName)},
    {EXE_ROW(fn::scene::fn_BBA490), "lanec_scene", "function_BBA490", GAME_MEMBER(function_BBA490)},
    {s32(game::exe::fn::shared::fn_BBAA60), "lanec_scene", "sub_BBAA60", enter_BBAA60},
    {s32(game::exe::fn::shared::fn_BBAC20), "lanec_scene", "sub_BBAC20", enter_BBAC20},
    {EXE_ROW(fn::scene::TaggedLeaf_ZeroALPop10), "lanec_scene", "TaggedLeaf_ZeroALPop10", GAME_STDCALL(TaggedLeaf_ZeroALPop10)},
    {EXE_ROW(fn::scene::TaggedLeaf_NoOp), "lanec_scene", "TaggedLeaf_NoOp", GAME_STDCALL(TaggedLeaf_NoOp)},
    {EXE_ROW(fn::scene::MSARProvider_GetEmptyFileDate), "lanec_scene", "MSARProvider_GetEmptyFileDate", GAME_STDCALL(MSARProvider_GetEmptyFileDate)},
};
extern "C" const x32::Fn k3a_00BBA490 = GAME_MEMBER(function_BBA490); extern "C" void k3_00BBA490(x32::Cpu& c) { k3a_00BBA490(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
