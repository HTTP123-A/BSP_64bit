// by hand: fix_network, 15.12.2026; the judge: proven
#include "function_4c8520_calls.h"

namespace game::mission_function_4c8520 {
namespace {
// 4C8520
s32 function_4C8520(Object_1* self) {
    const s32 value_C = self->field_C;
    const s32 value = self->field_10 + value_C;
    const u32 value2 = value - 1;
    u32 value3 = value2 >> 2;
    const s32 value4 = value2 & 3;
    const u32 value_8 = self->field_8;
    if (value_8 <= value3) value3 -= value_8;
    const s32 value5 = self->field_4.get()[s32(value3)] + value4 * 4;
    return value5;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::function_4C8520), "mission_function_4c8520", "function_4C8520", GAME_MEMBER(function_4C8520)},
};
const bool installed = install(rows);
}  // namespace
}
