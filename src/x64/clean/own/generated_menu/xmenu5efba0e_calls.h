// xmenu5efba0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5efba0e_types.h"

namespace game::xmenu5efba0e {
constexpr u32 kFunction_PromptResult_ApplyAndSaveSettings = 0x5F01C0;
constexpr u32 kFunction_StorageOperation_EmptyContinuation = 0xBD53C0;
constexpr u32 kText_FE_layout = 0xCF3920;   // "FE.layout"
constexpr u32 kText_FE_opt_damagedcontent = 0xCF38D0;   // "FE.opt_damagedcontent"
constexpr u32 kText_FE_opt_newcontent = 0xCF38E8;   // "FE.opt_newcontent"
constexpr u32 kText_FE_opt_restart = 0xCF38A8;   // "FE.opt_restart"
constexpr u32 kText_FE_options = 0xCF38B8;   // "FE_options"
constexpr u32 kText_FE_xbox_xsm_saveconfirm = 0xCF3908;   // "FE_xbox.xsm_saveconfirm"
constexpr u32 kText_Options = 0xCF38C4;   // "_Options"
constexpr u32 kText_arrow_left_Icon = 0xCEB278;   // "arrow_left_Icon"
constexpr u32 kText_arrow_right_Icon = 0xCEB264;   // "arrow_right_Icon"
constexpr u32 kText_d = 0xCE3A34;   // "%d"
constexpr u32 kText_dodgeListboxAutoControl_Group = 0xCEE6D0;   // "dodgeListboxAutoControl_Group"
constexpr u32 kText_globals_accept = 0xCED4D4;   // "globals.accept"
constexpr u32 kText_globals_back = 0xCEB3A8;   // "globals.back"
constexpr u32 kText_globals_cancel = 0xCEBE80;   // "globals.cancel"
constexpr u32 kText_globals_change = 0xCEB410;   // "globals.change"
constexpr u32 kText_globals_default = 0xCF392C;   // "globals.default"
constexpr u32 kText_globals_navigate = 0xCEB394;   // "globals.navigate"
constexpr u32 kText_globals_select = 0xCEB3EC;   // "globals.select"
constexpr u32 kText_u = 0xCF393C;   // "%u"
constexpr u32 kText_var_Text = 0xCEE66C;   // "var_Text"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
inline s32& g_E19650 = global<s32>(0xE19650);
inline Ref<Object_9>& g_E19698 = global<Ref<Object_9>>(0xE19698);
inline Ref<Object_14>& g_E198B4 = global<Ref<Object_14>>(0xE198B4);
inline Ref<Object_10>& g_E198C4 = global<Ref<Object_10>>(0xE198C4);
inline u8& g_F88A30 = global<u8>(0xF88A30);
inline Ref<OptionsScreen>& g_F8ABE8 = global<Ref<OptionsScreen>>(0xF8ABE8);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline s32 function_A4C2D0(Word a1) { return call<s32>(0xA4C2D0, 0, {a1}); }
inline GuiWidget* STL_inst(Word self, Word a1) { return call<GuiWidget*>(0xA9BE00, self, {a1}); }
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 function_4C1710(Word self) { return call<s32>(0x4C1710, self); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, 0x4D7920, self, {a1}); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, 0x531B00, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return call<s32>(0x54A0C0, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0x54B530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 Settings_ApplyAll(Word self, Word ebx_) { return callWith<s32>(0x8D5B50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Settings_SaveToProfile(Word a1) { return call<s32>(0x8D6C00, 0, {a1}); }
}
}
