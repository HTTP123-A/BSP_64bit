// xweapons43ebf0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons43ebf0e_calls.h"

namespace game::xweapons43ebf0e {
namespace {
// 43EBF0
void DeviceClassRegistry_UnpublishAndBaseProfile(DeviceClassRegistry* self) {
    g_E17BF4 = 0;
    self->field_0 = kText_A;
}

// 440000
BSP* ref_slot_assign(BSP* self, Ref<Object_3>* to) {
    auto* to2 = (*to).get();
    auto* model = self->model.get();
    if (model != to2) {
        self->model.address = addressOf(to2);
        hold(to2);
        if (model && call<s32>(imported(kImport_InterlockedDecrement), 0, {&model->field_4}) == 0) callVirtual(model, 0);
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::DeviceClassRegistry_UnpublishAndBaseProfile), "auto_weapons", "DeviceClassRegistry_UnpublishAndBaseProfile", GAME_MEMBER(DeviceClassRegistry_UnpublishAndBaseProfile)},
    {EXE_ROW(fn::weapons::ref_slot_assign), "auto_weapons", "ref_slot_assign", GAME_REGISTERS(ref_slot_assign)},
};
const bool installed = install(rows);
}  // namespace
}
