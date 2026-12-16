// xships953e60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships953e60e_calls.h"

namespace game::xships953e60e {
namespace {
// 953E60
bool Unit_QueryInferiorFailure(DummyTargetVehicle* self, Object_2* object, u32, u8* to) {
    const s32 value_4 = object->field_4;
    if (value_4 == 0 || exe::stricmp(value_4, kText_InferiorFailure) != 0) return false;
    *to = self->field_720;
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::failure::unitHasFailure), "auto_ships", "Unit_QueryInferiorFailure", GAME_MEMBER(Unit_QueryInferiorFailure)},
};
const bool installed = install(rows);
}  // namespace
}
