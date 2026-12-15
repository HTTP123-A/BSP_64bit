// xsharedccf960_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccf960_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccf960_lc4 {
namespace {
// CCF960
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCF960(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = ecx;
    fpu.push(memory<double>(0xD7A308u));
    fpu[0] = std::log(fpu[0]);  // log
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    memory<float>(0xE19BE0u) = float(fpu.pop());
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCFA50
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCFA50(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &edx = c.edx;
    x32::Xmm &x0 = c.x[0];
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = ecx;
    { const u32 bits = memory<u32>(0xCE3C64u); x0 = {}; x0.u[0] = bits; }
    edx = entry - 4;
    ecx = 0xE1AE30u;
    word4 = x0.u[0];
    enter(c, entry - 4, 0xB64640u, 0xCCFA6Bu);  // Matrix_BuildRotationX
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCF960, "lanec_shared", "sub_CCF960", enter_CCF960},
    {0xCCFA50, "lanec_shared", "sub_CCFA50", enter_CCFA50},
};
const bool installed = install(rows);
}  // namespace
}
