// xsharedcc9cd0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcc9cd0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcc9cd0_lc4 {
namespace {
// CC9CD0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC9CD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = 0xE18A60u;
    enter(c, entry, 0x4C26B0u, 0xCC9CDAu);  // RawTreeNode_Allocate18_004c26b0
    memory<u32>(0xE18A64u) = eax;
    memory<u8>(eax + 0x15) = u8(1);
    eax = memory<u32>(0xE18A64u);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(0xE18A64u);
    memory<u32>(eax) = eax;
    eax = memory<u32>(0xE18A64u);
    memory<u32>(eax + 8) = eax;
    word4 = 0xCD9E80u;
    memory<u32>(0xE18A68u) = 0;
    enter(c, entry - 4, 0xBF6FF5u, 0xCC9D0Eu);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CC9D10
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC9D10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = 0xE18A6Cu;
    enter(c, entry, 0x4C2900u, 0xCC9D1Au);
    memory<u32>(0xE18A70u) = eax;
    memory<u8>(eax + 0x19) = u8(1);
    eax = memory<u32>(0xE18A70u);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(0xE18A70u);
    memory<u32>(eax) = eax;
    eax = memory<u32>(0xE18A70u);
    memory<u32>(eax + 8) = eax;
    word4 = 0xCD9F00u;
    memory<u32>(0xE18A74u) = 0;
    enter(c, entry - 4, 0xBF6FF5u, 0xCC9D4Eu);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCC9CD0, "lanec_shared", "sub_CC9CD0", enter_CC9CD0},
    {0xCC9D10, "lanec_shared", "sub_CC9D10", enter_CC9D10},
};
const bool installed = install(rows);
}  // namespace
}
