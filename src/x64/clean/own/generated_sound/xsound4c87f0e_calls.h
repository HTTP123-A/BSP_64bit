// xsound4c87f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound4c87f0e_types.h"

namespace game::xsound4c87f0e {
constexpr u32 kText_Channel = 0xCE9A88;   // "Channel"
constexpr u32 kText_FileName = 0xCE9AA0;   // "FileName"
constexpr u32 kText_SoundEffect = 0xCE9A7C;   // "SoundEffect"
constexpr u32 kText_sound_music = 0xCE9A90;   // "sound/music/"
inline s32& g_CE2230 = global<s32>(0xCE2230);
inline Ref<FrontEndScreen>& g_E18D48 = global<Ref<FrontEndScreen>>(0xE18D48);
inline Ref<Interface>& g_E198C4 = global<Ref<Interface>>(0xE198C4);
inline Ref<StreamedDialogManager>& g_F8BBCC = global<Ref<StreamedDialogManager>>(0xF8BBCC);
inline Ref<Object_15>& g_F8BBD8 = global<Ref<Object_15>>(0xF8BBD8);
inline Ref<SoundSampleCache>& g_F8BBE8 = global<Ref<SoundSampleCache>>(0xF8BBE8);
namespace exe {
inline s32 StreamedDialogManager_SetSlotRecord(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A79480, 0xA79480, self, {a1, a2, a3}); }
inline s32 SoundSampleCache_AcquireByName(Word self, Word a1, Word a2) { return call<s32>(0xA83FD0, self, {a1, a2}); }
inline s32 InputManager_SetContextLevel(Word self, Word a1, Word a2) { return call<s32>(0xA933F0, self, {a1, a2}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, 0x425F40, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline s32 RefCountedPointerSlot_Destroy(Word self) { return call<s32>(0x4C3810, self); }
inline s32 Game_SetCinematicMode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CD0F0, 0x4CD0F0, self, {a1, a2, a3}); }
inline s32 SoundSampleReference_Assign(Word self, Word a1) { return call<s32>(0x4E7BB0, self, {a1}); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return call<s32>(0x4F83B0, self); }
inline s32 Interface_GetSoundListener(Word self, Word a1, Word a2) { return call<s32>(0x68A670, self, {a1, a2}); }
inline Object_11* SceneProperty_GetStringValue(Word self) { return callVia<Object_11*>(k3_008F0DF0, 0x8F0DF0, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
}
}
