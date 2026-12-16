// xsharedcddc20_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcddc20_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcddc20_lc4 {
namespace {
// CDDC20
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDDC20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::firingPlaneList);
    if (eax == 0) goto atCDDC30;
    word4 = eax;
    enter(c, entry - 4, game::exe::fn::crt::free, game::exe::fn::shared::fn_CDDC20 + 0xF);  // _free_00bf6989
    ecx = word4;
atCDDC30:
    c.esp = entry + 4; return;
}

// CDDCC0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDDCC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_F87288);
    if (eax == 0) goto atCDDCD2;
    word4 = eax;
    enter(c, entry - 4, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CDDCC0 + 0xF);  // _free
atCDDCD2:
    memory<u32>(game::exe::var::data::data_F87288) = 0;
    memory<u32>(game::exe::var::data::data_F8728C) = 0;
    memory<u32>(game::exe::var::data::data_F87290) = 0;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDDC20), "lanec_shared", "sub_CDDC20", enter_CDDC20},
    {s32(game::exe::fn::shared::fn_CDDCC0), "lanec_shared", "sub_CDDCC0", enter_CDDCC0},
};
const bool installed = install(rows);
}  // namespace
}
