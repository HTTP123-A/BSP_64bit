// xscene6949d0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene6949d0o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene6949d0o {
namespace {
// 6949D0
// to be polished: plain form, because: plain form asked for
void enter_6949D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word4 = ebx;
    word8 = ebp;
    wordC = esi;
    word10 = edi;
    esi = edx;
    edi = ecx;
    enter(c, entry - 0x10, game::exe::fn::shared::lockOfLinks, game::exe::fn::other::BSP_Observer_FindPair + 0xD);  // ObserverLockOwner_Get
    ebx = memory<u32>(eax + 4);
    if (ebx == 0) goto at6949EF;
    word14 = ebx;
    enter(c, entry - 0x14, memory<u32>(game::exe::var::imports::enterCriticalSection), game::exe::fn::other::BSP_Observer_FindPair + 0x1B);
    memory<u32>(ebx + 0x18) += 1;
at6949EF:
    eax = memory<u32>(edi + 8);
    ebp = 0;
    if (eax >= memory<u32>(esi + 8)) goto at694A20;
    eax = memory<u32>(edi + 4);
    ecx = memory<u32>(edi + 8);
    edx = eax;
    ecx = edx + ecx * 4;
    if (eax == ecx) goto at694A49;
    edx = memory<u32>(edi + 8);
    ecx = eax;
    edx = ecx + edx * 4;
at694A10:
    ecx = memory<u32>(eax);
    if (memory<u32>(ecx + 8) == esi) goto at694A47;
    eax += 4;
    if (eax != edx) goto at694A10;
    goto at694A49;
at694A20:
    eax = memory<u32>(esi + 4);
    edx = memory<u32>(esi + 8);
    ecx = eax;
    edx = ecx + edx * 4;
    if (eax == edx) goto at694A49;
    ecx = memory<u32>(esi + 8);
    edx = eax;
    edx = edx + ecx * 4;
at694A37:
    ecx = memory<u32>(eax);
    if (memory<u32>(ecx + 4) == edi) goto at694A47;
    eax += 4;
    if (eax != edx) goto at694A37;
    goto at694A49;
at694A47:
    ebp = ecx;
at694A49:
    if (ebx == 0) goto at694A58;
    memory<u32>(ebx + 0x18) += 0xFFFFFFFFu;
    word14 = ebx;
    enter(c, entry - 0x14, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::other::BSP_Observer_FindPair + 0x88);
at694A58:
    edi = word10;
    esi = wordC;
    eax = ebp;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

// 694AF0
// to be polished: plain form, because: plain form asked for
void enter_694AF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::isWatching;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word18 = ebx;
    word1C = esi;
    word20 = edi;
    edi = edx;
    ebx = ecx;
    enter(c, entry - 0x20, game::exe::fn::shared::lockOfLinks, game::exe::fn::entity::isWatching + 0x24);  // ObserverLockOwner_Get
    esi = memory<u32>(eax + 4);
    { const u32 result = u32(esi); zero = result == 0; }
    word14 = game::exe::var::rdata::rdata_CE37FC;
    word10 = esi;
    if (zero) goto at694B32;
    word24 = esi;
    enter(c, entry - 0x24, memory<u32>(game::exe::var::imports::enterCriticalSection), game::exe::fn::entity::isWatching + 0x3E);
    memory<u32>(esi + 0x18) += 1;
at694B32:
    edx = edi;
    ecx = ebx;
    word4 = 0;
    enter(c, entry - 0x20, game::exe::fn::other::BSP_Observer_FindPair, game::exe::fn::entity::isWatching + 0x53);  // Observer_FindPair
    if (eax == 0) goto at694B6A;
    if (esi == 0) goto at694B56;
    memory<u32>(esi + 0x18) += 0xFFFFFFFFu;
    word24 = esi;
    enter(c, entry - 0x24, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::entity::isWatching + 0x66);
at694B56:
    edi = word20;
    esi = word1C;
    setLow(eax, 1);
    ebx = word18;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
at694B6A:
    if (esi == 0) goto at694B79;
    memory<u32>(esi + 0x18) += 0xFFFFFFFFu;
    word24 = esi;
    enter(c, entry - 0x24, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::entity::isWatching + 0x89);
at694B79:
    ecx = wordC;
    edi = word20;
    esi = word1C;
    setLow(eax, 0);
    ebx = word18;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_Observer_FindPair), "auto_scene", "Observer_FindPair", enter_6949D0},
    {s32(game::exe::fn::entity::isWatching), "auto_scene", "Observer_IsPairRegistered", enter_694AF0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00694AF0 = &::game::xscene6949d0o::enter_694AF0; extern "C" void k3_00694AF0(x32::Cpu& c) { k3a_00694AF0(c); }   // K3 direct target (batch 6: adapter of this module)
