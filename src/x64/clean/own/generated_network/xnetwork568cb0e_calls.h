// xnetwork568cb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork568cb0e_types.h"

namespace game::xnetwork568cb0e {
constexpr u32 kTable_SessionSearchResult = 0xCEED04;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline Ref<Object_1>& g_E188A8 = global<Ref<Object_1>>(0xE188A8);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(0xE198B4);
inline s32& g_F8894C = global<s32>(0xF8894C);
inline Ref<Object_32>& g_F8A2FC = global<Ref<Object_32>>(0xF8A2FC);
namespace exe {
inline s32 InputManager_Update(Word self, Word a1) { return call<s32>(0xA92C40, self, {a1}); }
inline Object_19* function_A9AC50(Word self) { return call<Object_19*>(0xA9AC50, self); }
inline GuiWidget* STL_inst(Word self, Word a1) { return call<GuiWidget*>(0xA9BE00, self, {a1}); }
inline s32 GuiListbox_SelectIndexSilently(Word self, Word a1) { return call<s32>(0xA9C8F0, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline s32 GuiListbox_Clear(Word self) { return call<s32>(0xA9CDC0, self); }
inline Object_27* GuiWidget_GetSize(Word self) { return call<Object_27*>(0xAA6740, self); }
inline s32 GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA6750, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF672C(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF672C, 0, {a1, a2, a3, a4}); }
inline s32 wcsicmp(Word a1, Word a2) { return call<s32>(0xC03A39, 0, {a1, a2}); }
inline GuiWidget* STL_inst_425E50(Word self) { return call<GuiWidget*>(0x425E50, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline s32 MultiSessionBrowserScreen_GetSelectedSessionIndex(Word self) { return call<s32>(0x5661C0, self); }
inline Object_6* function_5663B0(Word self, Word a1) { return call<Object_6*>(0x5663B0, self, {a1}); }
inline Object_23* function_567EE0(Word self) { return callVia<Object_23*>(k3_00567EE0, 0x567EE0, self); }
inline s32 function_56A090(Word self, Word a1) { return call<s32>(0x56A090, self, {a1}); }
inline s32 MultiSessionBrowserScreen_FocusList(Word self, Word a1) { return callVia<s32>(k3_0056AA70, 0x56AA70, self, {a1}); }
inline s32 GuiScroller_ScrollTowardStart(Word self, Word a1) { return callVia<s32>(k3_00683680, 0x683680, self, {a1}); }
inline s32 GuiScroller_ScrollTowardEnd(Word self, Word a1) { return callVia<s32>(k3_00683700, 0x683700, self, {a1}); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return call<s32>(0x6881F0, self); }
inline s32 Session_SetMode(Word self, Word a1) { return call<s32>(0x76FAD0, self, {a1}); }
}
}
