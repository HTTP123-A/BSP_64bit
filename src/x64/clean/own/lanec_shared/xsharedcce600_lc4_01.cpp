// xsharedcce600_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcce600_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcce600_lc4 {
namespace {
// CCE600
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE600(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08F18u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08F1Cu) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCE621u);  // CommandList_Append
    word4 = 0xCDC7A0u;
    memory<u32>(0xE08F18u) = 0xCFB400u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCE635u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCE600, "lanec_shared", "sub_CCE600", enter_CCE600},
};
const bool installed = install(rows);
}  // namespace
}
