// xsounda798c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda798c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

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
    {EXE_ROW(fn::sound::Sound_SetStartTimer), "auto_sound", "Sound_SetStartTimer", GAME_MEMBER(Sound_SetStartTimer)},
    {EXE_ROW(fn::files::BSP_SoundSystem_GetResourceOwner), "auto_sound", "SoundSystem_GetResourceOwner", GAME_MEMBER(SoundSystem_GetResourceOwner)},
};
extern "C" const x32::Fn k3a_00A79910 = GAME_MEMBER(SoundSystem_GetResourceOwner); extern "C" void k3_00A79910(x32::Cpu& c) { k3a_00A79910(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
