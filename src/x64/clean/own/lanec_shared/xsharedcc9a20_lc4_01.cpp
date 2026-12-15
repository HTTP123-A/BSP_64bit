// xsharedcc9a20_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcc9a20_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcc9a20_lc4 {
namespace {
// CC9A20
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC9A20(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCD9AE0u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCC9A2Au);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCC9A20, "lanec_shared", "sub_CC9A20", enter_CC9A20},
};
const bool installed = install(rows);
}  // namespace
}
