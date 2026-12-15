// xsound701870e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsound701870e_types.h"

namespace game::xsound701870e {
inline Ref<AlternateVoice>& g_F8BBCC = global<Ref<AlternateVoice>>(0xF8BBCC);
namespace exe {
inline s32 StreamedDialogManager_SetChannelVolumeByName(Word self, Word a1, Word a2) { return call<s32>(0xA78330, self, {a1, a2}); }
inline s32 AlternateVoice_SetNamedVolume(Word self, Word a1, Word a2) { return call<s32>(0x701870, self, {a1, a2}); }
}
}
