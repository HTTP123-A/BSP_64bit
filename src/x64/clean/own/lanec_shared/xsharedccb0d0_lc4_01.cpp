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
    word4 = 0x550F70u;
    word8 = 0x550DC0u;
    wordC = 8;
    word10 = 0x10u;
    word14 = 0xE193A8u;
    enter(c, entry - 0x14, 0xBF7CD1u, 0xCCB0E8u);
    word4 = 0xCDA7F0u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCB0F2u);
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
    word4 = 0x41CB90u;
    word8 = 0x441FD0u;
    wordC = 3;
    word10 = 0x10u;
    word14 = 0xE19434u;
    enter(c, entry - 0x14, 0xBF7CD1u, 0xCCB218u);
    word4 = 0xCDA890u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCB222u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCB0D0, "lanec_shared", "sub_CCB0D0", enter_CCB0D0},
    {0xCCB200, "lanec_shared", "sub_CCB200", enter_CCB200},
};
const bool installed = install(rows);
}  // namespace
}
