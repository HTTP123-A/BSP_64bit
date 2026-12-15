// xsharedccea80_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccea80_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccea80_lc4 {
namespace {
// CCEA80
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCEA80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08FA8u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08FACu) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCEAA1u);  // CommandList_Append
    word4 = 0xCDCC20u;
    memory<u32>(0xE08FA8u) = 0xCFB61Cu;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCEAB5u);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCEAC0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCEAC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08FB0u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08FB4u) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCEAE1u);  // CommandList_Append
    word4 = 0xCDCC60u;
    memory<u32>(0xE08FB0u) = 0xCFB660u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCEAF5u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCEA80, "lanec_shared", "sub_CCEA80", enter_CCEA80},
    {0xCCEAC0, "lanec_shared", "sub_CCEAC0", enter_CCEAC0},
};
const bool installed = install(rows);
}  // namespace
}
