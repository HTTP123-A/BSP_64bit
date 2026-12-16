// xsounda89e80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda89e80e_calls.h"

namespace game::xsounda89e80e {
namespace {
// A89E80
Vec3* SpatialSoundEvent_GetPosition(SpatialSoundEvent* self, Vec3* to) {
    const float velocity78 = self->velocity78;
    const float x_74 = self->field_74;
    to->x = self->field_6C;
    to->y = velocity78;
    to->z = x_74;
    return to;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::SpatialSoundEvent_GetPosition), "auto_sound", "SpatialSoundEvent_GetPosition", GAME_MEMBER(SpatialSoundEvent_GetPosition)},
};
const bool installed = install(rows);
}  // namespace
}
