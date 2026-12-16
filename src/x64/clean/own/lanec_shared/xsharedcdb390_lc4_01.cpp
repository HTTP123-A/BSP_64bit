// xsharedcdb390_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdb390_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdb390_lc4 {
namespace {
// CDB390
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB390(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = memory<u32>(game::exe::var::data::data_E1972C);
    word4 = esi;
    esi = 0;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_E19724) = esi;
    if (zero) goto atCDB3AB;
    word8 = eax;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CDB390 + 0x18);  // _free
atCDB3AB:
    memory<u32>(game::exe::var::data::data_E1972C) = esi;
    memory<u32>(game::exe::var::data::data_E19730) = esi;
    memory<u32>(game::exe::var::data::data_E19734) = esi;
    esi = word4;
    c.esp = entry + 4; return;
}

// CDB3C0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB3C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E1973C);
    if (eax == 0) goto atCDB3D2;
    word4 = eax;
    enter(c, entry - 4, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CDB3C0 + 0xF);  // _free
atCDB3D2:
    memory<u32>(game::exe::var::data::data_E1973C) = 0;
    memory<u32>(game::exe::var::data::data_E19740) = 0;
    memory<u32>(game::exe::var::data::data_E19744) = 0;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDB390), "lanec_shared", "sub_CDB390", enter_CDB390},
    {s32(game::exe::fn::shared::fn_CDB3C0), "lanec_shared", "sub_CDB3C0", enter_CDB3C0},
};
const bool installed = install(rows);
}  // namespace
}
