// xsharedcdd4d0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdd4d0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdd4d0_lc4 {
namespace {
// CDD4D0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDD4D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0;
    ecx = game::exe::var::data::data_E1AEB4;
    enter(c, entry - 4, game::exe::fn::other::BSP_NativeDwordVector_Resize_0073fda0, game::exe::fn::shared::fn_CDD4D0 + 0xC);  // NativeDwordVector_Resize_0073fda0
    eax = memory<u32>(game::exe::var::data::data_E1AEB4);
    word4 = eax;
    enter(c, entry - 4, game::exe::fn::crt::free, game::exe::fn::shared::fn_CDD4D0 + 0x17);  // _free_00bf6989
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDD4D0), "lanec_shared", "sub_CDD4D0", enter_CDD4D0},
};
const bool installed = install(rows);
}  // namespace
}
