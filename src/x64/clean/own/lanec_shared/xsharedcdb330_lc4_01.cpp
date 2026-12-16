// xsharedcdb330_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdb330_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdb330_lc4 {
namespace {
// CDB330
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB330(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = memory<u32>(game::exe::var::data::data_E19704);
    word4 = esi;
    esi = 0;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_E196FC) = esi;
    if (zero) goto atCDB34B;
    word8 = eax;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CDB330 + 0x18);  // _free
atCDB34B:
    memory<u32>(game::exe::var::data::data_E19704) = esi;
    memory<u32>(game::exe::var::data::data_E19708) = esi;
    memory<u32>(game::exe::var::data::data_E1970C) = esi;
    esi = word4;
    c.esp = entry + 4; return;
}

// CDB360
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB360(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = memory<u32>(game::exe::var::data::data_E19718);
    word4 = esi;
    esi = 0;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_E19710) = esi;
    if (zero) goto atCDB37B;
    word8 = eax;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CDB360 + 0x18);  // _free
atCDB37B:
    memory<u32>(game::exe::var::data::data_E19718) = esi;
    memory<u32>(game::exe::var::data::data_E1971C) = esi;
    memory<u32>(game::exe::var::data::data_E19720) = esi;
    esi = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDB330), "lanec_shared", "sub_CDB330", enter_CDB330},
    {s32(game::exe::fn::shared::fn_CDB360), "lanec_shared", "sub_CDB360", enter_CDB360},
};
const bool installed = install(rows);
}  // namespace
}
