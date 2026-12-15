// by hand: fix_network, 15.12.2026; the judge: proven
#include "h993990_calls.h"

namespace game::h993990 {
namespace {
// 993990
void function_993990(s32 value, s32 extra, u32, u32) {
    s32 value2 = value + 12;
    for (; value != extra; value += 80) {
        as<String>(pointer<void>(value2 - 4))->destroy();
        value2 += 80;
    }
}

x32::Rep rows[] = {
    {0x993990, "auto_network", "function_993990", GAME_REGISTERS(function_993990)},
};
const bool installed = install(rows);
}  // namespace
}
