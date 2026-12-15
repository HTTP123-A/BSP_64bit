// xshareda63b20_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshareda63b20_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xshareda63b20_lc5 {
namespace {
// A63B20
// to be polished: plain form, because: plain form asked for
void enter_A63B20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp, &esi = c.esi;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ecx;
    wordC = esi;
    esi = ecx;
    enter(c, entry - 0xC, 0xBFD2C7u, 0xA63B2Cu);  // _clock
    word8 = eax;
    fpu.push(part<s32>(word8, 0));
    ecx = esi;
    fpu[0] = fpu.div(fpu[0], memory<double>(0xCE47A0u));
    memory<double>(entry - 0x14) = fpu.pop();
    enter(c, entry - 0x14, 0xA679D0u, 0xA63B45u);
    eax = 1;
    esi = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xA63B20, "lanec_shared", "sub_A63B20", enter_A63B20},
};
const bool installed = install(rows);
}  // namespace
}
