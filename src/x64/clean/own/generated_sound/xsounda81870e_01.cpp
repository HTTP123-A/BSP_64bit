// xsounda81870e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda81870e_calls.h"

namespace game::xsounda81870e {
namespace {
// A81870
s32 SoundSample_GetPcmLength(SoundSample* self) {
    return self->data->field_1C;
}

// A818C0
bool SoundSample_HasFmodSound(SoundSample* self) {
    return self->data->field_10 != 0;
}

x32::Rep rows[] = {
    {0xA81870, "auto_sound", "SoundSample_GetPcmLength", GAME_MEMBER(SoundSample_GetPcmLength)},
    {0xA818C0, "auto_sound", "SoundSample_HasFmodSound", GAME_MEMBER(SoundSample_HasFmodSound)},
};
const bool installed = install(rows);
}  // namespace
}
