#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h57a0f0_types.h"

namespace game::h57a0f0 {
constexpr u32 kText_globals_back = 0xCEB3A8;   // "globals.back"
inline u8& g_E08702 = global<u8>(0xE08702);
inline s32& g_E08710 = global<s32>(0xE08710);
inline s32& g_E08714 = global<s32>(0xE08714);
inline u32& g_E08730 = global<u32>(0xE08730);
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
inline Ref<FrontEndScreen>& g_E19698 = global<Ref<FrontEndScreen>>(0xE19698);
inline Ref<Object_15>& g_F8A2FC = global<Ref<Object_15>>(0xF8A2FC);
namespace exe {
inline s32 InputManager_Update(Word self, Word a1) { return call<s32>(0xA92C40, self, {a1}); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline Object_9* function_A9AC50(Word self) { return call<Object_9*>(0xA9AC50, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 FrontEndScreen_MarkVisibleAndRefresh(Word self) { return call<s32>(0x4B6E30, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0x54B530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 MultiSessionBrowserScreen_GetSelectedSessionIndex(Word self) { return call<s32>(0x5661C0, self); }
inline u32 function_566310(Word self) { return call<u32>(0x566310, self); }
inline Object_6* function_5663B0(Word self, Word a1) { return call<Object_6*>(0x5663B0, self, {a1}); }
inline s32 MultiSessionBrowserScreen_FocusList(Word self, Word a1) { return callVia<s32>(k3_0056AA70, 0x56AA70, self, {a1}); }
inline s32 function_56AC40(Word self) { return callVia<s32>(k3_0056AC40, 0x56AC40, self); }
inline s32 MultiSessionBrowserScreen_UpdateSelectedRow(Word self) { return call<s32>(0x576D20, self); }
inline s32 MultiSessionBrowserScreen_RefreshRowDetails(Word self) { return call<s32>(0x577650, self); }
inline s32 MultiSessionBrowserScreen_BuildRows(Word self, Word a1) { return call<s32>(0x5789C0, self, {a1}); }
}
}
