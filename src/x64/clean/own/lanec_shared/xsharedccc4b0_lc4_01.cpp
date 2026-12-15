// xsharedccc4b0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccc4b0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccc4b0_lc4 {
namespace {
// CCC4B0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCC4B0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCDB4D0u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCC4BAu);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCC4B0, "lanec_shared", "sub_CCC4B0", enter_CCC4B0},
};
const bool installed = install(rows);
}  // namespace
}
