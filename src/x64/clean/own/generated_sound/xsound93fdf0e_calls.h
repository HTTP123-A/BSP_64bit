// xsound93fdf0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound93fdf0e_types.h"

namespace game::xsound93fdf0e {
constexpr u32 kFunction_RefCountedPointerSlot_Destroy = 0x4C3810;
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_GuiSoundSet = 0xD198F8;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_Normal = 0xCECD20;   // "Normal"
inline s32& g_F89B34 = global<s32>(0xF89B34);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(0xF8BBD8);
namespace exe {
inline s32 SoundSample_ApplySettings_placed(Word self, const void* arguments) { return callPlaced<s32>(0xA83120, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 SoundManager_FindTypeByName(Word self, Word a1) { return callVia<s32>(k3_00A7B0A0, 0xA7B0A0, self, {a1}); }
inline s32 SoundManager_CreateTrackedSound(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA7E490, self, {a1, a2, a3, a4, a5}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 Gun_SetControlledAudioMix(Word self, Word a1) { return callVia<s32>(k3_0072B540, 0x72B540, self, {a1}); }
inline s32 SoundSampleParameters_Resize(Word self, Word a1) { return call<s32>(0x93F950, self, {a1}); }
inline s32 SoundSampleParameters_Assign(Word self, Word a1) { return callVia<s32>(k3_0093FD00, 0x93FD00, self, {a1}); }
inline SoundSampleOptions* SoundSampleOptions_CopyConstruct(Word self, Word a1) { return callVia<SoundSampleOptions*>(k3_0093FDF0, 0x93FDF0, self, {a1}); }
}
}
