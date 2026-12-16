// xsharedcdb0a0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdb0a0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdb0a0_lc4 {
namespace {
// CDB0A0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB0A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19668);
    if (eax == 0) goto atCDB0B2;
    word4 = eax;
    enter(c, entry - 4, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CDB0A0 + 0xF);  // _free
atCDB0B2:
    memory<u32>(game::exe::var::data::data_E19668) = 0;
    memory<u32>(game::exe::var::data::data_E1966C) = 0;
    memory<u32>(game::exe::var::data::data_E19670) = 0;
    c.esp = entry + 4; return;
}

// CDB0E0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB0E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19678);
    if (eax == 0) goto atCDB0F2;
    word4 = eax;
    enter(c, entry - 4, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CDB0E0 + 0xF);  // _free
atCDB0F2:
    memory<u32>(game::exe::var::data::data_E19678) = 0;
    memory<u32>(game::exe::var::data::data_E1967C) = 0;
    memory<u32>(game::exe::var::data::data_E19680) = 0;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDB0A0), "lanec_shared", "sub_CDB0A0", enter_CDB0A0},
    {s32(game::exe::fn::shared::fn_CDB0E0), "lanec_shared", "sub_CDB0E0", enter_CDB0E0},
};
const bool installed = install(rows);
}  // namespace
}
