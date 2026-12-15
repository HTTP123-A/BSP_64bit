// xsharedcd9c20_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd9c20_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd9c20_lc4 {
namespace {
// CD9C20
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9C20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE187A0u);
    if (eax == 0) goto atCD9C32;
    word4 = eax;
    enter(c, entry - 4, 0xBF65ACu, 0xCD9C2Fu);  // _free
atCD9C32:
    memory<u32>(0xE187A0u) = 0;
    memory<u32>(0xE187A4u) = 0;
    memory<u32>(0xE187A8u) = 0;
    c.esp = entry + 4; return;
}

// CD9CA0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9CA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE187DCu);
    if (eax == 0) goto atCD9CB2;
    word4 = eax;
    enter(c, entry - 4, 0xBF65ACu, 0xCD9CAFu);  // _free
atCD9CB2:
    memory<u32>(0xE187DCu) = 0;
    memory<u32>(0xE187E0u) = 0;
    memory<u32>(0xE187E4u) = 0;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCD9C20, "lanec_shared", "sub_CD9C20", enter_CD9C20},
    {0xCD9CA0, "lanec_shared", "sub_CD9CA0", enter_CD9CA0},
};
const bool installed = install(rows);
}  // namespace
}
