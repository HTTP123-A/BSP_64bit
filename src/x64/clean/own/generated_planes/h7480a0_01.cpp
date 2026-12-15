// by hand: fix_rest, 15.12.2026; the judge: proven
#include "h7480a0_calls.h"

namespace game::h7480a0 {
namespace {
// 7480A0
void function_7480A0(s32 first, s32 end, u32, u32) {
    for (; first != end; first += 20) pointer<String>(first + 8)->destroy();
}

x32::Rep rows[] = {
    {0x7480A0, "auto_planes", "function_7480A0", GAME_REGISTERS(function_7480A0)},
};
const bool installed = install(rows);
}  // namespace
}
