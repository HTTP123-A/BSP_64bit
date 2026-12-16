// xsounda81870e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda81870e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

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
    {EXE_ROW(fn::sound::BSP_SoundSample_GetPcmLength), "auto_sound", "SoundSample_GetPcmLength", GAME_MEMBER(SoundSample_GetPcmLength)},
    {EXE_ROW(fn::sound::BSP_SoundSample_HasFmodSound), "auto_sound", "SoundSample_HasFmodSound", GAME_MEMBER(SoundSample_HasFmodSound)},
};
extern "C" const x32::Fn k3a_00A81870 = GAME_MEMBER(SoundSample_GetPcmLength); extern "C" void k3_00A81870(x32::Cpu& c) { k3a_00A81870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A818C0 = GAME_MEMBER(SoundSample_HasFmodSound); extern "C" void k3_00A818C0(x32::Cpu& c) { k3a_00A818C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
