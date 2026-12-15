// xsounda7a460e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7a460e_calls.h"

namespace game::xsounda7a460e {
namespace {
// A7A460
void SoundSystem_SampleFmodMemoryStats(u32) {
    u32 local{};
    u32 local2{};
    exe::function_C2DDEE(&local2, &local);
}

// A7A480
void function_A7A480(SoundManager* self) {
    if (self->field_50 == 0) {
        self->field_50 = 1;
        exe::SoundManager_DirtyClassEntries(self, 65535);
    }
}

// A7A4A0
void function_A7A4A0(SoundManager* self) {
    if (self->field_50 != 0) {
        self->field_50 = 0;
        exe::SoundManager_DirtyClassEntries(self, 65535);
    }
}

x32::Rep rows[] = {
    {0xA7A460, "auto_sound", "SoundSystem_SampleFmodMemoryStats", GAME_STDCALL(SoundSystem_SampleFmodMemoryStats)},
    {0xA7A480, "auto_sound", "function_A7A480", GAME_MEMBER(function_A7A480)},
    {0xA7A4A0, "auto_sound", "function_A7A4A0", GAME_MEMBER(function_A7A4A0)},
};
const bool installed = install(rows);
}  // namespace
}
