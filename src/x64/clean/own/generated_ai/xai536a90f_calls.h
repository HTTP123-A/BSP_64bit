// xai536a90f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai536a90f_types.h"

namespace game::xai536a90f {
constexpr u32 kFunction_HudFormationScreen_OnMoveToMarkerConfirm = 0x535F30;
constexpr u32 kText_ingame_formation_areyousure = 0xCED5E0;   // "ingame.formation_areyousure"
constexpr u32 kText_ingame_formation_column = 0xCED62C;   // "ingame.formation_column"
constexpr u32 kText_ingame_formation_diamond = 0xCED694;   // "ingame.formation_diamond"
constexpr u32 kText_ingame_formation_disband = 0xCED644;   // "ingame.formation_disband"
constexpr u32 kText_ingame_formation_line = 0xCED614;   // "ingame.formation_line"
constexpr u32 kText_ingame_orders_aggressive = 0xCED660;   // "ingame.orders_aggressive"
constexpr u32 kText_ingame_orders_cancel = 0xCED5FC;   // "ingame.orders_cancel"
constexpr u32 kText_ingame_orders_defensive = 0xCED67C;   // "ingame.orders_defensive"
namespace exe {
inline s32 function_AA85B0(Word self, Word a1) { return callVia<s32>(k3_00AA85B0, 0xAA85B0, self, {a1}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline float Math_AbsFloatByRef_Provisional(Word self) { return callFloatVia(k3_0042BE90, 0x42BE90, self); }
inline Object_5* InputManager_GetSingleton(Word self) { return call<Object_5*>(0x4BEC00, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, 0x531B00, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
template <class... A> s32 HudFormationScreen_HideAllWidgets(Word self, A... a) { return callVia<s32>(k3_00533A30, 0x533A30, self, {Word(a)...}); }
template <class... A> s32 SessionMessageFormation_Destruct(Word self, A... a) { return callVia<s32>(k3_005347C0, 0x5347C0, self, {Word(a)...}); }
inline Object_15* UnitGroup_MemberAt(Word self, Word a1) { return call<Object_15*>(0x70D060, self, {a1}); }
inline s32 UnitGroup_ApplyFormationShape(Word self, Word a1) { return call<s32>(0x70EFD0, self, {a1}); }
inline s32 SessionMessage_FORMATION_SET_Construct(Word self, Word a1) { return callVia<s32>(k3_0077A080, 0x77A080, self, {a1}); }
inline s32 UnitGroup_BroadcastFormation(Word self, Word a1) { return call<s32>(0x77C880, self, {a1}); }
}
}
