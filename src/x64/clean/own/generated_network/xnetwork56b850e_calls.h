// xnetwork56b850e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork56b850e_types.h"

namespace game::xnetwork56b850e {
constexpr u32 kText_ERROR = 0xCEEFD4;   // "ERROR!"
constexpr u32 kText_FE_change_filter = 0xCEF01C;   // "FE.change_filter"
constexpr u32 kText_cucc_Group = 0xCEEFAC;   // "cucc_Group"
constexpr u32 kText_globals_accept = 0xCED4D4;   // "globals.accept"
constexpr u32 kText_globals_back = 0xCEB3A8;   // "globals.back"
constexpr u32 kText_globals_cancel = 0xCEBE80;   // "globals.cancel"
constexpr u32 kText_globals_change = 0xCEB410;   // "globals.change"
constexpr u32 kText_globals_join = 0xCEF00C;   // "globals.join"
constexpr u32 kText_globals_navigate = 0xCEB394;   // "globals.navigate"
constexpr u32 kText_globals_no = 0xCED4E4;   // "globals.no"
constexpr u32 kText_globals_refresh = 0xCEF030;   // "globals.refresh"
constexpr u32 kText_globals_scroll_menu = 0xCEB3FC;   // "globals.scroll_menu"
constexpr u32 kText_globals_showgamercard = 0xCEEB80;   // "globals.showgamercard"
constexpr u32 kText_globals_yes = 0xCED4F0;   // "globals.yes"
constexpr u32 kText_nike_Icon = 0xCEEFF0;   // "nike_Icon"
constexpr u32 kText_scroll_left_Icon = 0xCEF0BC;   // "scroll_left_Icon"
constexpr u32 kText_scroll_right_Icon = 0xCEF0D0;   // "scroll_right_Icon"
constexpr u32 kText_setting_2_Text = 0xCEEFFC;   // "setting_2_Text"
constexpr u32 kText_setting_name_Text = 0xCEF0EC;   // "setting_name_Text"
constexpr u32 kText_setting_value_Text = 0xCEEFDC;   // "setting_value_Text"
constexpr u32 kText_setting_var_Text = 0xCEEE0C;   // "setting_var_Text"
inline s32& g_E086C0 = global<s32>(0xE086C0);
inline s32* const table_E086C4 = &global<s32>(0xE086C4);
inline Ref<Object_21>& g_E188A8 = global<Ref<Object_21>>(0xE188A8);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
inline Ref<Object_19>& g_E19698 = global<Ref<Object_19>>(0xE19698);
inline Ref<Object_23>& g_F8A2FC = global<Ref<Object_23>>(0xF8A2FC);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline GuiWidget* STL_inst(Word self, Word a1) { return call<GuiWidget*>(0xA9BE00, self, {a1}); }
inline s32 GuiListbox_ClearItems(Word self) { return call<s32>(0xA9BF90, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline s32 GuiListbox_SetField124(Word self, Word a1, Word a2) { return call<s32>(0xA9CEB0, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, 0xA9D750, self, {a1, a2, a3}); }
inline Object_18* GuiWidget_GetSize(Word self) { return call<Object_18*>(0xAA6740, self); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiText*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 function_AA83F0(Word self) { return callVia<s32>(k3_00AA83F0, 0xAA83F0, self); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(0xAAB4C0, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline GuiWidget* STL_inst_425E50(Word self) { return call<GuiWidget*>(0x425E50, self); }
inline String* NativeString_FromInt(Word self, Word a1) { return call<String*>(0x4260B0, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0x54B530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 MultiSessionBrowserScreen_GetSelectedSessionIndex(Word self) { return call<s32>(0x5661C0, self); }
inline u32 function_566310(Word self) { return call<u32>(0x566310, self); }
inline s32 MultiSessionBrowserScreen_FillSessionSettings(Word self) { return call<s32>(0x56D660, self); }
inline s32 MultiSessionBrowserScreen_SetFilterValueText(Word self, Word a1, Word a2) { return callVia<s32>(k3_0056ED20, 0x56ED20, self, {a1, a2}); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, 0x6834A0, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
}
}
