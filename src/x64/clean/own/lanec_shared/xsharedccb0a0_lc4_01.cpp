// xsharedccb0a0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccb0a0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccb0a0_lc4 {
namespace {
// CCB0A0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCB0A0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word4 = 0x550F70u;
    word8 = 0x550DC0u;
    wordC = 8;
    word10 = 0x10u;
    word14 = 0xE19328u;
    enter(c, entry - 0x14, 0xBF7CD1u, 0xCCB0B8u);
    word4 = 0xCDA7D0u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCB0C2u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCB0A0, "lanec_shared", "sub_CCB0A0", enter_CCB0A0},
};
const bool installed = install(rows);
}  // namespace
}
