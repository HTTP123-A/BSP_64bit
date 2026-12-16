// xmenu527d40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu527d40e_types.h"

namespace game::xmenu527d40e {
constexpr u32 kText_FE_controls_X360 = 0xCECF70;   // "FE_controls_X360"
constexpr u32 kText_FE_controls_X360_listbox = 0xCECF84;   // "FE_controls_X360_listbox"
constexpr u32 kText_FE_opt_title_control = 0xCECFE8;   // "FE.opt_title_control"
constexpr u32 kText_MainListbox_Text = 0xCEC040;   // "MainListbox_Text"
constexpr u32 kText_Main_Listbox = 0xCEB334;   // "Main_Listbox"
constexpr u32 kText__02d = 0xCED020;   // "%02d"
constexpr u32 kText__02d_02d = 0xCED014;   // "%02d:%02d"
constexpr u32 kText__02d_02d_02d = 0xCED004;   // "%02d:%02d:%02d"
constexpr u32 kText_globals_back = 0xCEB3A8;   // "globals.back"
constexpr u32 kText_globals_navigate = 0xCEB394;   // "globals.navigate"
constexpr u32 kText_ingame_FrameBox = 0xCECFC8;   // "ingame_FrameBox"
constexpr u32 kText_ingame_Listbox = 0xCECFD8;   // "ingame_Listbox"
inline s32& g_E08670 = global<s32>(0xE08670);
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
inline Ref<FrontEndManager>& g_E198B8 = global<Ref<FrontEndManager>>(0xE198B8);
inline Ref<Object_18>& g_E198C4 = global<Ref<Object_18>>(0xE198C4);
inline Ref<Object_17>& g_109CF04 = global<Ref<Object_17>>(0x109CF04);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, 0xA9BEC0, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline s32 GuiListbox_ResetHighlight(Word self, Word a1, Word a2) { return call<s32>(0xA9CF30, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, 0xA9D750, self, {a1, a2, a3}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline float* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<float*>(0xAA6750, self, {a1}); }
inline GuiListbox* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiListbox*>(0xAA7E00, self, {a1, a2}); }
inline GuiText* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiText*>(0xAAB4C0, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndFrame_SelectDefault() { return call<s32>(0x4C9680, 0); }
inline u8* FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<u8*>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x518D60, self, edx_, {a1, a2}); }
inline s32 ControlLayoutScreen_Destroy(Word self, Word a1) { return call<s32>(0x527E40, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0x54B530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
}
}
