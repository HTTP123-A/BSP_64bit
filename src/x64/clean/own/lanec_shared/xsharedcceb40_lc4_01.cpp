// xsharedcceb40_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcceb40_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcceb40_lc4 {
namespace {
// CCEB40
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCEB40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08FC0u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08FC4u) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCEB61u);  // CommandList_Append
    word4 = 0xCDCCE0u;
    memory<u32>(0xE08FC0u) = 0xCFB570u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCEB75u);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCF3B0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCF3B0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = 0xE19ACCu;
    enter(c, entry, 0x7086C0u, 0xCCF3BAu);  // FishSchoolPool_Construct
    word4 = 0xCDD120u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCF3C4u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCEB40, "lanec_shared", "sub_CCEB40", enter_CCEB40},
    {0xCCF3B0, "lanec_shared", "sub_CCF3B0", enter_CCF3B0},
};
const bool installed = install(rows);
}  // namespace
}
