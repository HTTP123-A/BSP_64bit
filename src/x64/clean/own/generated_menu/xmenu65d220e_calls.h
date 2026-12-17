// xmenu65d220e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu65d220e_types.h"

namespace game::xmenu65d220e {
constexpr u32 kText_Section = game::exe::var::text::Section;   // "_Section"
constexpr u32 kText_circle_HL_Icon = game::exe::var::text::circle_HL_Icon;   // "circle_HL_Icon"
constexpr u32 kText_circle_L_Icon = game::exe::var::text::circle_L_Icon;   // "circle_L_Icon"
constexpr u32 kText_circle_full = game::exe::var::text::circle_full;   // "circle_full_"
constexpr u32 kText_circle_s_Icon = game::exe::var::text::circle_s_Icon;   // "circle_s_Icon"
constexpr u32 kText_circle_small_01_Group = game::exe::var::text::circle_small_01_Group;   // "circle_small_01_Group"
constexpr u32 kText_circle_small_02_Group = game::exe::var::text::circle_small_02_Group;   // "circle_small_02_Group"
constexpr u32 kText_icon_L_Icon = game::exe::var::text::icon_L_Icon;   // "icon_L_Icon"
constexpr u32 kText_icon_s_Icon = game::exe::var::text::icon_s_Icon;   // "icon_s_Icon"
constexpr u32 kText_number_Text = game::exe::var::text::number_Text;   // "number_Text"
namespace exe {
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 function_5A69B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_005A69B0, game::exe::fn::other::fn_5A69B0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline Object_23* function_659B40() { return callVia<Object_23*>(k3_00659B40, game::exe::fn::other::fn_659B40, 0); }
inline s32 HudSupportManagerScreen_SelectValue(Word self, Word a1) { return callVia<s32>(k3_0065C9A0, game::exe::fn::hud::BSP_HudSupportManagerScreen_SelectValue, self, {a1}); }
inline s32 function_65CE20(Word self, Word a1) { return callVia<s32>(k3_0065CE20, game::exe::fn::other::fn_65CE20, self, {a1}); }
inline s32 HudRadialIcon_SetLargeIconAlpha(Word a1, Word a2) { return callVia<s32>(k3_0065E870, game::exe::fn::hud::BSP_HudRadialIcon_SetLargeIconAlpha, 0, {a1, a2}); }
inline s32 SupportManager_PlayUnavailableSound(Word self) { return callVia<s32>(k3_0065F170, game::exe::fn::sound::BSP_SupportManager_PlayUnavailableSound, self); }
inline s32 function_6641B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006641B0, game::exe::fn::other::fn_6641B0, self, {a1, a2, a3, a4, a5}); }
inline Object_27* function_665530(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_27*>(k3_00665530, game::exe::fn::other::fn_665530, self, {a1, a2, a3, a4}); }
inline Object_31* function_665710(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_31*>(k3_00665710, game::exe::fn::other::fn_665710, self, {a1, a2, a3, a4}); }
inline u32 function_951F10(Word self) { return callVia<u32>(k3_00951F10, game::exe::fn::shared::fn_951F10, self); }
}
}
