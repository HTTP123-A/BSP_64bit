// xsharedcda7d0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcda7d0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcda7d0_lc4 {
namespace {
// CDA7D0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDA7D0(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = game::exe::fn::camera::BSP_IdleCameraShotVector_Tidy_00550f70;
    word8 = 8;
    wordC = 0x10u;
    word10 = game::exe::var::data::data_E19328;
    enter(c, entry - 0x10, game::exe::fn::other::fn_BF7C6E, game::exe::fn::shared::fn_CDA7D0 + 0x13);
    c.esp = entry + 4; return;
}

// CDA7F0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDA7F0(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = game::exe::fn::camera::BSP_IdleCameraShotVector_Tidy_00550f70;
    word8 = 8;
    wordC = 0x10u;
    word10 = game::exe::var::data::data_E193A8;
    enter(c, entry - 0x10, game::exe::fn::other::fn_BF7C6E, game::exe::fn::shared::fn_CDA7F0 + 0x13);
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDA7D0), "lanec_shared", "sub_CDA7D0", enter_CDA7D0},
    {s32(game::exe::fn::shared::fn_CDA7F0), "lanec_shared", "sub_CDA7F0", enter_CDA7F0},
};
const bool installed = install(rows);
}  // namespace
}
