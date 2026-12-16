// xnetwork5d57f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5d57f0e_types.h"

namespace game::xnetwork5d57f0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_map_001_Icon = 0xCF2098;   // "map_001_Icon"
constexpr u32 kText_settings_Group = 0xCEEE78;   // "settings_Group"
inline s32& g_E08958 = global<s32>(0xE08958);
inline s32& g_E0895C = global<s32>(0xE0895C);
inline s32& g_E08960 = global<s32>(0xE08960);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline u32& g_E19564 = global<u32>(0xE19564);
inline u32& g_E19568 = global<u32>(0xE19568);
inline Ref<Object_7>& g_E198AC = global<Ref<Object_7>>(0xE198AC);
inline Ref<MenuManager>& g_E198B4 = global<Ref<MenuManager>>(0xE198B4);
namespace exe {
inline s32 InputManager_Update(Word self, Word a1) { return call<s32>(0xA92C40, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline s32 GuiListbox_Clear(Word self) { return call<s32>(0xA9CDC0, self); }
inline s32 GuiListbox_ClearOtherTwo(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA9CDF0, self, edx_, {a1}); }
inline s32 GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA6750, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 GUI_SetStateTextureAndUV(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB2690, 0xAB2690, self, {a1, a2, a3}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline s32 Game_SetGameMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BC890, 0x4BC890, self, {a1, a2}); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline Object_23* ProfileHintsOwner_GetSingleton(Word self) { return call<Object_23*>(0x4C1E90, self); }
inline bool TacticalLibrary_CountAvailableMapsForSide(Word self, Word a1, Word a2) { return callVia<bool>(k3_004FD500, 0x4FD500, self, {a1, a2}); }
inline s32 TacticalLibraryScreen_Leave(Word self, Word ebx_) { return callWith<s32>(0x515BC0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MenuPromptScreen_DismissSlot(Word self, Word a1) { return call<s32>(0x532A20, self, {a1}); }
inline bool MultiGameLobby_IsSettingsOpen(Word self) { return callVia<bool>(k3_005D5490, 0x5D5490, self); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, 0x683300, self, {a1, a2, a3}); }
inline s32 GuiScroller_EndThumbDrag(Word self) { return callVia<s32>(k3_00683320, 0x683320, self); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, 0x6834A0, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
inline bool MenuManager_HasScreen(Word self, Word a1, Word a2) { return callVia<bool>(k3_00687860, 0x687860, self, {a1, a2}); }
inline s32 Session_BroadcastMultiSettings(Word self, Word a1) { return callVia<s32>(k3_0076C9C0, 0x76C9C0, self, {a1}); }
inline s32 Session_SwapSlotAccept(Word self, Word a1, Word a2) { return call<s32>(0x771AC0, self, {a1, a2}); }
inline s32 Session_SwapSlotRefuse(Word self, Word a1, Word a2) { return call<s32>(0x771CC0, self, {a1, a2}); }
inline s32 Session_BroadcastSceneIndex(Word self) { return callVia<s32>(k3_00772390, 0x772390, self); }
inline s32 Session_BroadcastSubScene(Word self, Word a1, Word a2) { return callVia<s32>(k3_00772430, 0x772430, self, {a1, a2}); }
}
}
