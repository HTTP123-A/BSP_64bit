// by hand: fix_network, 15.12.2026; the judge: proven
#include "function_958f10_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::effects_function_958f10 {
namespace {
// 958F10
Object_2* function_958F10(Object_1* self, Object_2* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (arg3 != arg5) self->field_8 = exe::function_955030(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::fn_958F10), "effects_function_958f10", "function_958F10", GAME_MEMBER(function_958F10)},
};
extern "C" const x32::Fn k3a_00958F10 = GAME_MEMBER(function_958F10); extern "C" void k3_00958F10(x32::Cpu& c) { k3a_00958F10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
