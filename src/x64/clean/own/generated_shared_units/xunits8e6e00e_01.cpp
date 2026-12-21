// xunits8e6e00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xunits8e6e00e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout8e6e00e {
namespace {
// 927850
bool UnitHasRoleSlotValue(BSP* self, s32 value) {
    auto* object = &self->field_1AC;
    s32 value2 = 0;
    for (;;) {
        if (object->field_0 == value) return true;
        ++value2;
        object = advance(object, 4);
        if (value2 >= 9) return false;
    }
}

// 9278A0
void UnitSetRole(Landscape* self, s32 arg1) {
    self->field_180 = arg1;
    callVirtual(self, 82 /* SetRoleAvailability */, {511, arg1});
}

// 92D700
Vec3* MotionProxyAngularVelocity(BSP* self, Vec3* to) {
    u32 local[3]{};
    auto* result = exe::function_C31F20(self->field_2C, local);
    to->x = result->x;
    to->y = result->y;
    to->z = result->z;
    return to;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_UnitHasRoleSlotValue), "auto_shared_units", "UnitHasRoleSlotValue", GAME_MEMBER(UnitHasRoleSlotValue)},
    {EXE_ROW(fn::other::BSP_UnitSetRole), "auto_shared_units", "UnitSetRole", GAME_MEMBER(UnitSetRole)},
    {EXE_ROW(fn::other::BSP_MotionProxyAngularVelocity), "auto_shared_units", "MotionProxyAngularVelocity", GAME_MEMBER(MotionProxyAngularVelocity)},
};
extern "C" const x32::Fn k3a_009278A0 = GAME_MEMBER(UnitSetRole); extern "C" void k3_009278A0(x32::Cpu& c) { k3a_009278A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092D700 = GAME_MEMBER(MotionProxyAngularVelocity); extern "C" void k3_0092D700(x32::Cpu& c) { k3a_0092D700(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
