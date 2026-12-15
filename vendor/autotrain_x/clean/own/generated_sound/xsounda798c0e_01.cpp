// xsounda798c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda798c0e_calls.h"

namespace game::xsounda798c0e {
namespace {
// A798C0
void Sound_SetStartTimer(Sound* self, float x1) {
    if (!(x1 > 0.0f)) {
        self->field_3C = 0.0f;
        self->field_38 = 0;
        return;
    }
    self->field_3C = x1;
    self->field_38 = 1;
}

// A79910
s32 SoundSystem_GetResourceOwner(SoundSystem* self) {
    return self->field_54;
}

x32::Rep rows[] = {
    {0xA798C0, "auto_sound", "Sound_SetStartTimer", GAME_MEMBER(Sound_SetStartTimer)},
    {0xA79910, "auto_sound", "SoundSystem_GetResourceOwner", GAME_MEMBER(SoundSystem_GetResourceOwner)},
};
const bool installed = install(rows);
}  // namespace
}
