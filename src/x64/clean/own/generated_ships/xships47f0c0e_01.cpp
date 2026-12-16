// xships47f0c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships47f0c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships47f0c0e {
namespace {
// 47F0C0
Record18* Record18_Copy(Record18* self, Object_2* object) {
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = object->field_14;
    self->field_18 = object->field_18;
    self->field_1C = object->field_1C;
    self->field_20 = object->field_20;
    self->field_24 = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    self->field_30 = object->field_30;
    self->field_34 = object->field_34;
    self->field_38 = object->field_38;
    self->field_3C = object->field_3C;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Record18_Copy_0047f0c0), "auto_ships", "Record18_Copy", GAME_MEMBER(Record18_Copy)},
};
extern "C" const x32::Fn k3a_0047F0C0 = GAME_MEMBER(Record18_Copy); extern "C" void k3_0047F0C0(x32::Cpu& c) { k3a_0047F0C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
