// xsharedcce780_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcce780_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcce780_lc4 {
namespace {
// CCE780
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE780(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08F48u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08F4Cu) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCE7A1u);  // CommandList_Append
    word4 = 0xCDC920u;
    memory<u32>(0xE08F48u) = 0xCFB4A0u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCE7B5u);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCE7C0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE7C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08F50u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08F54u) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCE7E1u);  // CommandList_Append
    word4 = 0xCDC960u;
    memory<u32>(0xE08F50u) = 0xCFB4D8u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCE7F5u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCE780, "lanec_shared", "sub_CCE780", enter_CCE780},
    {0xCCE7C0, "lanec_shared", "sub_CCE7C0", enter_CCE7C0},
};
const bool installed = install(rows);
}  // namespace
}
