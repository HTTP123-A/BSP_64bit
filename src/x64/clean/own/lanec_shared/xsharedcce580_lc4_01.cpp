// xsharedcce580_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcce580_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcce580_lc4 {
namespace {
// CCE580
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE580(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08F08u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08F0Cu) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCE5A1u);  // CommandList_Append
    word4 = 0xCDC720u;
    memory<u32>(0xE08F08u) = 0xCFB3CCu;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCE5B5u);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCE5C0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE5C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08F10u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08F14u) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCE5E1u);  // CommandList_Append
    word4 = 0xCDC760u;
    memory<u32>(0xE08F10u) = 0xCFB3E0u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCE5F5u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCE580, "lanec_shared", "sub_CCE580", enter_CCE580},
    {0xCCE5C0, "lanec_shared", "sub_CCE5C0", enter_CCE5C0},
};
const bool installed = install(rows);
}  // namespace
}
