// xsharedccc4c0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccc4c0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccc4c0_lc4 {
namespace {
// CCC4C0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCC4C0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCDB520u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCC4CAu);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCC4D0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCC4D0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCDB570u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCC4DAu);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCC4C0, "lanec_shared", "sub_CCC4C0", enter_CCC4C0},
    {0xCCC4D0, "lanec_shared", "sub_CCC4D0", enter_CCC4D0},
};
const bool installed = install(rows);
}  // namespace
}
