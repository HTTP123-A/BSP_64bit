// xsounda85c00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda85c00e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda85c00e {
namespace {
// A85C00
void SoundStream_RequestFade(SoundStream* self) {
    if (self->field_20 - 1 <= 1u) {
        self->field_A = 1;
        self->field_B = 0;
    }
}

// A85C20
void SoundStream_RequestFadeIn(SoundStream* self) {
    if (self->field_20 <= 2u && self->field_A == 0) {
        self->field_B = 1;
        self->field_C = 0.0f;
    }
}

// A864F0
void SoundStream_SetGain(SoundStream* self, float gain) {
    self->field_14 = gain;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_SoundStream_RequestFade), "auto_sound", "SoundStream_RequestFade", GAME_MEMBER(SoundStream_RequestFade)},
    {EXE_ROW(fn::files::BSP_SoundStream_RequestFadeIn), "auto_sound", "SoundStream_RequestFadeIn", GAME_MEMBER(SoundStream_RequestFadeIn)},
    {EXE_ROW(fn::files::BSP_SoundStream_SetGain), "auto_sound", "SoundStream_SetGain", GAME_MEMBER(SoundStream_SetGain)},
};
extern "C" const x32::Fn k3a_00A85C00 = GAME_MEMBER(SoundStream_RequestFade); extern "C" void k3_00A85C00(x32::Cpu& c) { k3a_00A85C00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A85C20 = GAME_MEMBER(SoundStream_RequestFadeIn); extern "C" void k3_00A85C20(x32::Cpu& c) { k3a_00A85C20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A864F0 = GAME_MEMBER(SoundStream_SetGain); extern "C" void k3_00A864F0(x32::Cpu& c) { k3a_00A864F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
