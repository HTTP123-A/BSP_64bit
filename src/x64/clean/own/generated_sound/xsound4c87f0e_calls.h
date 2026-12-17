// xsound4c87f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound4c87f0e_types.h"

namespace game::xsound4c87f0e {
constexpr u32 kText_Channel = game::exe::var::text::Channel;   // "Channel"
constexpr u32 kText_FileName = game::exe::var::text::FileName;   // "FileName"
constexpr u32 kText_SoundEffect = game::exe::var::text::SoundEffect;   // "SoundEffect"
constexpr u32 kText_sound_music = game::exe::var::text::sound_music;   // "sound/music/"
inline s32& g_CE2230 = global<s32>(game::exe::var::import::kernel32_Sleep);
inline Ref<FrontEndScreen>& g_E18D48 = global<Ref<FrontEndScreen>>(game::exe::var::moviePlayer);
inline Ref<Interface>& g_E198C4 = global<Ref<Interface>>(game::exe::var::view);
inline Ref<StreamedDialogManager>& g_F8BBCC = global<Ref<StreamedDialogManager>>(game::exe::var::mission::dialogs);
inline Ref<Object_15>& g_F8BBD8 = global<Ref<Object_15>>(game::exe::var::mission::sounds);
inline Ref<SoundSampleCache>& g_F8BBE8 = global<Ref<SoundSampleCache>>(game::exe::var::data::soundSamples);
namespace exe {
inline s32 StreamedDialogManager_SetSlotRecord(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A79480, game::exe::fn::files::BSP_StreamedDialogManager_SetSlotRecord, self, {a1, a2, a3}); }
inline s32 SoundSampleCache_AcquireByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A83FD0, game::exe::fn::sound::BSP_SoundSampleCache_AcquireByName, self, {a1, a2}); }
inline s32 InputManager_SetContextLevel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A933F0, game::exe::fn::input::setContext, self, {a1, a2}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, game::exe::fn::other::BSP_NativeString_AssignHeader, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 RefCountedPointerSlot_Destroy(Word self) { return callVia<s32>(k3_004C3810, game::exe::fn::other::BSP_RefCountedPointerSlot_Destroy_004c3810, self); }
inline s32 Game_SetCinematicMode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CD0F0, game::exe::fn::session::setCinematic, self, {a1, a2, a3}); }
inline s32 SoundSampleReference_Assign(Word self, Word a1) { return callVia<s32>(k3_004E7BB0, game::exe::fn::sound::BSP_SoundSampleReference_Assign, self, {a1}); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return callVia<s32>(k3_004F83B0, game::exe::fn::screen::commitVisibility, self); }
inline s32 Interface_GetSoundListener(Word self, Word a1, Word a2) { return callVia<s32>(k3_0068A670, game::exe::fn::gameInterface::getSoundListener, self, {a1, a2}); }
inline Object_11* SceneProperty_GetStringValue(Word self) { return callVia<Object_11*>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
}
}
