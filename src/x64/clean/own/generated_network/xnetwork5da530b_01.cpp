// xnetwork5da530b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5da530b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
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
    enter(c, entry - 0xC, game::exe::fn::network::fn_5D5160, game::exe::fn::network::BSP_MultiGameLobby_ApplySelectedMap + 0x26);
    esi = eax;
    ecx = memory<u32>(esi + 8);
    esi += 4;
    if (ecx == 0) goto at5DA56E;
    eax = memory<u32>(esi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (ebx < eax) goto at5DA573;
at5DA56E:
    enter(c, entry - 0xC, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_MultiGameLobby_ApplySelectedMap + 0x43);  // LIBCRT_unmatched_00bf6713
at5DA573:
    eax = memory<u32>(esi + 4);
    eax = eax + ebx * 8;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto at5DA585;
    eax = game::exe::var::data::emptyDigits;
at5DA585:
    ecx = memory<u32>(game::exe::var::theGame);
    word10 = eax;
    enter(c, entry - 0x10, game::exe::fn::hud::BSP_Game_SetCommandLineText, game::exe::fn::network::BSP_MultiGameLobby_ApplySelectedMap + 0x61);  // Game_SetCommandLineText
    ebx = memory<u32>(edi + 0x2F4);
    ecx = edi;
    enter(c, entry - 0xC, game::exe::fn::network::fn_5D5160, game::exe::fn::network::BSP_MultiGameLobby_ApplySelectedMap + 0x6E);
    esi = eax;
    ecx = memory<u32>(esi + 8);
    esi += 4;
    if (ecx == 0) goto at5DA5B6;
    eax = memory<u32>(esi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (ebx < eax) goto at5DA5BB;
at5DA5B6:
    enter(c, entry - 0xC, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_MultiGameLobby_ApplySelectedMap + 0x8B);  // LIBCRT_unmatched_00bf6713
at5DA5BB:
    ecx = memory<u32>(esi + 4);
    esi = ecx + ebx * 8;
    if (esi == game::exe::var::data::data_E195C4) goto at5DA5F6;
    edx = memory<u32>(esi);
    word10 = 1;
    word14 = edx;
    ecx = game::exe::var::data::data_E195C4;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_MultiGameLobby_ApplySelectedMap + 0xA8);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto at5DA5F6;
    eax = memory<u32>(game::exe::var::data::data_E195C4);
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(game::exe::var::data::data_E195C8);
    word10 = eax;
    word14 = ecx;
    word18 = edx;
    enter(c, entry - 0x18, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_MultiGameLobby_ApplySelectedMap + 0xC3);  // _memcpy
at5DA5F6:
    esi = wordC;
at5DA5F7:
    ebx = word8;
at5DA5F8:
    eax = memory<u32>(game::exe::var::data::data_E19594);
    ecx = memory<u32>(game::exe::var::theGame);
    word8 = eax;
    enter(c, entry - 8, game::exe::fn::other::BSP_Game_SelectSceneRecord, game::exe::fn::network::BSP_MultiGameLobby_ApplySelectedMap + 0xD9);  // Game_SelectSceneRecord
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, entry - 4, game::exe::fn::session::gameMode, game::exe::fn::network::BSP_MultiGameLobby_ApplySelectedMap + 0xE4);  // Game_GetEffectiveGameMode
    word8 = eax;
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::network::BSP_MultiGameLobby_SelectedMapNumberMask, game::exe::fn::network::BSP_MultiGameLobby_ApplySelectedMap + 0xEC);  // MultiGameLobby_SelectedMapNumberMask
    ecx = memory<u32>(edi + 0x2C8);
    memory<u32>(edi + 0x2C4) = edx;
    edx = memory<u32>(edi + 0x2CC);
    edx |= memory<u32>(edi + 0x2C4);
    memory<u32>(edi + 0x2C0) = eax;
    ecx |= eax;
    eax = memory<u32>(game::exe::var::theGame);
    memory<u32>(eax + 0x2060) = ecx;
    ecx = memory<u32>(game::exe::var::theGame);
    memory<u32>(ecx + 0x2064) = edx;
    enter(c, entry - 4, game::exe::fn::network::BSP_MultiGameLobby_ApplySettings, game::exe::fn::network::BSP_MultiGameLobby_ApplySelectedMap + 0x128);  // MultiGameLobby_ApplySettings
    memory<u32>(edi + 0x10) = 1;
    ecx = edi;
    edi = word4;
    { leaveTo(c, entry, game::exe::fn::network::BSP_MultiGameLobby_ConfirmLeave); return; }  // MultiGameLobby_ConfirmLeave
}

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_MultiGameLobby_ApplySelectedMap), "auto_network", "MultiGameLobby_ApplySelectedMap", enter_5DA530},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005DA530 = &::game::xnetwork5da530b::enter_5DA530; extern "C" void k3_005DA530(x32::Cpu& c) { k3a_005DA530(c); }   // K3 direct target (batch 6: adapter of this module)
