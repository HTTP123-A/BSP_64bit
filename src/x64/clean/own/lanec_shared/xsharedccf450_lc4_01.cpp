// xsharedccf450_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccf450_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccf450_lc4 {
namespace {
// CCF450
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCF450(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = 0xE19B14u;
    enter(c, entry, 0x70AE10u, 0xCCF45Au);  // FlagPool_Construct
    word4 = 0xCDD170u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCF464u);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCF6F0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCF6F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    if (memory<u8>(0xE19B50u) != 0) goto atCCF73E;
    ecx = 0x1090210u;
    memory<u8>(0xE19B50u) = u8(1);
    memory<u32>(0xE19B60u) = 0xCFD858u;  // "MNote"
    enter(c, entry, 0xB869C0u, 0xCCF714u);  // InitializeSceneResource_00b869c0
    eax = memory<u32>(0x1090210u);
    ecx = memory<u32>(0x1090214u);
    memory<u32>(0xE19B58u) = eax;
    memory<u32>(0xE19B5Cu) = ecx;
    enter(c, entry, 0x6FAC20u, 0xCCF72Fu);  // TypeId_GetCounterSingleton
    ecx = memory<u32>(eax + 4);
    edx = ecx + 1;
    memory<u32>(eax + 4) = edx;
    memory<u32>(0xE19B54u) = ecx;
atCCF73E:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCF450, "lanec_shared", "sub_CCF450", enter_CCF450},
    {0xCCF6F0, "lanec_shared", "sub_CCF6F0", enter_CCF6F0},
};
const bool installed = install(rows);
}  // namespace
}
