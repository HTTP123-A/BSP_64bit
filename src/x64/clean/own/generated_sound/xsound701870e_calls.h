// xsound701870e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound701870e_types.h"

namespace game::xsound701870e {
inline Ref<AlternateVoice>& g_F8BBCC = global<Ref<AlternateVoice>>(0xF8BBCC);
namespace exe {
inline s32 StreamedDialogManager_SetChannelVolumeByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A78330, 0xA78330, self, {a1, a2}); }
inline s32 AlternateVoice_SetNamedVolume(Word self, Word a1, Word a2) { return callVia<s32>(k3_00701870, 0x701870, self, {a1, a2}); }
}
}
