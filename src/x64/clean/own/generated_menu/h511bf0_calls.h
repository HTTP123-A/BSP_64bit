#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h511bf0_types.h"

namespace game::h511bf0 {
constexpr u32 kText_FE_oob_changeable_help = game::exe::var::text::FE_oob_changeable_help;   // "FE.oob_changeable_help"
constexpr u32 kText_FE_oob_fixed_help = game::exe::var::text::FE_oob_fixed_help;   // "FE.oob_fixed_help"
constexpr u32 kText_change = game::exe::var::text::change;   // "change"
constexpr u32 kText_fixed = game::exe::var::text::fixed;   // "fixed"
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
namespace exe {
inline Object_8* GuiWidget_GetSize(Word self) { return callVia<Object_8*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloatVia(k3_00AB6BD0, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline s32* function_418140(Word self, Word a1) { return callVia<s32*>(k3_00418140, game::exe::fn::scene::fn_418140, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline BattleSide* function_4F9360(Word self, Word a1) { return callVia<BattleSide*>(k3_004F9360, game::exe::fn::menu::fn_4F9360, self, {a1}); }
inline s32 TacticalLibraryScreen_ShowOrderOfBattlePage(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibraryScreen_ShowOrderOfBattlePage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 TacticalLibraryScreen_ClearList(Word self, Word a1, Word a2) { return callVia<s32>(k3_0050D900, game::exe::fn::other::BSP_TacticalLibraryScreen_ClearList, self, {a1, a2}); }
inline s32 TacticalLibraryScreen_RefreshEntryDetail(Word self) { return callVia<s32>(k3_00510C20, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail, self); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return callVia<s32>(k3_0054A0C0, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, self, {a1}); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
}
}
