// xmenu5eca90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5eca90e_types.h"

namespace game::xmenu5eca90e {
constexpr u32 kFunction_FrontEnd_ReadActions_F1_F2_4A = 0x696540;
constexpr u32 kTable_BriefingScreen = 0xCEB0FC;   // table of functions
constexpr u32 kTable_HudObjectivesScreen = 0xCF2D20;   // table of functions
constexpr u32 kTable_HudObjectivesScreen_ = 0xCF2D0C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_FE_create = 0xCF2CF8;   // "FE.create"
constexpr u32 kText_GUI_objectives = 0xCF2D48;   // "GUI_objectives"
constexpr u32 kText_KisPocset_Icon = 0xCF2D7C;   // "KisPocset_Icon"
constexpr u32 kText_ObjectiveNumbersTemplate_Text = 0xCF2D8C;   // "ObjectiveNumbersTemplate_Text"
constexpr u32 kText_ObjectiveNumbers_Listbox = 0xCF2DAC;   // "ObjectiveNumbers_Listbox"
constexpr u32 kText_Open_Group = 0xCF2E40;   // "Open_Group"
constexpr u32 kText_PrimaryNumbers_Text = 0xCF2DE0;   // "PrimaryNumbers_Text"
constexpr u32 kText_SecondaryNumbers_Text = 0xCF2DC8;   // "SecondaryNumbers_Text"
constexpr u32 kText_SelectedObjective_Text = 0xCF2D64;   // "SelectedObjective_Text"
constexpr u32 kText_globals_back = 0xCEB3A8;   // "globals.back"
constexpr u32 kText_globals_change = 0xCEB410;   // "globals.change"
constexpr u32 kText_globals_navigate = 0xCEB394;   // "globals.navigate"
constexpr u32 kText_globals_scroll_menu = 0xCEB3FC;   // "globals.scroll_menu"
constexpr u32 kText_globals_select = 0xCEB3EC;   // "globals.select"
constexpr u32 kText_obj_main_Icon = 0xCF2E30;   // "obj_main_Icon"
constexpr u32 kText_obj_scale_Icon = 0xCF2E0C;   // "obj_scale_Icon"
constexpr u32 kText_obj_text_bottom_Icon = 0xCF2DF4;   // "obj_text_bottom_Icon"
constexpr u32 kText_obj_text_top_Icon = 0xCF2E1C;   // "obj_text_top_Icon"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(0xE188A8);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
inline s32& g_E19614 = global<s32>(0xE19614);
inline Ref<Object_11>& g_E198AC = global<Ref<Object_11>>(0xE198AC);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(0xE198B4);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(0xE198C4);
inline Ref<Object_26>& g_F8A2FC = global<Ref<Object_26>>(0xF8A2FC);
namespace exe {
inline s32 InputManager_Update(Word self, Word a1) { return call<s32>(0xA92C40, self, {a1}); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline s32 GuiListbox_SetInputFilter(Word self, Word a1) { return callVia<s32>(k3_00A9AC70, 0xA9AC70, self, {a1}); }
inline u8* GuiListbox_SelectIndex(Word self, Word a1) { return call<u8*>(0xA9C7C0, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline u32 NativeString_Assign(Word self, Word a1) { return callVia<u32>(k3_0041E870, 0x41E870, self, {a1}); }
inline u8 AutoTest_Step(Word self, Word a1) { return call<u8>(0x427190, self, {a1}); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return call<AutoTest*>(0x4C1E90, self); }
inline s32 function_4D6790(Word self, Word a1) { return call<s32>(0x4D6790, self, {a1}); }
inline s32 GameInputContexts_PushLevel(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004D8B70, 0x4D8B70, 0, {a1, a2, a3, a4}); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return call<bool>(0x4D92B0, self, {a1}); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 FrontEndScreens_SetLevel3Set(Word a1, Word a2) { return callVia<s32>(k3_004F8670, 0x4F8670, 0, {a1, a2}); }
inline s32 HudCounters_HideAllA6(Word self) { return callVia<s32>(k3_005290D0, 0x5290D0, self); }
inline s32 HudCounters_RestoreHiddenA6(Word self) { return call<s32>(0x529350, self); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0x54B530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline u8 SessionFilter_ReadRankSetting(Word self) { return callVia<u8>(k3_00574050, 0x574050, self); }
inline s32 MultiMainMenu_RefreshOnlineState(Word self, Word ebx_) { return callWith<s32>(0x5E7900, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MultiModeSelector_BeginJoin(Word self) { return callVia<s32>(k3_005EAC60, 0x5EAC60, self); }
inline s32 MultiModeSelectorScreen_RefreshServerInfo(Word self) { return callVia<s32>(k3_005EBDD0, 0x5EBDD0, self); }
inline u8* MultiModeSelectorScreen_RefreshMapList(Word self) { return callVia<u8*>(k3_005EC250, 0x5EC250, self); }
inline u8* MultiModeSelectorScreen_GoBack(Word self) { return call<u8*>(0x5ECA90, self); }
inline s32 MultiModeSelectorScreen_StepOption(Word self, Word a1) { return callVia<s32>(k3_005ECBA0, 0x5ECBA0, self, {a1}); }
inline s32 HudObjectivesScreen_SetExpanded(Word self, Word a1) { return call<s32>(0x5ED5D0, self, {a1}); }
inline s32 HudObjectivesScreen_RefreshRows(Word self) { return call<s32>(0x5EE520, self); }
inline bool function_6529E0(Word self) { return callVia<bool>(k3_006529E0, 0x6529E0, self); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, 0x683300, self, {a1, a2, a3}); }
inline s32 GuiScroller_Update(Word self, Word a1) { return callVia<s32>(k3_00683820, 0x683820, self, {a1}); }
inline s32 GuiScroller_BeginThumbDrag(Word self) { return callVia<s32>(k3_00683A40, 0x683A40, self); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return call<s32>(0x6881F0, self); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, 0x688AD0, self, {a1}); }
inline s32 MultiMenu_LeaveToMainInterface(Word self) { return callVia<s32>(k3_00688C70, 0x688C70, self); }
inline s32 InGameInterface_CollapseOverlays(Word self, Word a1, Word a2) { return callVia<s32>(k3_0068AB80, 0x68AB80, self, {a1, a2}); }
inline s32 Session_SetMode(Word self, Word a1) { return call<s32>(0x76FAD0, self, {a1}); }
}
}
