// xsound7026f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound7026f0e_types.h"

namespace game::xsound7026f0e {
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(0xE188A8);
inline Ref<Interface>& g_E198C4 = global<Ref<Interface>>(0xE198C4);
inline Ref<StreamedDialogManager>& g_F8BBCC = global<Ref<StreamedDialogManager>>(0xF8BBCC);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(0xF8BBD8);
namespace exe {
inline bool StreamedDialogManager_IsDialogPlaying(Word self) { return callVia<bool>(k3_00A77730, 0xA77730, self); }
inline s32 StreamedDialogManager_EndDialogStream(Word self) { return call<s32>(0xA78620, self); }
inline s32 SoundManager_PushPopSpeechDuck(Word self, Word ebx_, Word a1) { return callWith<s32>(0xA7D120, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Interface_GetSoundListener(Word self, Word a1, Word a2) { return call<s32>(0x68A670, self, {a1, a2}); }
inline s32 GunEffectSet_SetMix(Word self, Word a1) { return callVia<s32>(k3_0072AA10, 0x72AA10, self, {a1}); }
inline s32 VoiceMuteTable_Find(Word self, Word a1, Word a2) { return callVia<s32>(k3_007785D0, 0x7785D0, self, {a1, a2}); }
inline s32 PlayerRecord_StampVoiceTime(Word self, Word a1) { return callVia<s32>(k3_007F7490, 0x7F7490, self, {a1}); }
}
}
