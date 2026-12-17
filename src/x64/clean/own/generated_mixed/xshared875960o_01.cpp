// xshared875960o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared875960o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared875960o {
namespace {
// 876020
// to be polished: plain form, because: plain form asked for
void enter_876020(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::move;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word18 = ebx;
    word1C = esi;
    word20 = edi;
    edi = ecx;
    enter(c, entry - 0x20, game::exe::fn::shared::lockOfTree, game::exe::fn::step::move + 0x22);  // PendingRegistry_Get
    ebx = memory<u32>(eax + 4);
    { const u32 result = u32(ebx); zero = result == 0; }
    word14 = game::exe::var::rdata::rdata_CE37FC;
    word10 = ebx;
    if (zero) goto at876060;
    word24 = ebx;
    enter(c, entry - 0x24, memory<u32>(game::exe::var::imports::enterCriticalSection), game::exe::fn::step::move + 0x3C);
    memory<u32>(ebx + 0x18) += 1;
at876060:
    esi = arg1;
    ecx = memory<u32>(esi + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0;
    if (zero) goto at87607D;
    if (ecx == edi) goto at8760F0;
    word24 = esi;
    enter(c, entry - 0x24, game::exe::fn::other::BSP_TickSubList_UnlinkFromReceiver, game::exe::fn::step::move + 0x5D);  // TickSubList_UnlinkFromReceiver
at87607D:
    memory<u32>(esi + 4) = edi;
    eax = memory<u32>(edi + 0x1C);
    if (eax == 0) goto at87609C;
    ecx = memory<u32>(esi + 0x18);
    ebx = ebx;
at876090:
    if (s32(memory<u32>(eax + 0x18)) > s32(ecx)) goto at8760AA;
    eax = memory<u32>(eax + 0xC);
    if (eax != 0) goto at876090;
at87609C:
    if (memory<u32>(edi + 0x24) == 0) goto at8760D9;
    eax = memory<u32>(edi + 0x20);
    memory<u32>(eax + 0xC) = esi;
    goto at8760DC;
at8760AA:
    eax = memory<u32>(eax + 8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 8) = eax;
    if (zero) goto at8760BF;
    ecx = memory<u32>(eax + 0xC);
    memory<u32>(esi + 0xC) = ecx;
    memory<u32>(eax + 0xC) = esi;
    goto at8760C8;
at8760BF:
    edx = memory<u32>(edi + 0x1C);
    memory<u32>(esi + 0xC) = edx;
    memory<u32>(edi + 0x1C) = esi;
at8760C8:
    eax = memory<u32>(esi + 0xC);
    if (eax == 0) goto at8760D4;
    memory<u32>(eax + 8) = esi;
    goto at8760EC;
at8760D4:
    memory<u32>(edi + 0x20) = esi;
    goto at8760EC;
at8760D9:
    memory<u32>(edi + 0x1C) = esi;
at8760DC:
    ecx = memory<u32>(edi + 0x20);
    memory<u32>(esi + 8) = ecx;
    memory<u32>(edi + 0x20) = esi;
    memory<u32>(esi + 0xC) = 0;
at8760EC:
    memory<u32>(edi + 0x24) += 1;
at8760F0:
    if (ebx == 0) goto at8760FF;
    memory<u32>(ebx + 0x18) += 0xFFFFFFFFu;
    word24 = ebx;
    enter(c, entry - 0x24, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::step::move + 0xDF);
at8760FF:
    ecx = wordC;
    edi = word20;
    esi = word1C;
    ebx = word18;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::step::move), "auto_mixed", "TickSubnode_Reparent", enter_876020},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00876020 = &::game::xshared875960o::enter_876020; extern "C" void k3_00876020(x32::Cpu& c) { k3a_00876020(c); }   // K3 direct target (batch 6: adapter of this module)
