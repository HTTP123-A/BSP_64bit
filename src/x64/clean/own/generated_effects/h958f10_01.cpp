// by hand: fix_network, 15.12.2026; the judge: proven
#include "h958f10_calls.h"

namespace game::h958f10 {
namespace {
// 958F10
Object_2* function_958F10(Object_1* self, Object_2* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (arg3 != arg5) self->field_8 = exe::function_955030(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

x32::Rep rows[] = {
    {0x958F10, "auto_effects", "function_958F10", GAME_MEMBER(function_958F10)},
};
const bool installed = install(rows);
}  // namespace
}
