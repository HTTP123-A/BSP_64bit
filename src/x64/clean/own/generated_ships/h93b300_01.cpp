// by hand: fix_rest, 15.12.2026; the judge: proven
#include "h93b300_calls.h"

namespace game::h93b300 {
namespace {
// 93B300
void function_93B300(s32 first, s32 end, u32, u32) {
    for (; first != end; first += 16) pointer<String>(first + 4)->destroy();
}

x32::Rep rows[] = {
    {0x93B300, "auto_ships", "function_93B300", GAME_REGISTERS(function_93B300)},
};
const bool installed = install(rows);
}  // namespace
}
