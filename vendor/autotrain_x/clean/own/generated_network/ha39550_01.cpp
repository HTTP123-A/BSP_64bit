// by hand: fix_network, 15.12.2026; the judge: proven
#include "ha39550_calls.h"

namespace game::ha39550 {
namespace {
// A39550
void function_A39550(BSP* self) {
    self->model = kTable_BSP;
    exe::cNetworkConsole_CloseSockets(self);
}

x32::Rep rows[] = {
    {0xA39550, "auto_network", "function_A39550", GAME_MEMBER(function_A39550)},
};
const bool installed = install(rows);
}  // namespace
}
