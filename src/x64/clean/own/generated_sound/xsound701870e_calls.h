// xsound701870e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound701870e_types.h"

namespace game::xsound701870e {
inline Ref<AlternateVoice>& g_F8BBCC = global<Ref<AlternateVoice>>(game::exe::var::mission::dialogs);
namespace exe {
inline s32 StreamedDialogManager_SetChannelVolumeByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A78330, game::exe::fn::files::BSP_StreamedDialogManager_SetChannelVolumeByName, self, {a1, a2}); }
inline s32 AlternateVoice_SetNamedVolume(Word self, Word a1, Word a2) { return callVia<s32>(k3_00701870, game::exe::fn::sound::BSP_AlternateVoice_SetNamedVolume, self, {a1, a2}); }
}
}
