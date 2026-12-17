// xmenu624400_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu624400_lc5_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu624400_lc5 {
namespace {
// 624400
// to be polished: plain form, because: plain form asked for
void enter_624400(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = 0xFFFFFFFFu;
    wordC = game::exe::fn::eh::STL_UninitFillN_RewardsRecord10_00624400;
    eax = memory<u32>(x32::g_fs);
    word10 = eax;
    memory<u32>(x32::g_fs) = (entry - 0x10);
    word2C = ebx;
    word30 = esi;
    word34 = edi;
    edi = ecx;
    word14 = (entry - 0x34);
    word18 = edx;
    word1C = ecx;
    word20 = edi;
    word8 = 0;
at624433:
    { const u32 result = u32(edx); carry = false; zero = result == 0; }
    if (carry || zero) goto at6244CB;
    word24 = edi;
    word28 = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    part<u8>(word8, 0) = u8(1);
    if (zero) goto at624491;
    ebx = arg1;
    setLow(eax, memory<u8>(ebx));
    memory<u8>(edi) = u8(u8(eax));
    ecx = memory<u32>(ebx + 4);
    esi = edi + 8;
    ebx += 8;
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(edi + 4) = ecx;
    memory<u32>(esi) = 0;
    memory<u32>(esi + 4) = 0;
    if (zero) goto at624491;
    eax = memory<u32>(ebx);
    word38 = 1;
    word3C = eax;
    ecx = esi;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::app::STL_UninitFillN_RewardsRecord10_00624400 + 0x79);  // NativeString_Resize
    if (memory<u32>(ebx) == 0) goto at624491;
    eax = memory<u32>(esi);
    edx = memory<u32>(ebx + 4);
    word38 = eax;
    eax = memory<u32>(esi + 4);
    word3C = edx;
    word40 = eax;
    enter(c, entry - 0x40, game::exe::fn::other::memcpy, game::exe::fn::app::STL_UninitFillN_RewardsRecord10_00624400 + 0x8E);  // _memcpy
at624491:
    edx = word18;
    edx -= 1;
    edi += 0x10u;
    part<u8>(word8, 0) = u8(0);
    word18 = edx;
    word1C = edi;
    goto at624433;
at6244CB:
    ecx = word10;
    edi = word34;
    esi = word30;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word2C;
    ebp = word4;
    c.esp = entry + 0x14; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::app::STL_UninitFillN_RewardsRecord10_00624400), "lanec_menu", "STL_UninitFillN_RewardsRecord10", enter_624400},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00624400 = &::game::xmenu624400_lc5::enter_624400; extern "C" void k3_00624400(x32::Cpu& c) { k3a_00624400(c); }   // K3 direct target (batch 6: adapter of this module)
