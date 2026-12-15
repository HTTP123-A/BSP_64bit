// xsharedcd907f_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd907f_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd907f_lc4 {
namespace {
// CD907F
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD907F(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = 0x109DCA8u;
    enter(c, entry, 0xBF58D4u, 0xCD9089u);
    word4 = 0xCE10FAu;
    enter(c, entry - 4, 0xBF6FF5u, 0xCD9093u);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CD9095
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9095(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCE1104u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCD909Fu);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCD907F, "lanec_shared", "sub_CD907F", enter_CD907F},
    {0xCD9095, "lanec_shared", "sub_CD9095", enter_CD9095},
};
const bool installed = install(rows);
}  // namespace
}
