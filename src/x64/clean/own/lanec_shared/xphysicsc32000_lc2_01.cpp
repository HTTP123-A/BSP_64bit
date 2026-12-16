// xphysicsc32000_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc32000_lc2_calls.h"

namespace game::xphysicsc32000_lc2 {
namespace {
// C32000
void* Object_FieldAt8Accessor(Object* self) {
    return &self->field_8;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::object::fieldAt8Accessor), "lanec_shared", "Object_FieldAt8Accessor", GAME_MEMBER(Object_FieldAt8Accessor)},
};
const bool installed = install(rows);
}  // namespace
}
