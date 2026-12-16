// xmenu5f1930e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5f1930e_types.h"

namespace game::xmenu5f1930e {
constexpr u32 kTable_BriefingScreen = 0xCEB0FC;   // table of functions
constexpr u32 kTable_OptionsScreen = 0xCF3974;   // table of functions
constexpr u32 kTable_OptionsScreen_ = 0xCF3960;   // table of functions
constexpr u32 kTable_OptionsScreen__ = 0xCF3940;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_FE_opt_title_control = 0xCECFE8;   // "FE.opt_title_control"
constexpr u32 kText_FE_opt_title_video = 0xCF3A14;   // "FE.opt_title_video"
constexpr u32 kText_Icon = 0xCED1BC;   // "_Icon"
constexpr u32 kText_MainListbox_Text = 0xCEC040;   // "MainListbox_Text"
constexpr u32 kText_Main_Listbox = 0xCEB334;   // "Main_Listbox"
constexpr u32 kText_New_FrameBox = 0xCEED70;   // "New_FrameBox"
constexpr u32 kText_New_Text = 0xCF39D4;   // "New_Text"
constexpr u32 kText_Settings_Listbox = 0xCEE604;   // "Settings_Listbox"
constexpr u32 kText_SfxVolume_Sound = 0xCF39B0;   // "SfxVolume_Sound"
constexpr u32 kText_SpeechVolume_Sound = 0xCF399C;   // "SpeechVolume_Sound"
constexpr u32 kText__01_2f = 0xCF39E8;   // ".%01.2f"
constexpr u32 kText_arrow_left_Icon = 0xCEB278;   // "arrow_left_Icon"
constexpr u32 kText_arrow_right_Icon = 0xCEB264;   // "arrow_right_Icon"
constexpr u32 kText_d_X = 0xCF39F0;   // ".%d X"
constexpr u32 kText_dodgeListboxAutoControl_Group = 0xCEE6D0;   // "dodgeListboxAutoControl_Group"
constexpr u32 kText_dx_d = 0xCF39F8;   // ".%dx%d"
constexpr u32 kText_globals_back = 0xCEB3A8;   // "globals.back"
constexpr u32 kText_globals_select = 0xCEB3EC;   // "globals.select"
constexpr u32 kText_main_Text = 0xCEE4CC;   // "main_Text"
constexpr u32 kText_slider0 = 0xCF39E0;   // "slider0"
constexpr u32 kText_slider_Group = 0xCEE5F0;   // "slider_Group"
constexpr u32 kText_text_Group = 0xCF285C;   // "text_Group"
constexpr u32 kText_toggle_chkbox_Group = 0xCF39C0;   // "toggle_chkbox_Group"
constexpr u32 kText_toggle_text_Group = 0xCEE58C;   // "toggle_text_Group"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<String>& g_E089F4 = global<Ref<String>>(0xE089F4);
inline Ref<String>* const table_E089F4 = &global<Ref<String>>(0xE089F4);
inline Ref<String>* const table_E089FC = &global<Ref<String>>(0xE089FC);
inline Ref<String>* const table_E08A04 = &global<Ref<String>>(0xE08A04);
inline Ref<String>* const table_E08A0C = &global<Ref<String>>(0xE08A0C);
inline Ref<String>* const table_E08A20 = &global<Ref<String>>(0xE08A20);
inline Ref<String>* const table_E08A38 = &global<Ref<String>>(0xE08A38);
inline Ref<Object_11>& g_E188A8 = global<Ref<Object_11>>(0xE188A8);
inline Ref<MainMenuCommandOwner>& g_E1930C = global<Ref<MainMenuCommandOwner>>(0xE1930C);
inline s32* const table_E19630 = &global<s32>(0xE19630);
inline s32& g_E19650 = global<s32>(0xE19650);
inline Ref<Object_19>& g_E198B8 = global<Ref<Object_19>>(0xE198B8);
inline s32& g_E198C4 = global<s32>(0xE198C4);
inline Ref<Object_15>& g_F8895C = global<Ref<Object_15>>(0xF8895C);
inline s32& g_F8D394 = global<s32>(0xF8D394);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline s32 STL_inst(Word self, Word a1) { return call<s32>(0xA9BE00, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, 0xA9BEC0, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline s32 GuiListbox_SelectIndexSilently(Word self, Word a1) { return call<s32>(0xA9C8F0, self, {a1}); }
inline s32 GuiListbox_Clear(Word self) { return call<s32>(0xA9CDC0, self); }
inline s32 GuiListbox_ClearOtherTwo(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA9CDF0, self, edx_, {a1}); }
inline s32 GuiListbox_SetField124(Word self, Word a1, Word a2) { return call<s32>(0xA9CEB0, self, {a1, a2}); }
inline s32 GuiListbox_ResetHighlight(Word self, Word a1, Word a2) { return call<s32>(0xA9CF30, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, 0xA9D750, self, {a1, a2, a3}); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(0xAAB4C0, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
template <class... A> s32 FormatString128(A... a) { return call<s32>(0x4F9A80, 0, {Word(a)...}); }
inline s32 FrontEndFrame_SetTitle(Word self, Word ebx_) { return callWith<s32>(0x5189B0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 ControlLayout_GetButtonFlags(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x527CB0, self, {a1, a2, a3, a4}); }
inline s32 MainMenuCommandOwner_SetHelpVariant(Word self, Word a1) { return call<s32>(0x549620, self, {a1}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return call<s32>(0x54A0C0, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0x54B530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 OptionsScreen_RowLabelAt(Word self, Word edx_, Word ebx_, Word a1) { return callWith<s32>(0x5F0220, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 OptionsScreen_FindAutoControlGroup(Word self, Word edx_) { return callRegistersVia<s32>(k3_005F0390, 0x5F0390, self, edx_); }
inline s32 OptionsScreen_SetRowValueText(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_005F0800, 0x5F0800, self, {a1, a2, a3, a4}); }
inline s32 OptionsScreen_RefreshHelpLine() { return call<s32>(0x5F0CD0, 0); }
inline s32 OptionsScreen_ShowValueArrows(Word a1) { return callVia<s32>(k3_005F1620, 0x5F1620, 0, {a1}); }
inline s32 OptionsScreen_BuildSettingsPage(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x5F24D0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 OptionsScreen_RefreshVideoRows(Word self) { return call<s32>(0x5F2F20, self); }
inline s32 OptionsScreen_RefreshControlRows(Word self, Word ebx_) { return callWith<s32>(0x5F34D0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 OptionsScreen_Destroy(Word self, Word a1) { return call<s32>(0x5F3B30, self, {a1}); }
inline s32 GameSettings_Destroy(Word self, Word ebx_) { return callWith<s32>(0x8D78D0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
