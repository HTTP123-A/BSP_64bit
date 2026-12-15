// by hand: fix_ai, 15.12.2026; the judge: proven
#include "ha169f0_calls.h"

namespace game::ha169f0 {
namespace {
// A169F0
Object_1* function_A169F0(Object_1* self, u32 count, const Object_1* value, u32, u32, u32) {
    for (; count != 0; --count, ++self) {
        if (!self) continue;
        for (s32 i = 0; i < 7; ++i) self->words[i] = value->words[i];        // one after the other: value may stand in the range
    }
    return self;
}

x32::Rep rows[] = {
    {0xA169F0, "auto_ai", "function_A169F0", GAME_REGISTERS(function_A169F0)},
};
const bool installed = install(rows);
}  // namespace
}
