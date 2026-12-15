// xsharedcce4f0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcce4f0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcce4f0_lc4 {
namespace {
// CCE4F0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE4F0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCDCD20u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCE4FAu);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCE540
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE540(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08F00u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08F04u) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCE561u);  // CommandList_Append
    word4 = 0xCDC6E0u;
    memory<u32>(0xE08F00u) = 0xCFB3B8u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCE575u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCE4F0, "lanec_shared", "sub_CCE4F0", enter_CCE4F0},
    {0xCCE540, "lanec_shared", "sub_CCE540", enter_CCE540},
};
const bool installed = install(rows);
}  // namespace
}
