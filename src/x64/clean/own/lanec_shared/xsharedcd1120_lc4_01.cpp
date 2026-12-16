// xsharedcd1120_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd1120_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd1120_lc4 {
namespace {
// CD1120
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD1120(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D08E3C));
    word4 = ecx;
    part<float>(word4, 0) = float(fpu.pop());
    enter(c, entry - 4, game::exe::fn::other::BSP_Math_TangentX87Float, game::exe::fn::shared::fn_CD1120 + 0xF);  // Math_TangentX87Float
    memory<float>(game::exe::var::data::data_F874B0) = float(fpu.pop());
    c.esp = entry + 4; return;
}

// CD1460
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD1460(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CDE180;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CD1460 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CD1120), "lanec_shared", "sub_CD1120", enter_CD1120},
    {s32(game::exe::fn::shared::fn_CD1460), "lanec_shared", "sub_CD1460", enter_CD1460},
};
const bool installed = install(rows);
}  // namespace
}
