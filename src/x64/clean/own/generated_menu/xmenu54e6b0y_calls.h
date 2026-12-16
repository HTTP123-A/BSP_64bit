// xmenu54e6b0y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu54e6b0y_types.h"

namespace game::xmenu54e6b0y {
constexpr u32 kText_BASICPLANE = 0xCEE3C0;   // "BASICPLANE"
constexpr u32 kText_BASICPLANE2 = 0xCEE3B4;   // "BASICPLANE2"
constexpr u32 kText_BASICPLANE3 = 0xCEE3A8;   // "BASICPLANE3"
constexpr u32 kText_BASICSHIP = 0xCEE39C;   // "BASICSHIP"
constexpr u32 kText_BASICSHIP2 = 0xCEE390;   // "BASICSHIP2"
constexpr u32 kText_BASICSUB = 0xCEE384;   // "BASICSUB"
constexpr u32 kText_BASICSUB2 = 0xCEE378;   // "BASICSUB2"
constexpr u32 kText_ORDPERMANENT = 0xCF3CA4;   // "ORDPERMANENT"
constexpr u32 kText_hints_pressa = 0xCEE3E0;   // "hints.pressa"
constexpr u32 kText_hints_pressenter = 0xCEE3CC;   // "hints.pressenter"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_14>& g_E188D8 = global<Ref<Object_14>>(0xE188D8);
inline u8& g_F88A30 = global<u8>(0xF88A30);
namespace exe {
inline s32 InputManager_SetContextLevel(Word self, Word a1, Word a2) { return call<s32>(0xA933F0, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline bool AutoTest_Step(Word self, Word a1) { return call<bool>(0x427190, self, {a1}); }
inline bool NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<bool>(k3_00449AF0, 0x449AF0, self, {a1}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return call<AutoTest*>(0x4C1E90, self); }
inline s32 InputManager_SetContextLevel5(Word a1) { return callVia<s32>(k3_004C5140, 0x4C5140, 0, {a1}); }
inline s32 Game_SetCinematicMode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CD0F0, 0x4CD0F0, self, {a1, a2, a3}); }
inline s32 Game_SetHintPause(Word self, Word a1) { return call<s32>(0x4D94F0, self, {a1}); }
inline s32 Game_SetGuiLayersVisible(Word self, Word a1) { return call<s32>(0x4D9830, self, {a1}); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return call<AwardTracker*>(0x4E1CA0, self); }
inline bool InputAction_WasReleasedThisFrame(Word a1) { return call<bool>(0x535EE0, 0, {a1}); }
inline s32 SoundReference_Adopt(Word self, Word a1) { return call<s32>(0x54D510, self, {a1}); }
inline s32 TutorialHint_AdvanceBasicStep(Word self) { return callVia<s32>(k3_0054E440, 0x54E440, self); }
inline s32 AwardTracker_FinishActiveHint(Word self) { return call<s32>(0x68E420, self); }
inline String* AwardTracker_CopyActiveHintName(Word self, Word a1) { return call<String*>(0x68E5B0, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return call<s32>(0x690FD0, self, {a1, a2}); }
}
}
