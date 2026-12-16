// xsharedcd04c0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd04c0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd04c0_lc4 {
namespace {
// CD04C0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD04C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = game::exe::var::data::data_F871A0;
    enter(c, entry, game::exe::fn::network::BSP_SessionDeferred_CreateHead, game::exe::fn::shared::fn_CD04C0 + 0xA);  // SessionDeferred_CreateHead
    word4 = game::exe::fn::shared::fn_CDD8F0;
    memory<u32>(game::exe::var::data::data_F871A4) = eax;
    memory<u32>(game::exe::var::data::data_F871A8) = 0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CD04C0 + 0x23);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CD0B50
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD0B50(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CDDC20;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CD0B50 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CD04C0), "lanec_shared", "sub_CD04C0", enter_CD04C0},
    {s32(game::exe::fn::shared::fn_CD0B50), "lanec_shared", "sub_CD0B50", enter_CD0B50},
};
const bool installed = install(rows);
}  // namespace
}
