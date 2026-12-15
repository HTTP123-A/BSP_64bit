// by hand: like, 15.12.2026; the judge: proven
#include "h421470_calls.h"

namespace game::h421470 {
namespace {
// 421470
void function_421470(s32 value, s32 extra, u32, u32) {
    s32 value2 = value + 8;
    for (; value != extra; value += 20) {
        as<String>(pointer<void>(value2 - 4))->destroy();
        value2 += 20;
    }
}

x32::Rep rows[] = {
    {0x421470, "auto_mission", "function_421470", GAME_REGISTERS(function_421470)},
};
const bool installed = install(rows);
}  // namespace
}
