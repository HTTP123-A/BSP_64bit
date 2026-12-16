// xmenu5d38a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5d38a0e_types.h"

namespace game::xmenu5d38a0e {
constexpr u32 kTable_BriefingScreen = 0xCEB0FC;   // table of functions
constexpr u32 kTable_MultiMainMenuScreen = 0xCF2708;   // table of functions
constexpr u32 kTable_MultiMainMenuScreen_ = 0xCF26F4;   // table of functions
constexpr u32 kTable_MultiMainMenuScreen__ = 0xCF26D4;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_FE_multi_player_title = 0xCF2730;   // "FE.multi_player_title"
constexpr u32 kText_FE_multi_ranked_title = 0xCF2748;   // "FE.multi_ranked_title"
constexpr u32 kText_GUI_pause_multi = 0xCF1D98;   // "GUI_pause_multi"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline u8& g_E08700 = global<u8>(0xE08700);
inline u8& g_E08701 = global<u8>(0xE08701);
inline u8& g_E08718 = global<u8>(0xE08718);
inline u8& g_E08720 = global<u8>(0xE08720);
inline s32* const table_E0896C = &global<s32>(0xE0896C);
inline s32* const table_E08980 = &global<s32>(0xE08980);
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
inline s32& g_E1956C = global<s32>(0xE1956C);
inline s32& g_E19610 = global<s32>(0xE19610);
inline Ref<Object_7>& g_E198AC = global<Ref<Object_7>>(0xE198AC);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(0xE198B4);
inline Ref<Object_16>& g_F8A2FC = global<Ref<Object_16>>(0xF8A2FC);
namespace exe {
inline s32 InputManager_Update(Word self, Word a1) { return call<s32>(0xA92C40, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline s32 GuiListbox_GetSelectedData(Word self) { return call<s32>(0xA9C990, self); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_10* NativeString_FromInt(Word self, Word a1) { return call<Object_10*>(0x4260B0, self, {a1}); }
inline Object_6* LinkedList_NthNode(Word self, Word a1) { return callVia<Object_6*>(k3_004BE940, 0x4BE940, self, {a1}); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 FrontEndFrame_SetTitle(Word self, Word ebx_) { return callWith<s32>(0x5189B0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return call<s32>(0x54A0C0, self, {a1}); }
inline s32 MultiMainMenuScreen_SetButtonsVisible(Word self, Word a1) { return callVia<s32>(k3_005E6B10, 0x5E6B10, self, {a1}); }
inline s32 MultiMainMenu_OpenFriends() { return callVia<s32>(k3_005E6C70, 0x5E6C70, 0); }
inline s32 MultiMainMenu_StartHosting() { return callVia<s32>(k3_005E6F00, 0x5E6F00, 0); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, 0x683300, self, {a1, a2, a3}); }
inline s32 GuiScroller_EndThumbDrag(Word self) { return callVia<s32>(k3_00683320, 0x683320, self); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, 0x688AD0, self, {a1}); }
inline s32 Session_SetMode(Word self, Word a1) { return call<s32>(0x76FAD0, self, {a1}); }
}
}
