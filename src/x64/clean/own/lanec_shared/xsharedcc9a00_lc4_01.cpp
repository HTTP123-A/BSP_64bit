// xsharedcc9a00_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcc9a00_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcc9a00_lc4 {
namespace {
// CC9A00
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC9A00(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCD9BA0u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCC9A0Au);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CC9A10
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC9A10(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCD9BE0u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCC9A1Au);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCC9A00, "lanec_shared", "sub_CC9A00", enter_CC9A00},
    {0xCC9A10, "lanec_shared", "sub_CC9A10", enter_CC9A10},
};
const bool installed = install(rows);
}  // namespace
}
