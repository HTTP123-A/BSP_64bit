// xsharedccc530_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccc530_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccc530_lc4 {
namespace {
// CCC530
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCC530(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCDB440u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCC53Au);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCC540
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCC540(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCDB5C0u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCC54Au);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCC530, "lanec_shared", "sub_CCC530", enter_CCC530},
    {0xCCC540, "lanec_shared", "sub_CCC540", enter_CCC540},
};
const bool installed = install(rows);
}  // namespace
}
