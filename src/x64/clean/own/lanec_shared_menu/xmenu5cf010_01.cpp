// xmenu5cf010_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5cf010_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout5cf010 {
namespace {
// 5EE100
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_5EE100(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::script::BSP_HudObjectivesScreen_Destruct, game::exe::fn::shared::fn_5EE100 + 0x8);  // HudObjectivesScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at5EE118;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_5EE100 + 0x15);  // _free
at5EE118:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}


x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_5EE100), "lanec_shared_menu", "HudObjectivesScreen_ScalarDelete", enter_5EE100},
};
const bool installed = install(rows);
}  // namespace
}
