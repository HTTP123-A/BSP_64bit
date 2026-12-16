// xweapons852350_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons852350_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xweapons852350_lc5 {
namespace {
// 852350
// to be polished: plain form, because: plain form asked for
void enter_852350(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    esi = memory<u32>(ecx + 0x48);
    word8 = edi;
    edi = 0;
    if (esi == 0) goto at852379;
    goto at852360;
at852360:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    wordC = 0x25u;
    ecx = esi;
    enter(c, entry - 0xC, edx, game::exe::fn::weapons::BSP_Unit_CountBombPlatformChildren + 0x1B);
    if (u8(eax) == 0) goto at852372;
    edi += 1;
at852372:
    esi = memory<u32>(esi + 0x44);
    if (esi != 0) goto at852360;
at852379:
    eax = edi;
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::weapons::BSP_Unit_CountBombPlatformChildren), "lanec_weapons", "Unit_CountBombPlatformChildren", enter_852350},
};
const bool installed = install(rows);
}  // namespace
}
