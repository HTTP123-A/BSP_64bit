// xsharedcd97d0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd97d0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd97d0_lc4 {
namespace {
// CD97D0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD97D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    goto atCD97D0;
at466400:
    word4 = ebx;
    ebx = ecx;
    word8 = esi;
    esi = memory<u32>(ebx + 4);
    if (esi == 0) goto at46642E;
    wordC = edi;
    edi = memory<u32>(ebx + 8);
    if (esi == edi) goto at466421;
at466413:
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::BSP_SceneRecord_DestroyEightStrings, game::exe::fn::other::BSP_MovieAction_HideEntity_Construct + 0xAA);  // SceneRecord_DestroyEightStrings
    esi += 0x58u;
    if (esi != edi) goto at466413;
at466421:
    eax = memory<u32>(ebx + 4);
    word10 = eax;
    enter(c, entry - 0x10, game::exe::fn::ship::deleteSlot, game::exe::fn::other::BSP_MovieAction_HideEntity_Construct + 0xBA);  // _free
    edi = wordC;
at46642E:
    esi = word8;
    memory<u32>(ebx + 4) = 0;
    memory<u32>(ebx + 8) = 0;
    memory<u32>(ebx + 0xC) = 0;
    ebx = word4;
    c.esp = entry + 4; return;
atCD97D0:
    ecx = game::exe::var::data::data_E18550;
    goto at466400;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CD97D0), "lanec_shared", "sub_CD97D0", enter_CD97D0},
};
const bool installed = install(rows);
}  // namespace
}
