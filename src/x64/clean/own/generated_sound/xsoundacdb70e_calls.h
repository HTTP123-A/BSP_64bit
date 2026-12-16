// xsoundacdb70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsoundacdb70e_types.h"

namespace game::xsoundacdb70e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_GuiSound = 0xD5CFD0;   // table of functions
constexpr u32 kText_Category = 0xCFD924;   // "Category"
constexpr u32 kText_SoundEfx = 0xD1AC14;   // "SoundEfx"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(0xF8BBD8);
inline Ref<SoundSampleCache>& g_F8BBE8 = global<Ref<SoundSampleCache>>(0xF8BBE8);
namespace exe {
inline s32 SoundManager_FindClassByName(Word self, Word a1) { return callVia<s32>(k3_00A7ACF0, 0xA7ACF0, self, {a1}); }
inline Ref<Object_7>* SoundSampleCache_AcquireByName(Word self, Word a1, Word a2) { return call<Ref<Object_7>*>(0xA83FD0, self, {a1, a2}); }
inline s32 UIContext_Construct(Word self, Word a1) { return callVia<s32>(k3_00AA9390, 0xAA9390, self, {a1}); }
inline s32 GuiWidget_DestroyBase(Word self) { return call<s32>(0xAA9730, self); }
inline s32 GuiWidget_ReadPropertiesAndChildren(Word self, Word a1) { return call<s32>(0xAAA710, self, {a1}); }
inline s32 GuiSoundPool_Free(Word self, Word a1) { return call<s32>(0xACD3B0, self, {a1}); }
inline s32 GuiSoundRefPtr_CopyAssign(Word self, Word edx_) { return callRegistersVia<s32>(k3_00ACD8E0, 0xACD8E0, self, edx_); }
inline s32 GuiSound_Assign(Word self, Word edx_) { return callRegistersVia<s32>(k3_00ACD9E0, 0xACD9E0, self, edx_); }
inline s32 GuiSound_Destroy(Word self) { return callVia<s32>(k3_00ACDC40, 0xACDC40, self); }
inline s32 PointerVector_Count(Word self) { return call<s32>(0xBCF910, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
}
}
