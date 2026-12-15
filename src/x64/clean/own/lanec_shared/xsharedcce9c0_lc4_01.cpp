// xsharedcce9c0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcce9c0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcce9c0_lc4 {
namespace {
// CCE9C0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE9C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08F90u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08F94u) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCE9E1u);  // CommandList_Append
    word4 = 0xCDCB60u;
    memory<u32>(0xE08F90u) = 0xCFB5C0u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCE9F5u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCE9C0, "lanec_shared", "sub_CCE9C0", enter_CCE9C0},
};
const bool installed = install(rows);
}  // namespace
}
