// by hand: fix_network, 15.12.2026; the judge: proven
#include "ha39550_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ha39550 {
namespace {
// A39550
void function_A39550(BSP* self) {
    self->model = kTable_BSP;
    exe::cNetworkConsole_CloseSockets(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_A39550), "auto_network", "function_A39550", GAME_MEMBER(function_A39550)},
};
extern "C" const x32::Fn k3a_00A39550 = GAME_MEMBER(function_A39550); extern "C" void k3_00A39550(x32::Cpu& c) { k3a_00A39550(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
