// xmenu54e6b0y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu54e6b0y_types.h"

namespace game::xmenu54e6b0y {
constexpr u32 kText_BASICPLANE = game::exe::var::text::BASICPLANE;   // "BASICPLANE"
constexpr u32 kText_BASICPLANE2 = game::exe::var::text::BASICPLANE2;   // "BASICPLANE2"
constexpr u32 kText_BASICPLANE3 = game::exe::var::text::BASICPLANE3;   // "BASICPLANE3"
constexpr u32 kText_BASICSHIP = game::exe::var::text::BASICSHIP;   // "BASICSHIP"
constexpr u32 kText_BASICSHIP2 = game::exe::var::text::BASICSHIP2;   // "BASICSHIP2"
constexpr u32 kText_BASICSUB = game::exe::var::text::BASICSUB;   // "BASICSUB"
constexpr u32 kText_BASICSUB2 = game::exe::var::text::BASICSUB2;   // "BASICSUB2"
constexpr u32 kText_ORDPERMANENT = game::exe::var::text::ORDPERMANENT;   // "ORDPERMANENT"
constexpr u32 kText_hints_pressa = game::exe::var::text::hints_pressa;   // "hints.pressa"
constexpr u32 kText_hints_pressenter = game::exe::var::text::hints_pressenter;   // "hints.pressenter"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_14>& g_E188D8 = global<Ref<Object_14>>(game::exe::var::playerObject);
inline u8& g_F88A30 = global<u8>(game::exe::var::data::gamepadPresent);
namespace exe {
inline s32 InputManager_SetContextLevel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A933F0, game::exe::fn::input::setContext, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline bool AutoTest_Step(Word self, Word a1) { return callVia<bool>(k3_00427190, game::exe::fn::autoTest::step, self, {a1}); }
inline bool NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<bool>(k3_00449AF0, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, self, {a1}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return callVia<AutoTest*>(k3_004C1E90, game::exe::fn::mission::hintsOwner, self); }
inline s32 InputManager_SetContextLevel5(Word a1) { return callVia<s32>(k3_004C5140, game::exe::fn::camera::BSP_InputManager_SetContextLevel5, 0, {a1}); }
inline s32 Game_SetCinematicMode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CD0F0, game::exe::fn::session::setCinematic, self, {a1, a2, a3}); }
inline s32 Game_SetHintPause(Word self, Word a1) { return callVia<s32>(k3_004D94F0, game::exe::fn::game::setHintPause, self, {a1}); }
inline s32 Game_SetGuiLayersVisible(Word self, Word a1) { return callVia<s32>(k3_004D9830, game::exe::fn::hud::BSP_Game_SetGuiLayersVisible, self, {a1}); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return callVia<AwardTracker*>(k3_004E1CA0, game::exe::fn::hud::awards, self); }
inline bool InputAction_WasReleasedThisFrame(Word a1) { return call<bool>(game::exe::fn::camera::BSP_InputAction_WasReleasedThisFrame, 0, {a1}); }
inline s32 SoundReference_Adopt(Word self, Word a1) { return callVia<s32>(k3_0054D510, game::exe::fn::sound::BSP_SoundReference_Adopt, self, {a1}); }
inline s32 TutorialHint_AdvanceBasicStep(Word self) { return callVia<s32>(k3_0054E440, game::exe::fn::mission::nextTutorialStep, self); }
inline s32 AwardTracker_FinishActiveHint(Word self) { return callVia<s32>(k3_0068E420, game::exe::fn::other::BSP_AwardTracker_FinishActiveHint, self); }
inline String* AwardTracker_CopyActiveHintName(Word self, Word a1) { return callVia<String*>(k3_0068E5B0, game::exe::fn::awardTracker::copyActiveHintName, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return callVia<s32>(k3_00690FD0, game::exe::fn::awardTracker::triggerHint, self, {a1, a2}); }
}
}
