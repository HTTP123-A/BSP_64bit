// xsharedccbcb0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccbcb0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccbcb0_lc4 {
namespace {
// CCBCB0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCBCB0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCDAEA0u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCBCBAu);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCC060
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCC060(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCDB0A0u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCC06Au);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCBCB0, "lanec_shared", "sub_CCBCB0", enter_CCBCB0},
    {0xCCC060, "lanec_shared", "sub_CCC060", enter_CCC060},
};
const bool installed = install(rows);
}  // namespace
}
