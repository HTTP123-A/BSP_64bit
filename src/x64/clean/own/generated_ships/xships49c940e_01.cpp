// xships49c940e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships49c940e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships49c940e {
namespace {
// 49C940
s32 PointAnnouncement_Create_Provisional(PointAnnouncement* self, s32 arg1, s32 arg2, s32 arg3) {
    if (arg3 >= 0) {
        auto* allocate2 = as<PointAnnouncement>(allocate(48u));
        if (allocate2) return exe::PointAnnouncement_Construct_Provisional(allocate2, self->field_8, arg1, arg2, arg3);
    }
    return 0;
}

// 49CD60
Object_3* function_49CD60(Object_2* self, Object_3* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        const s32 result = exe::function_499CA0(arg5, self->field_8, arg3);
        exe::function_4914A0(result, self->field_8, self, object);
        self->field_8 = result;
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 49E3E0
s32 function_49E3E0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_Construct_VectorCopy(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 16 + arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_PointAnnouncement_Create_Provisional), "auto_ships", "PointAnnouncement_Create_Provisional", GAME_MEMBER(PointAnnouncement_Create_Provisional)},
    {EXE_ROW(fn::ships::fn_49CD60), "auto_ships", "function_49CD60", GAME_MEMBER(function_49CD60)},
    {EXE_ROW(fn::ships::fn_49E3E0), "auto_ships", "function_49E3E0", GAME_MEMBER(function_49E3E0)},
};
extern "C" const x32::Fn k3a_0049CD60 = GAME_MEMBER(function_49CD60); extern "C" void k3_0049CD60(x32::Cpu& c) { k3a_0049CD60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0049E3E0 = GAME_MEMBER(function_49E3E0); extern "C" void k3_0049E3E0(x32::Cpu& c) { k3a_0049E3E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
