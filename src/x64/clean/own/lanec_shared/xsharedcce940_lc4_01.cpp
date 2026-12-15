// xsharedcce940_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcce940_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcce940_lc4 {
namespace {
// CCE940
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE940(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08F80u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08F84u) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCE961u);  // CommandList_Append
    word4 = 0xCDCAE0u;
    memory<u32>(0xE08F80u) = 0xCFB63Cu;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCE975u);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCE980
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE980(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08F88u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08F8Cu) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCE9A1u);  // CommandList_Append
    word4 = 0xCDCB20u;
    memory<u32>(0xE08F88u) = 0xCFB5A4u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCE9B5u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCE940, "lanec_shared", "sub_CCE940", enter_CCE940},
    {0xCCE980, "lanec_shared", "sub_CCE980", enter_CCE980},
};
const bool installed = install(rows);
}  // namespace
}
