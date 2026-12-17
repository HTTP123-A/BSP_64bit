// xsound93fdf0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound93fdf0e_types.h"

namespace game::xsound93fdf0e {
constexpr u32 kFunction_RefCountedPointerSlot_Destroy = game::exe::fn::other::BSP_RefCountedPointerSlot_Destroy_004c3810;
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_GuiSoundSet = game::exe::var::rdata::guiSoundSetVtable;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_Normal = game::exe::var::text::Normal;   // "Normal"
inline s32& g_F89B34 = global<s32>(game::exe::var::data::soundRequestsSlot);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(game::exe::var::mission::sounds);
namespace exe {
inline s32 SoundSample_ApplySettings_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::sound::BSP_SoundSample_ApplySettings, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 SoundManager_FindTypeByName(Word self, Word a1) { return callVia<s32>(k3_00A7B0A0, game::exe::fn::sound::BSP_SoundManager_FindTypeByName, self, {a1}); }
inline s32 SoundManager_CreateTrackedSound(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A7E490, game::exe::fn::sound::BSP_SoundManager_CreateTrackedSound, self, {a1, a2, a3, a4, a5}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 Gun_SetControlledAudioMix(Word self, Word a1) { return callVia<s32>(k3_0072B540, game::exe::fn::weapons::BSP_Gun_SetControlledAudioMix, self, {a1}); }
inline s32 SoundSampleParameters_Resize(Word self, Word a1) { return callVia<s32>(k3_0093F950, game::exe::fn::sound::BSP_SoundSampleParameters_Resize, self, {a1}); }
inline s32 SoundSampleParameters_Assign(Word self, Word a1) { return callVia<s32>(k3_0093FD00, game::exe::fn::sound::BSP_SoundSampleParameters_Assign, self, {a1}); }
inline SoundSampleOptions* SoundSampleOptions_CopyConstruct(Word self, Word a1) { return callVia<SoundSampleOptions*>(k3_0093FDF0, game::exe::fn::sound::BSP_SoundSampleOptions_CopyConstruct, self, {a1}); }
}
}
