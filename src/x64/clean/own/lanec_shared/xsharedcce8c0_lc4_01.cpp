// xsharedcce8c0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcce8c0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcce8c0_lc4 {
namespace {
// CCE8C0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE8C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08F70u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08F74u) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCE8E1u);  // CommandList_Append
    word4 = 0xCDCA60u;
    memory<u32>(0xE08F70u) = 0xCFB554u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCE8F5u);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCE900
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE900(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08F78u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08F7Cu) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCE921u);  // CommandList_Append
    word4 = 0xCDCAA0u;
    memory<u32>(0xE08F78u) = 0xCFB590u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCE935u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCE8C0, "lanec_shared", "sub_CCE8C0", enter_CCE8C0},
    {0xCCE900, "lanec_shared", "sub_CCE900", enter_CCE900},
};
const bool installed = install(rows);
}  // namespace
}
