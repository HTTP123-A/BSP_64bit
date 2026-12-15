// xsharedcd04c0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd04c0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd04c0_lc4 {
namespace {
// CD04C0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD04C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = 0xF871A0u;
    enter(c, entry, 0x780830u, 0xCD04CAu);  // SessionDeferred_CreateHead
    word4 = 0xCDD8F0u;
    memory<u32>(0xF871A4u) = eax;
    memory<u32>(0xF871A8u) = 0;
    enter(c, entry - 4, 0xBF6FF5u, 0xCD04E3u);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CD0B50
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD0B50(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCDDC20u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCD0B5Au);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCD04C0, "lanec_shared", "sub_CD04C0", enter_CD04C0},
    {0xCD0B50, "lanec_shared", "sub_CD0B50", enter_CD0B50},
};
const bool installed = install(rows);
}  // namespace
}
