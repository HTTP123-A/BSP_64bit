// xsharedccfc90_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccfc90_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccfc90_lc4 {
namespace {
// CCFC90
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCFC90(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CDD4D0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCFC90 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCFFE0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCFFE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &wordC = memory<u32>(entry - 0xC);
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A328));
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    eax = truncated(fpu.pop());  // to a whole number
    wordC = eax;
    fpu.push(part<s32>(wordC, 0));
    fpu[0] = std::log(fpu[0]);  // log
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    memory<double>(entry - 8) = fpu.pop();
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A308));
    fpu[0] = std::log(fpu[0]);  // log
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    fpu[0] = fpu.div(memory<double>(entry - 8), fpu[0]);
    memory<float>(game::exe::var::data::data_E1AECC) = float(fpu.pop());
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCFC90), "lanec_shared", "sub_CCFC90", enter_CCFC90},
    {s32(game::exe::fn::shared::fn_CCFFE0), "lanec_shared", "sub_CCFFE0", enter_CCFFE0},
};
const bool installed = install(rows);
}  // namespace
}
