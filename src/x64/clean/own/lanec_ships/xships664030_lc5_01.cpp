// xships664030_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships664030_lc5_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xships664030_lc5 {
namespace {
// 664030
// to be polished: plain form, because: plain form asked for
void enter_664030(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18);
    word4 = ebx;
    ebx = arg2;
    word8 = esi;
    esi = arg1;
    if (esi == ebx) goto at66405F;
    wordC = edi;
    edi = arg3;
at664043:
    word10 = 0xFFFFFFFFu;
    word14 = 0;
    word18 = esi;
    ecx = edi;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, game::exe::fn::other::STL_Copy_LegacySboString_00664030 + 0x1F);  // LegacySboString_AssignSubstring
    esi += 0x1Cu;
    edi += 0x1Cu;
    if (esi != ebx) goto at664043;
    eax = edi;
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
at66405F:
    eax = arg3;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::STL_Copy_LegacySboString_00664030), "lanec_ships", "STL_Copy_LegacySboString", enter_664030},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00664030 = &::game::xships664030_lc5::enter_664030; extern "C" void k3_00664030(x32::Cpu& c) { k3a_00664030(c); }   // K3 direct target (batch 6: adapter of this module)
