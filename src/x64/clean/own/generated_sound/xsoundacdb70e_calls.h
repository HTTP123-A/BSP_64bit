// xsoundacdb70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsoundacdb70e_types.h"

namespace game::xsoundacdb70e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_GuiSound = game::exe::var::rdata::rdata_D5CFD0;   // table of functions
constexpr u32 kText_Category = game::exe::var::text::Category;   // "Category"
constexpr u32 kText_SoundEfx = game::exe::var::text::SoundEfx;   // "SoundEfx"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(game::exe::var::mission::sounds);
inline Ref<SoundSampleCache>& g_F8BBE8 = global<Ref<SoundSampleCache>>(game::exe::var::data::soundSamples);
namespace exe {
inline s32 SoundManager_FindClassByName(Word self, Word a1) { return callVia<s32>(k3_00A7ACF0, game::exe::fn::mission::findSoundClass, self, {a1}); }
inline Ref<Object_7>* SoundSampleCache_AcquireByName(Word self, Word a1, Word a2) { return callVia<Ref<Object_7>*>(k3_00A83FD0, game::exe::fn::sound::BSP_SoundSampleCache_AcquireByName, self, {a1, a2}); }
inline s32 UIContext_Construct(Word self, Word a1) { return callVia<s32>(k3_00AA9390, game::exe::fn::menu::constructWidget, self, {a1}); }
inline s32 GuiWidget_DestroyBase(Word self) { return callVia<s32>(k3_00AA9730, game::exe::fn::menu::destroyWidget, self); }
inline s32 GuiWidget_ReadPropertiesAndChildren(Word self, Word a1) { return callVia<s32>(k3_00AAA710, game::exe::fn::menu::readWidget, self, {a1}); }
inline s32 GuiSoundPool_Free(Word self, Word a1) { return callVia<s32>(k3_00ACD3B0, game::exe::fn::hud::BSP_GuiSoundPool_Free, self, {a1}); }
inline s32 GuiSoundRefPtr_CopyAssign(Word self, Word edx_) { return callRegistersVia<s32>(k3_00ACD8E0, game::exe::fn::hud::BSP_GuiSoundRefPtr_CopyAssign_00acd8e0, self, edx_); }
inline s32 GuiSound_Assign(Word self, Word edx_) { return callRegistersVia<s32>(k3_00ACD9E0, game::exe::fn::hud::BSP_GuiSound_Assign, self, edx_); }
inline s32 GuiSound_Destroy(Word self) { return callVia<s32>(k3_00ACDC40, game::exe::fn::hud::BSP_GuiSound_Destroy, self); }
inline s32 PointerVector_Count(Word self) { return callVia<s32>(k3_00BCF910, game::exe::fn::other::BSP_PointerVector_Count, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
}
}
