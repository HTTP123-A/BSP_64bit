// xnetworka391a0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka391a0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xnetworka391a0b {
namespace {
// A391A0
void enter_A391A0(Cpu& c) {
    c.esp += 4;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_cNetworkConsole_PumpReceive), "auto_network", "cNetworkConsole_PumpReceive", enter_A391A0},
};
const bool installed = install(rows);
}  // namespace
}
