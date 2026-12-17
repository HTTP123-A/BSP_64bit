// xsharedae6c80_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedae6c80_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsharedae6c80 {
namespace {
// AE6C80
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_AE6C80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    eax = 0;
    word8 = edi;
    edi = arg1;
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    esi = ecx;
    memory<u32>(esi + 4) = eax;
    memory<u32>(esi + 8) = eax;
    memory<u32>(esi + 0xC) = eax;
    if (!zero) goto atAE6C9E;
    edi = word8;
    setLow(eax, 0);
    esi = word4;
    c.esp = entry + 8; return;
atAE6C9E:
    if (edi <= 0x5555555u) goto atAE6CAB;
    enter(c, entry - 8, game::exe::fn::scene::fn_AE69D0, game::exe::fn::shared::fn_AE6C80 + 0x2B);
atAE6CAB:
    edx = 0;
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::scene::fn_AE5FA0, game::exe::fn::shared::fn_AE6C80 + 0x34);
    ecx = edi + edi * 2;
    ecx = ecx << 4;
    ecx += eax;
    memory<u32>(esi + 4) = eax;
    memory<u32>(esi + 8) = eax;
    edi = word8;
    memory<u32>(esi + 0xC) = ecx;
    setLow(eax, 1);
    esi = word4;
    c.esp = entry + 8; return;
}

// AE6CD0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_AE6CD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ecx;
    ecx = arg2;
    edx = arg2;
    part<u8>(word4, 0) = u8(0);
    eax = word4;
    word8 = eax;
    eax = arg3;
    wordC = ecx;
    ecx = arg2;
    word10 = edx;
    edx = arg1;
    word14 = eax;
    word18 = ecx;
    word1C = edx;
    enter(c, entry - 0x1C, game::exe::fn::scene::fn_AE6A40, game::exe::fn::shared::fn_AE6CD0 + 0x27);
    c.esp = entry + 4; return;
}

// AE6F10
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_AE6F10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = ecx;
    edx = arg3;
    part<u8>(word4, 0) = u8(0);
    eax = word4;
    word8 = eax;
    eax = arg3;
    wordC = edx;
    edx = arg2;
    word10 = ecx;
    ecx = arg1;
    word14 = eax;
    enter(c, entry - 0x14, game::exe::fn::other::fn_AE6BF0, game::exe::fn::shared::fn_AE6F10 + 0x21);
    ecx = word4;
    c.esp = entry + 0x10; return;
}

// AE7150
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_AE7150(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    wordC = ebx;
    word10 = esi;
    esi = ecx;
    ebx = memory<u32>(esi + 8);
    { const u32 left = memory<u32>(esi + 4), right = ebx, result = u32(left - right); carry = left < right; zero = result == 0; }
    word14 = edi;
    if (carry || zero) goto atAE7165;
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_AE7150 + 0x15);  // LIBCRT_unmatched_00bf6713
atAE7165:
    edi = memory<u32>(esi + 4);
    if (edi <= memory<u32>(esi + 8)) goto atAE7172;
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_AE7150 + 0x22);  // LIBCRT_unmatched_00bf6713
atAE7172:
    word18 = ebx;
    word1C = esi;
    word20 = edi;
    word24 = esi;
    eax = entry - 8;
    word28 = eax;
    ecx = esi;
    enter(c, entry - 0x28, game::exe::fn::scene::fn_AE6FB0, game::exe::fn::shared::fn_AE7150 + 0x32);
    edi = word14;
    esi = word10;
    ebx = wordC;
    c.esp = entry + 4; return;
}

// AE76C0
FoliageTypeGroup* FoliageTypeGroup_ConstructEmpty(FoliageTypeGroup* self) {
    self->field_0 = 0;
    self->field_4 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    return self;
}

// AE78B0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_AE78B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18);
    word4 = ebx;
    ebx = arg1;
    word8 = esi;
    esi = arg2;
    if (ebx == esi) goto atAE7907;
    wordC = edi;
    edi = arg3;
atAE78C3:
    esi -= 0x18u;
    edi -= 0x18u;
    if (edi == esi) goto atAE78F1;
    eax = memory<u32>(esi);
    word10 = 1;
    word14 = eax;
    ecx = edi;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_AE78B0 + 0x29);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto atAE78F1;
    ecx = memory<u32>(edi);
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(edi + 4);
    word10 = ecx;
    word14 = edx;
    word18 = eax;
    enter(c, entry - 0x18, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_AE78B0 + 0x3E);  // _memcpy
atAE78F1:
    ecx = esi + 8;
    word10 = ecx;
    ecx = edi + 8;
    enter(c, entry - 0x10, game::exe::fn::scene::fn_AE74F0, game::exe::fn::shared::fn_AE78B0 + 0x4D);
    if (esi != ebx) goto atAE78C3;
    eax = edi;
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
atAE7907:
    eax = arg3;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_AE6C80), "lanec_shared", "sub_AE6C80", enter_AE6C80},
    {s32(game::exe::fn::shared::fn_AE6CD0), "lanec_shared", "sub_AE6CD0", enter_AE6CD0},
    {s32(game::exe::fn::shared::fn_AE6F10), "lanec_shared", "sub_AE6F10", enter_AE6F10},
    {s32(game::exe::fn::shared::fn_AE7150), "lanec_shared", "sub_AE7150", enter_AE7150},
    {EXE_ROW(fn::shared::FoliageTypeGroup_ConstructEmpty), "lanec_shared", "FoliageTypeGroup_ConstructEmpty", GAME_MEMBER(FoliageTypeGroup_ConstructEmpty)},
    {s32(game::exe::fn::shared::fn_AE78B0), "lanec_shared", "sub_AE78B0", enter_AE78B0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00AE6C80 = &::game::xsharedae6c80::enter_AE6C80; extern "C" void k3_00AE6C80(x32::Cpu& c) { k3a_00AE6C80(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AE6CD0 = &::game::xsharedae6c80::enter_AE6CD0; extern "C" void k3_00AE6CD0(x32::Cpu& c) { k3a_00AE6CD0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AE6F10 = &::game::xsharedae6c80::enter_AE6F10; extern "C" void k3_00AE6F10(x32::Cpu& c) { k3a_00AE6F10(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AE7150 = &::game::xsharedae6c80::enter_AE7150; extern "C" void k3_00AE7150(x32::Cpu& c) { k3a_00AE7150(c); }   // K3 direct target (batch 6: adapter of this module)
