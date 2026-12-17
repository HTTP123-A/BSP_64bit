// xai536a90f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai536a90f_types.h"

namespace game::xai536a90f {
constexpr u32 kFunction_HudFormationScreen_OnMoveToMarkerConfirm = game::exe::fn::ai::BSP_HudFormationScreen_OnMoveToMarkerConfirm;
constexpr u32 kText_ingame_formation_areyousure = game::exe::var::text::ingame_formation_areyousure;   // "ingame.formation_areyousure"
constexpr u32 kText_ingame_formation_column = game::exe::var::text::ingame_formation_column;   // "ingame.formation_column"
constexpr u32 kText_ingame_formation_diamond = game::exe::var::text::ingame_formation_diamond;   // "ingame.formation_diamond"
constexpr u32 kText_ingame_formation_disband = game::exe::var::text::ingame_formation_disband;   // "ingame.formation_disband"
constexpr u32 kText_ingame_formation_line = game::exe::var::text::ingame_formation_line;   // "ingame.formation_line"
constexpr u32 kText_ingame_orders_aggressive = game::exe::var::text::ingame_orders_aggressive;   // "ingame.orders_aggressive"
constexpr u32 kText_ingame_orders_cancel = game::exe::var::text::ingame_orders_cancel;   // "ingame.orders_cancel"
constexpr u32 kText_ingame_orders_defensive = game::exe::var::text::ingame_orders_defensive;   // "ingame.orders_defensive"
namespace exe {
inline s32 function_AA85B0(Word self, Word a1) { return callVia<s32>(k3_00AA85B0, game::exe::fn::shared::fn_AA85B0, self, {a1}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline float Math_AbsFloatByRef_Provisional(Word self) { return callFloatVia(k3_0042BE90, game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, self); }
inline Object_5* InputManager_GetSingleton(Word self) { return callVia<Object_5*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
template <class... A> s32 HudFormationScreen_HideAllWidgets(Word self, A... a) { return callVia<s32>(k3_00533A30, game::exe::fn::ai::BSP_HudFormationScreen_HideAllWidgets, self, {Word(a)...}); }
template <class... A> s32 SessionMessageFormation_Destruct(Word self, A... a) { return callVia<s32>(k3_005347C0, game::exe::fn::ai::BSP_SessionMessageFormation_Destruct, self, {Word(a)...}); }
inline Object_15* UnitGroup_MemberAt(Word self, Word a1) { return callVia<Object_15*>(k3_0070D060, game::exe::fn::unitGroup::memberAt, self, {a1}); }
inline s32 UnitGroup_ApplyFormationShape(Word self, Word a1) { return callVia<s32>(k3_0070EFD0, game::exe::fn::unitGroup::applyFormationShape, self, {a1}); }
inline s32 SessionMessage_FORMATION_SET_Construct(Word self, Word a1) { return callVia<s32>(k3_0077A080, game::exe::fn::sessionMessage::fORMATIONSETConstruct, self, {a1}); }
inline s32 UnitGroup_BroadcastFormation(Word self, Word a1) { return callVia<s32>(k3_0077C880, game::exe::fn::unitGroup::broadcastFormation, self, {a1}); }
}
}
