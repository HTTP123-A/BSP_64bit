// xscenebf3accm_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebf3accm_calls.h"
#include "../auto/plain_support.h"

namespace game::xscenebf3accm {
namespace {
// BF5673
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_BF5673(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    memory<u32>(esi) = game::exe::var::rdata::rdata_D69254;
    enter(c, entry - 4, game::exe::fn::other::std_logic_error_dtor_00411510, game::exe::fn::shared::fn_BF5673 + 0xE);  // std_logic_error_dtor_00411510
    if ((part<u8>(arg1, 0) & 1) == 0) goto atBF568F;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_BF5673 + 0x1B);  // _free
    ecx = word8;
atBF568F:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_BF5673), "auto_mixed", "sub_BF5673", enter_BF5673},
};
const bool installed = install(rows);
}  // namespace
}
