// xsharedcce800_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcce800_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcce800_lc4 {
namespace {
// CCE800
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE800(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08F58u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08F5Cu) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCE821u);  // CommandList_Append
    word4 = 0xCDC9A0u;
    memory<u32>(0xE08F58u) = 0xCFB4F8u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCE835u);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCE840
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE840(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08F60u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08F64u) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCE861u);  // CommandList_Append
    word4 = 0xCDC9E0u;
    memory<u32>(0xE08F60u) = 0xCFB518u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCE875u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCE800, "lanec_shared", "sub_CCE800", enter_CCE800},
    {0xCCE840, "lanec_shared", "sub_CCE840", enter_CCE840},
};
const bool installed = install(rows);
}  // namespace
}
