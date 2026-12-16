// xweapons8f0380e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons8f0380e_calls.h"

namespace game::xweapons8f0380e {
namespace {
// 8F0380
void ReferencePayload_ResetOwnedPointer(ReferencePayload* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) {
        exe::free(value_4);
        self->field_4 = 0;
    }
    self->field_0 = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::ReferencePayload_ResetOwnedPointer), "auto_weapons", "ReferencePayload_ResetOwnedPointer", GAME_MEMBER(ReferencePayload_ResetOwnedPointer)},
};
const bool installed = install(rows);
}  // namespace
}
