// xsharedcd90a1_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd90a1_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd90a1_lc4 {
namespace {
// CD90A1
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD90A1(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = 0x109DD60u;
    enter(c, entry, 0xBF58D4u, 0xCD90ABu);
    word4 = 0xCE110Eu;
    enter(c, entry - 4, 0xBF6FF5u, 0xCD90B5u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCD90A1, "lanec_shared", "sub_CD90A1", enter_CD90A1},
};
const bool installed = install(rows);
}  // namespace
}
