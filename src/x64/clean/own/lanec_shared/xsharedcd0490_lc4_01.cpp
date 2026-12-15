// xsharedcd0490_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd0490_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd0490_lc4 {
namespace {
// CD0490
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD0490(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = 0xF87194u;
    enter(c, entry, 0x4C1630u, 0xCD049Au);
    word4 = 0xCDD8E0u;
    memory<u32>(0xF87198u) = eax;
    memory<u32>(0xF8719Cu) = 0;
    enter(c, entry - 4, 0xBF6FF5u, 0xCD04B3u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCD0490, "lanec_shared", "sub_CD0490", enter_CD0490},
};
const bool installed = install(rows);
}  // namespace
}
