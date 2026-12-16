#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h511bf0_types.h"

namespace game::h511bf0 {
constexpr u32 kText_FE_oob_changeable_help = 0xCEBDEC;   // "FE.oob_changeable_help"
constexpr u32 kText_FE_oob_fixed_help = 0xCEBDD8;   // "FE.oob_fixed_help"
constexpr u32 kText_change = 0xCEBBF8;   // "change"
constexpr u32 kText_fixed = 0xCEBBF0;   // "fixed"
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
namespace exe {
inline Object_8* GuiWidget_GetSize(Word self) { return call<Object_8*>(0xAA6740, self); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloat(0xAB6BD0, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline s32* function_418140(Word self, Word a1) { return callVia<s32*>(k3_00418140, 0x418140, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline BattleSide* function_4F9360(Word self, Word a1) { return callVia<BattleSide*>(k3_004F9360, 0x4F9360, self, {a1}); }
inline s32 TacticalLibraryScreen_ShowOrderOfBattlePage(Word self, Word ebx_) { return callWith<s32>(0x4FFF20, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 TacticalLibraryScreen_ClearList(Word self, Word a1, Word a2) { return callVia<s32>(k3_0050D900, 0x50D900, self, {a1, a2}); }
inline s32 TacticalLibraryScreen_RefreshEntryDetail(Word self) { return call<s32>(0x510C20, self); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return call<s32>(0x54A0C0, self, {a1}); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, 0x6834A0, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
}
}
