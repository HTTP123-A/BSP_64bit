// xsharedccb230_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccb230_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccb230_lc4 {
namespace {
// CCB230
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCB230(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CDA8B0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCB230 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCB540
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCB540(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CDAA70;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCB540 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCB230), "lanec_shared", "sub_CCB230", enter_CCB230},
    {s32(game::exe::fn::shared::fn_CCB540), "lanec_shared", "sub_CCB540", enter_CCB540},
};
const bool installed = install(rows);
}  // namespace
}
