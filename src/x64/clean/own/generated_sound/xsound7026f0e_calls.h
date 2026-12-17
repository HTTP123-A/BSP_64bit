// xsound7026f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound7026f0e_types.h"

namespace game::xsound7026f0e {
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(game::exe::var::theGame);
inline Ref<Interface>& g_E198C4 = global<Ref<Interface>>(game::exe::var::view);
inline Ref<StreamedDialogManager>& g_F8BBCC = global<Ref<StreamedDialogManager>>(game::exe::var::mission::dialogs);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(game::exe::var::mission::sounds);
namespace exe {
inline bool StreamedDialogManager_IsDialogPlaying(Word self) { return callVia<bool>(k3_00A77730, game::exe::fn::files::BSP_StreamedDialogManager_IsDialogPlaying, self); }
inline s32 StreamedDialogManager_EndDialogStream(Word self) { return callVia<s32>(k3_00A78620, game::exe::fn::files::BSP_StreamedDialogManager_EndDialogStream, self); }
inline s32 SoundManager_PushPopSpeechDuck(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::sound::BSP_SoundManager_PushPopSpeechDuck, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Interface_GetSoundListener(Word self, Word a1, Word a2) { return callVia<s32>(k3_0068A670, game::exe::fn::gameInterface::getSoundListener, self, {a1, a2}); }
inline s32 GunEffectSet_SetMix(Word self, Word a1) { return callVia<s32>(k3_0072AA10, game::exe::fn::gunEffectSet::setMix, self, {a1}); }
inline s32 VoiceMuteTable_Find(Word self, Word a1, Word a2) { return callVia<s32>(k3_007785D0, game::exe::fn::sound::BSP_VoiceMuteTable_Find, self, {a1, a2}); }
inline s32 PlayerRecord_StampVoiceTime(Word self, Word a1) { return callVia<s32>(k3_007F7490, game::exe::fn::sound::BSP_PlayerRecord_StampVoiceTime, self, {a1}); }
}
}
