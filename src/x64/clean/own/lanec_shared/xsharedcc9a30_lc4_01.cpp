// xsharedcc9a30_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcc9a30_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcc9a30_lc4 {
namespace {
// CC9A30
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC9A30(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCD9C20u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCC9A3Au);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CC9A40
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC9A40(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCD9B20u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCC9A4Au);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCC9A30, "lanec_shared", "sub_CC9A30", enter_CC9A30},
    {0xCC9A40, "lanec_shared", "sub_CC9A40", enter_CC9A40},
};
const bool installed = install(rows);
}  // namespace
}
