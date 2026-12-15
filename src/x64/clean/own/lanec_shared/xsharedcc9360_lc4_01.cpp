// xsharedcc9360_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcc9360_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcc9360_lc4 {
namespace {
// CC9360
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC9360(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = 0xE18514u;
    enter(c, entry, 0x411050u, 0xCC936Au);  // EnumNodePool_Construct14h
    word4 = 0xCD9740u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCC9374u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCC9360, "lanec_shared", "sub_CC9360", enter_CC9360},
};
const bool installed = install(rows);
}  // namespace
}
