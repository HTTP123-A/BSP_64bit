// xsharedccc4e0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccc4e0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccc4e0_lc4 {
namespace {
// CCC4E0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCC4E0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CDB330;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCC4E0 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCC4F0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCC4F0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CDB360;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCC4F0 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCC4E0), "lanec_shared", "sub_CCC4E0", enter_CCC4E0},
    {s32(game::exe::fn::shared::fn_CCC4F0), "lanec_shared", "sub_CCC4F0", enter_CCC4F0},
};
const bool installed = install(rows);
}  // namespace
}
