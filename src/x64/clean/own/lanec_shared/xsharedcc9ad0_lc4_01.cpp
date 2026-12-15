// xsharedcc9ad0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcc9ad0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcc9ad0_lc4 {
namespace {
// CC9AD0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC9AD0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCD9CA0u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCC9ADAu);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CC9C80
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC9C80(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCD9E00u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCC9C8Au);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCC9AD0, "lanec_shared", "sub_CC9AD0", enter_CC9AD0},
    {0xCC9C80, "lanec_shared", "sub_CC9C80", enter_CC9C80},
};
const bool installed = install(rows);
}  // namespace
}
