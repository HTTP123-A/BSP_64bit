// xnetworka39500o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka39500o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetworka39500o {
namespace {
// A39500
// to be polished: plain form, because: plain form asked for
void enter_A39500(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    esi = ecx;
    eax = memory<u32>(esi + 0x858);
    if (eax == 0xFFFFFFFFu) goto atA39532;
    ecx = memory<u32>(game::exe::var::data::data_F8ABDC);
    word8 = 0;
    wordC = eax;
    enter(c, entry - 0xC, game::exe::fn::network::BSP_NetworkConsoleSend_ResetForSocket, game::exe::fn::network::BSP_cNetworkConsole_CloseSockets + 0x1C);  // NetworkConsoleSend_ResetForSocket
    eax = memory<u32>(esi + 0x858);
    word8 = eax;
    enter(c, entry - 8, game::exe::fn::net::close_socketsCall, game::exe::fn::network::BSP_cNetworkConsole_CloseSockets + 0x28);  // XSocketClose
    memory<u32>(esi + 0x858) = 0xFFFFFFFFu;
atA39532:
    eax = memory<u32>(esi + 0x85C);
    if (eax == 0xFFFFFFFFu) goto atA3954D;
    word8 = eax;
    enter(c, entry - 8, game::exe::fn::net::close_socketsCall, game::exe::fn::network::BSP_cNetworkConsole_CloseSockets + 0x43);  // XSocketClose
    memory<u32>(esi + 0x85C) = 0xFFFFFFFFu;
atA3954D:
    esi = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_cNetworkConsole_CloseSockets), "auto_network", "cNetworkConsole_CloseSockets", enter_A39500},
};
const bool installed = install(rows);
}  // namespace
}
