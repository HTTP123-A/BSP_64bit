// xsharedcd1cb0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd1cb0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd1cb0_lc4 {
namespace {
// CD1CB0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD1CB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = game::exe::var::data::data_F87550;
    enter(c, entry, game::exe::fn::other::fn_84F350, game::exe::fn::shared::fn_CD1CB0 + 0xA);
    memory<u32>(game::exe::var::data::data_F87554) = eax;
    memory<u8>(eax + 0x19) = u8(1);
    eax = memory<u32>(game::exe::var::data::data_F87554);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(game::exe::var::data::data_F87554);
    memory<u32>(eax) = eax;
    eax = memory<u32>(game::exe::var::data::data_F87554);
    memory<u32>(eax + 8) = eax;
    word4 = game::exe::fn::shared::fn_CDE680;
    memory<u32>(game::exe::var::data::data_F87558) = 0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CD1CB0 + 0x3E);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CD1CF0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD1CF0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CDE640;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CD1CF0 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CD1CB0), "lanec_shared", "sub_CD1CB0", enter_CD1CB0},
    {s32(game::exe::fn::shared::fn_CD1CF0), "lanec_shared", "sub_CD1CF0", enter_CD1CF0},
};
const bool installed = install(rows);
}  // namespace
}
