// xsharedcceb00_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcceb00_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcceb00_lc4 {
namespace {
// CCEB00
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCEB00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08FB8u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08FBCu) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCEB21u);  // CommandList_Append
    word4 = 0xCDCCA0u;
    memory<u32>(0xE08FB8u) = 0xCFB67Cu;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCEB35u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCEB00, "lanec_shared", "sub_CCEB00", enter_CCEB00},
};
const bool installed = install(rows);
}  // namespace
}
