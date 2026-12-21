// xunits77f090e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xunits77f090e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout77f090e {
namespace {
// 77F2D0
// to polish: 3 places without a name
void Unit_AssignSingleDeviceRole(MParatrooper* self, MParatrooper* mParatrooper) {
    Ref<MParatrooper> local{};
    local.address = addressOf(mParatrooper);
    exe::UnitSetRole(self, local);
    if (callVirtual<bool>(self, 23 /* IsKindOf */, {5}) && !callVirtual<bool>(self, 23 /* IsKindOf */, {28}) && !callVirtual<bool>(self, 23 /* IsKindOf */, {27})) {
        const s32 value_188 = self->field_188;
        if (value_188 != 9) {
            auto* object_2 = g_E188A8.get();
            const s32 value_18EC = object_2->field_18EC;
            if (value_188 != value_18EC && self->field_54 == at<s32>(pointer<u8>(at<s32>(object_2, value_18EC * 4 + 6348)), 40)) {
                local.address = addressOf(self);
                *exe::STL_UnsignedByteMap_Subscript(advance(g_F8A0C4.get(), 212), &local) = 1;
            }
        }
    }
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::Unit_AssignSingleDeviceRole), "auto_shared_units", "Unit_AssignSingleDeviceRole", GAME_MEMBER(Unit_AssignSingleDeviceRole)},
};
const bool installed = install(rows);
}  // namespace
}
