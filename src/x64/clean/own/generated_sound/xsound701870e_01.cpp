// xsound701870e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound701870e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound701870e {
namespace {
// 701870
void AlternateVoice_SetNamedVolume(AlternateVoice* self, void* to, float x2) {
    auto* object = &self->field_8;
    s32 value = 2;
    for (;;) {
        exe::StreamedDialogManager_SetChannelVolumeByName(object->streamedDialogManager_0, to, x2);
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

// 702130
void VoiceSlot_SetVolume(VoiceSlot* self, float volume) {
    auto* child_8 = self->field_8.get();
    if (child_8) {
        const float x = !(0.0f > volume) ? (!(volume > 1.0f) ? volume : 1.0f) : 0.0f;
        child_8->field_24 = x;
        child_8->field_14 = 1;
    }
    if (self->words != 1) {
        exe::AlternateVoice_SetNamedVolume(g_F8BBCC, &self->field_C, volume);
        return;
    }
    auto* child_4 = self->field_4.get();
    if (0.0f > volume) {
        child_4->field_24 = 0.0f;
        child_4->field_14 = 1;
        return;
    }
    if (volume > 1.0f) volume = 1.0f;
    child_4->field_24 = volume;
    child_4->field_14 = 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_AlternateVoice_SetNamedVolume), "auto_sound", "AlternateVoice_SetNamedVolume", GAME_MEMBER(AlternateVoice_SetNamedVolume)},
    {EXE_ROW(fn::sound::BSP_VoiceSlot_SetVolume), "auto_sound", "VoiceSlot_SetVolume", GAME_MEMBER(VoiceSlot_SetVolume)},
};
extern "C" const x32::Fn k3a_00701870 = GAME_MEMBER(AlternateVoice_SetNamedVolume); extern "C" void k3_00701870(x32::Cpu& c) { k3a_00701870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00702130 = GAME_MEMBER(VoiceSlot_SetVolume); extern "C" void k3_00702130(x32::Cpu& c) { k3a_00702130(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
