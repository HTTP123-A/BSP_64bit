// xnetwork5da530b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5da530b_calls.h"
#include "../auto/plain_support.h"

namespace game::xnetwork5da530b {
namespace {
// 5DA530
// to be polished: plain form, because: plain form asked for
void enter_5DA530(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = edi;
    edi = ecx;
    if (memory<u32>(edi + 0x2F0) == 0xFFFFFFFFu) goto at5DA5F8;
    word8 = ebx;
    ebx = memory<u32>(edi + 0x2F4);
    if (ebx == 0xFFFFFFFFu) goto at5DA5F7;
    wordC = esi;
    enter(c, entry - 0xC, 0x5D5160u, 0x5DA556u);
    esi = eax;
    ecx = memory<u32>(esi + 8);
    esi += 4;
    if (ecx == 0) goto at5DA56E;
    eax = memory<u32>(esi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (ebx < eax) goto at5DA573;
at5DA56E:
    enter(c, entry - 0xC, 0xBF6713u, 0x5DA573u);  // LIBCRT_unmatched_00bf6713
at5DA573:
    eax = memory<u32>(esi + 4);
    eax = eax + ebx * 8;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto at5DA585;
    eax = 0xE19605u;
at5DA585:
    ecx = memory<u32>(0xE188A8u);
    word10 = eax;
    enter(c, entry - 0x10, 0x4C8950u, 0x5DA591u);  // Game_SetCommandLineText
    ebx = memory<u32>(edi + 0x2F4);
    ecx = edi;
    enter(c, entry - 0xC, 0x5D5160u, 0x5DA59Eu);
    esi = eax;
    ecx = memory<u32>(esi + 8);
    esi += 4;
    if (ecx == 0) goto at5DA5B6;
    eax = memory<u32>(esi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (ebx < eax) goto at5DA5BB;
at5DA5B6:
    enter(c, entry - 0xC, 0xBF6713u, 0x5DA5BBu);  // LIBCRT_unmatched_00bf6713
at5DA5BB:
    ecx = memory<u32>(esi + 4);
    esi = ecx + ebx * 8;
    if (esi == 0xE195C4u) goto at5DA5F6;
    edx = memory<u32>(esi);
    word10 = 1;
    word14 = edx;
    ecx = 0xE195C4u;
    enter(c, entry - 0x14, 0x41DD40u, 0x5DA5D8u);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto at5DA5F6;
    eax = memory<u32>(0xE195C4u);
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(0xE195C8u);
    word10 = eax;
    word14 = ecx;
    word18 = edx;
    enter(c, entry - 0x18, 0xBF7680u, 0x5DA5F3u);  // _memcpy
at5DA5F6:
    esi = wordC;
at5DA5F7:
    ebx = word8;
at5DA5F8:
    eax = memory<u32>(0xE19594u);
    ecx = memory<u32>(0xE188A8u);
    word8 = eax;
    enter(c, entry - 8, 0x4C6890u, 0x5DA609u);  // Game_SelectSceneRecord
    ecx = memory<u32>(0xE188A8u);
    enter(c, entry - 4, 0x4BCA50u, 0x5DA614u);  // Game_GetEffectiveGameMode
    word8 = eax;
    ecx = edi;
    enter(c, entry - 8, 0x5D9C50u, 0x5DA61Cu);  // MultiGameLobby_SelectedMapNumberMask
    ecx = memory<u32>(edi + 0x2C8);
    memory<u32>(edi + 0x2C4) = edx;
    edx = memory<u32>(edi + 0x2CC);
    edx |= memory<u32>(edi + 0x2C4);
    memory<u32>(edi + 0x2C0) = eax;
    ecx |= eax;
    eax = memory<u32>(0xE188A8u);
    memory<u32>(eax + 0x2060) = ecx;
    ecx = memory<u32>(0xE188A8u);
    memory<u32>(ecx + 0x2064) = edx;
    enter(c, entry - 4, 0x5D62B0u, 0x5DA658u);  // MultiGameLobby_ApplySettings
    memory<u32>(edi + 0x10) = 1;
    ecx = edi;
    edi = word4;
    { leaveTo(c, entry, 0x5DA210u); return; }  // MultiGameLobby_ConfirmLeave
}

x32::Rep rows[] = {
    {0x5DA530, "auto_network", "MultiGameLobby_ApplySelectedMap", enter_5DA530},
};
const bool installed = install(rows);
}  // namespace
}
