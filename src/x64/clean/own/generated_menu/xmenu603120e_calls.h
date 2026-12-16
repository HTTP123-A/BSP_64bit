// xmenu603120e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu603120e_types.h"

namespace game::xmenu603120e {
constexpr u32 kFunction_PromptResult_QuitMission = 0x5FD610;
constexpr u32 kFunction_PromptResult_RestartFromStart = 0x5FD5B0;
constexpr u32 kFunction_PromptResult_SetQuitFlag = 0x5FC640;
constexpr u32 kText_Background_Icon = 0xCF4AE0;   // "Background_Icon"
constexpr u32 kText_GUI_pause_cheat = 0xCF41C8;   // "GUI_pause_cheat"
constexpr u32 kText_MainListbox_Text = 0xCEC040;   // "MainListbox_Text"
constexpr u32 kText_Main_Listbox = 0xCEB334;   // "Main_Listbox"
constexpr u32 kText_PleaseWait = 0xCF4AF0;   // "_PleaseWait"
constexpr u32 kText_felki_bal_Icon = 0xCF1DB8;   // "felki_bal_Icon"
constexpr u32 kText_felki_jobb_Icon = 0xCF1DA8;   // "felki_jobb_Icon"
constexpr u32 kText_globals_back = 0xCEB3A8;   // "globals.back"
constexpr u32 kText_globals_exitprogram_globals_areyousure = 0xCF40E8;   // "globals.exitprogram|.\n|globals.areyousure"
constexpr u32 kText_globals_navigate = 0xCEB394;   // "globals.navigate"
constexpr u32 kText_globals_quit_FE_xbox_ingame_quitting_glo = 0xCF4114;   // "globals.quit|.\n|FE_xbox.ingame_quitting|.\n|globals.areyousure"
constexpr u32 kText_globals_restartmission_FE_xbox_ingame_qu = 0xCF4158;   // "globals.restartmission|.\n|FE_xbox.ingame_quitting|.\n|globals.areyousure"
constexpr u32 kText_globals_select = 0xCEB3EC;   // "globals.select"
constexpr u32 kText_ingame_paused = 0xCF1DE4;   // "ingame.paused"
inline s32& g_E08C40 = global<s32>(0xE08C40);
inline s32& g_E08C44 = global<s32>(0xE08C44);
inline s32& g_E08C48 = global<s32>(0xE08C48);
inline s32& g_E08C4C = global<s32>(0xE08C4C);
inline s32& g_E08C50 = global<s32>(0xE08C50);
inline s32& g_E08C54 = global<s32>(0xE08C54);
inline s32& g_E08C58 = global<s32>(0xE08C58);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_41>& g_E18D48 = global<Ref<Object_41>>(0xE18D48);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
inline s32& g_E19650 = global<s32>(0xE19650);
inline s32& g_E19660 = global<s32>(0xE19660);
inline Ref<Object_40>& g_E19698 = global<Ref<Object_40>>(0xE19698);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(0xE198B4);
inline Ref<Object_27>& g_E198B8 = global<Ref<Object_27>>(0xE198B8);
inline Ref<Object_6>& g_E198C4 = global<Ref<Object_6>>(0xE198C4);
namespace exe {
inline s32 InputManager_Update(Word self, Word a1) { return call<s32>(0xA92C40, self, {a1}); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, 0xA9BEC0, self); }
inline s32 GuiListbox_ClearItems(Word self) { return call<s32>(0xA9BF90, self); }
inline s32 GuiListControl_SetItemVisible(Word self, Word a1, Word a2) { return call<s32>(0xA9C380, self, {a1, a2}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline s32 GuiListbox_ResetHighlight(Word self, Word a1, Word a2) { return call<s32>(0xA9CF30, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, 0xA9D750, self, {a1, a2, a3}); }
inline s32 GuiListbox_RebuildPage(Word self) { return call<s32>(0xA9D870, self); }
inline s32 GuiManager_UpdatePageList(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xAA3F70, self, {a1, a2, a3, a4, a5}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline GuiText* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiText*>(0xAAB4C0, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, 0x426060, self, {a1}); }
inline bool AutoTest_Step(Word self, Word a1) { return call<bool>(0x427190, self, {a1}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, 0x435C40, self, {a1}); }
inline s32 function_4B7DE0(Word self) { return call<s32>(0x4B7DE0, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return call<AutoTest*>(0x4C1E90, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return call<bool>(0x4C43C0, 0, {a1}); }
inline bool Game_TryBeginRenderFrame(Word self) { return callVia<bool>(k3_004C6C30, 0x4C6C30, self); }
inline s32 FrontEndFrame_SelectDefault() { return call<s32>(0x4C9680, 0); }
inline s32 Game_FinishRenderFrame(Word self) { return call<s32>(0x4CA1F0, self); }
inline s32 Game_Render(Word self, Word ebx_) { return callWith<s32>(0x4CA440, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline OptionsMenu* NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return call<OptionsMenu*>(0x4CE6F0, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return call<s32>(0x4CE780, self, {a1}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline s32 function_4D35D0(Word self, Word a1) { return callVia<s32>(k3_004D35D0, 0x4D35D0, self, {a1}); }
inline Object_21* PooledStringList_CopyConstruct(Word self, Word a1) { return callVia<Object_21*>(k3_004D48A0, 0x4D48A0, self, {a1}); }
inline s32 function_4D6790(Word self, Word a1) { return call<s32>(0x4D6790, self, {a1}); }
inline Object_12* AwardTracker_GetSingleton(Word self) { return call<Object_12*>(0x4E1CA0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return call<s32>(0x4F83B0, self); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x518D60, self, edx_, {a1, a2}); }
inline s32 FrontEndPrompt_FocusLastNavigation(Word self) { return call<s32>(0x530C20, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, 0x531B00, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return call<s32>(0x54A0C0, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0x54B530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 HudOrderScreen_Close(Word self) { return call<s32>(0x5F9520, self); }
inline Object_29* function_5FD220(Word self, Word a1, Word a2) { return callVia<Object_29*>(k3_005FD220, 0x5FD220, self, {a1, a2}); }
inline s32 HudPauseScreen_Resume(Word self) { return call<s32>(0x5FD440, self); }
inline s32 HudPauseScreen_ShowPage(Word self, Word a1, Word a2) { return callVia<s32>(k3_005FD890, 0x5FD890, self, {a1, a2}); }
inline s32 function_5FE8B0(Word self, Word a1) { return callVia<s32>(k3_005FE8B0, 0x5FE8B0, self, {a1}); }
inline s32 HudPauseScreen_BuildHintList(Word self) { return callVia<s32>(k3_00601200, 0x601200, self); }
inline s32 HudPauseScreen_UpdateHints(Word self) { return call<s32>(0x6037D0, self); }
inline s32 Math_WrapAngleInPlace_Provisional(Word self) { return call<s32>(0x605070, self); }
inline s32 HudShipScreen_CloseOrderMenu(Word self) { return callVia<s32>(k3_0064A2F0, 0x64A2F0, self); }
inline s32 GuiScroller_Update(Word self, Word a1) { return callVia<s32>(k3_00683820, 0x683820, self, {a1}); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return call<s32>(0x6881F0, self); }
inline Object_27* OptionsMenu_Construct(Word self) { return call<Object_27*>(0x689800, self); }
inline bool Objective_IsActive(Word self) { return call<bool>(0x8DA130, self); }
inline Object_17* function_8DA180(Word self) { return callVia<Object_17*>(k3_008DA180, 0x8DA180, self); }
}
}
