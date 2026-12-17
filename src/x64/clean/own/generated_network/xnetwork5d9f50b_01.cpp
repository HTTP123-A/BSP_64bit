// xnetwork5d9f50b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5d9f50b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork5d9f50b {
namespace {
// 5D9F50
// to be polished: plain form, because: plain form asked for
void enter_5D9F50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    enter(c, entry, game::exe::fn::network::BSP_MultiGameLobby_SelectedPlayerSlot, game::exe::fn::network::BSP_MultiGameLobby_RequestSelectedSlot + 0x5);  // MultiGameLobby_SelectedPlayerSlot
    if (eax == 0) goto at5D9F86;
    word4 = esi;
    esi = memory<u32>(game::exe::var::theGame);
    edx = memory<u32>(esi + 0x18EC);
    if (s32(edx) < 0) goto at5D9F78;
    if (s32(edx) > 7) goto at5D9F78;
    edx = memory<u32>(esi + edx * 4 + 0x18CC);
    goto at5D9F7A;
at5D9F78:
    edx = 0;
at5D9F7A:
    { const u32 left = eax, right = edx, result = u32(left - right); zero = result == 0; }
    esi = word4;
    if (zero) goto at5D9F86;
    ecx = eax;
    { leaveTo(c, entry, game::exe::fn::network::BSP_MultiGameLobby_ConfirmKickPlayer); return; }  // MultiGameLobby_ConfirmKickPlayer
at5D9F86:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_MultiGameLobby_RequestSelectedSlot), "auto_network", "MultiGameLobby_RequestSelectedSlot", enter_5D9F50},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005D9F50 = &::game::xnetwork5d9f50b::enter_5D9F50; extern "C" void k3_005D9F50(x32::Cpu& c) { k3a_005D9F50(c); }   // K3 direct target (batch 6: adapter of this module)
