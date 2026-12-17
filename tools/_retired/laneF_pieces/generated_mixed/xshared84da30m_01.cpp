// xshared84da30m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared84da30m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared84da30m {
namespace {
// 84DA30
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_84DA30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x1Cu;
    goto at84DA40;
at84DA40:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::director::destructBase, game::exe::fn::shared::fn_84DA30 + 0x18);  // CommandControllerBase_Destruct_0071d480
    if ((part<u8>(arg1, 0) & 1) == 0) goto at84DA58;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_84DA30 + 0x25);  // _free
at84DA58:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_84DA30), "auto_mixed", "sub_84DA30", enter_84DA30},
};
const bool installed = install(rows);
}  // namespace
}
