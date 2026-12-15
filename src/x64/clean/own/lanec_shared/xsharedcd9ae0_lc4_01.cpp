// xsharedcd9ae0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd9ae0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd9ae0_lc4 {
namespace {
// CD9AE0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9AE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE18790u);
    if (eax == 0) goto atCD9AF2;
    word4 = eax;
    enter(c, entry - 4, 0xBF65ACu, 0xCD9AEFu);  // _free
atCD9AF2:
    memory<u32>(0xE18790u) = 0;
    memory<u32>(0xE18794u) = 0;
    memory<u32>(0xE18798u) = 0;
    c.esp = entry + 4; return;
}

// CD9B20
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9B20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE187B0u);
    if (eax == 0) goto atCD9B32;
    word4 = eax;
    enter(c, entry - 4, 0xBF65ACu, 0xCD9B2Fu);  // _free
atCD9B32:
    memory<u32>(0xE187B0u) = 0;
    memory<u32>(0xE187B4u) = 0;
    memory<u32>(0xE187B8u) = 0;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCD9AE0, "lanec_shared", "sub_CD9AE0", enter_CD9AE0},
    {0xCD9B20, "lanec_shared", "sub_CD9B20", enter_CD9B20},
};
const bool installed = install(rows);
}  // namespace
}
