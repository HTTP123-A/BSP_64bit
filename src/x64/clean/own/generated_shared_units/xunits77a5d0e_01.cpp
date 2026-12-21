// xunits77a5d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xunits77a5d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout77a5d0e {
namespace {
// 77A5D0
void Unit_ApplyRoleOwnerSlots(Unit* self) {
    const s32 value_0 = self->ownerSlot.field_0;
    auto* object_3 = g_E188A8.get();
    auto* object = &self->ownerSlot;
    if (value_0 == 9 || value_0 == object_3->field_18EC) callVirtual(self, 82, {2, object_3->field_18EC});
    s32 value = 0;
    for (;;) {
        const s32 value_02 = object->field_0;
        if (value_02 < 8) {
            const s32 value_24 = object->field_24;
            if (value_24 < 8 && value_02 != value_24) callVirtual(self, 85, {value, 8});
        }
        ++value;
        object = advance(object, 4);
        if (value >= 9) return;
    }
}


x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Unit_ApplyRoleOwnerSlots), "auto_shared_units", "Unit_ApplyRoleOwnerSlots", GAME_MEMBER(Unit_ApplyRoleOwnerSlots)},
};
extern "C" const x32::Fn k3a_0077A5D0 = GAME_MEMBER(Unit_ApplyRoleOwnerSlots); extern "C" void k3_0077A5D0(x32::Cpu& c) { k3a_0077A5D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
