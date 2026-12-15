// xsharedcce740_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcce740_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcce740_lc4 {
namespace {
// CCE740
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE740(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08F40u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08F44u) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCE761u);  // CommandList_Append
    word4 = 0xCDC8E0u;
    memory<u32>(0xE08F40u) = 0xCFB4BCu;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCE775u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCE740, "lanec_shared", "sub_CCE740", enter_CCE740},
};
const bool installed = install(rows);
}  // namespace
}
