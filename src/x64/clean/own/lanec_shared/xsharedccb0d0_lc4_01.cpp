// xsharedccb0d0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccb0d0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccb0d0_lc4 {
namespace {
// CCB0D0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCB0D0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word4 = game::exe::fn::camera::BSP_IdleCameraShotVector_Tidy_00550f70;
    word8 = game::exe::fn::shared::fn_550DC0;
    wordC = 8;
    word10 = 0x10u;
    word14 = game::exe::var::data::data_E193A8;
    enter(c, entry - 0x14, game::exe::fn::other::fn_BF7CD1, game::exe::fn::shared::fn_CCB0D0 + 0x18);
    word4 = game::exe::fn::shared::fn_CDA7F0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCB0D0 + 0x22);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCB200
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCB200(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word4 = game::exe::fn::other::fn_41CB90;
    word8 = game::exe::fn::shared::fn_441FD0;
    wordC = 3;
    word10 = 0x10u;
    word14 = game::exe::var::data::data_E19434;
    enter(c, entry - 0x14, game::exe::fn::other::fn_BF7CD1, game::exe::fn::shared::fn_CCB200 + 0x18);
    word4 = game::exe::fn::shared::fn_CDA890;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCB200 + 0x22);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCB0D0), "lanec_shared", "sub_CCB0D0", enter_CCB0D0},
    {s32(game::exe::fn::shared::fn_CCB200), "lanec_shared", "sub_CCB200", enter_CCB200},
};
const bool installed = install(rows);
}  // namespace
}
