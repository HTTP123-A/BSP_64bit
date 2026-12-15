// xsharedcca0e0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcca0e0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcca0e0_lc4 {
namespace {
// CCA0E0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCA0E0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word4 = 0x4F7E50u;
    word8 = 0x4F81C0u;
    wordC = 6;
    word10 = 0x10u;
    word14 = 0xE18CE8u;
    enter(c, entry - 0x14, 0xBF7CD1u, 0xCCA0F8u);
    word4 = 0xCDA010u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCA102u);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCA890
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCA890(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word4 = 0x41DD20u;
    word8 = 0x415270u;
    wordC = 0x12u;
    word10 = 8;
    word14 = 0xE18DC0u;
    enter(c, entry - 0x14, 0xBF7CD1u, 0xCCA8A8u);
    word4 = 0xCDA3F0u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCA8B2u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCA0E0, "lanec_shared", "sub_CCA0E0", enter_CCA0E0},
    {0xCCA890, "lanec_shared", "sub_CCA890", enter_CCA890},
};
const bool installed = install(rows);
}  // namespace
}
