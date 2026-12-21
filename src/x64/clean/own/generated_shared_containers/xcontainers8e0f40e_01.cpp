// xcontainers8e0f40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers8e0f40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout8e0f40e {
namespace {
// 8E0F40
s32 Receive28Range_FillAndAdvance(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_8E0CD0(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 28;
}

// 8E0FC0
Object_2* Receive28Vector_EraseRange(Object_1* self, Object_2* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (arg3 != arg5) {
        const s32 result = exe::function_8E09C0(arg5, self->field_8, arg3);
        exe::STL_Receive28Range_Destroy(result, self->field_8, self, object);
        self->field_8 = result;
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_8E0F40), "auto_shared_containers", "Receive28Range_FillAndAdvance", GAME_MEMBER(Receive28Range_FillAndAdvance)},
    {EXE_ROW(fn::network::fn_8E0FC0), "auto_shared_containers", "Receive28Vector_EraseRange", GAME_MEMBER(Receive28Vector_EraseRange)},
};
extern "C" const x32::Fn k3a_008E0F40 = GAME_MEMBER(Receive28Range_FillAndAdvance); extern "C" void k3_008E0F40(x32::Cpu& c) { k3a_008E0F40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E0FC0 = GAME_MEMBER(Receive28Vector_EraseRange); extern "C" void k3_008E0FC0(x32::Cpu& c) { k3a_008E0FC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
