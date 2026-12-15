// xships82e280e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships82e280e_calls.h"

namespace game::xships82e280e {
namespace {
// 82E280
void ShipIdleRecord_Destruct(ShipIdleRecord* self) {
    auto* child_4 = self->field_C.field_4.get();
    auto* object = &self->field_C;
    u32 local[2]{};
    exe::STL_StringScalarTree_EraseRange_N1C(object, local, object, *child_4, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    auto* child_42 = self->field_4.get();
    exe::function_492A00(self, local, self, *child_42, self, child_42);
    exe::free(self->field_4);
    self->field_4.address = 0;
    self->field_8 = 0;
}

x32::Rep rows[] = {
    {0x82E280, "auto_ships", "ShipIdleRecord_Destruct", GAME_MEMBER(ShipIdleRecord_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
