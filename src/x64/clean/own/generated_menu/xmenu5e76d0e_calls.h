// xmenu5e76d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5e76d0e_types.h"

namespace game::xmenu5e76d0e {
constexpr u32 kTable_BriefingScreen = 0xCEB0FC;   // table of functions
constexpr u32 kTable_MultiModeSelectorScreen = 0xCF2B44;   // table of functions
constexpr u32 kTable_MultiModeSelectorScreen_ = 0xCF2B30;   // table of functions
constexpr u32 kTable_MultiModeSelectorScreen__ = 0xCF2B10;   // table of functions
constexpr u32 kText_FE_main_skirmish_title = 0xCF2CE0;   // "FE.main_skirmish_title"
constexpr u32 kText_FE_pc_xsm_requireslive = 0xCE7CF0;   // "FE_pc.xsm_requireslive"
constexpr u32 kText_MainListbox_Text = 0xCEC040;   // "MainListbox_Text"
constexpr u32 kText_connection_t_Text = 0xCF2C98;   // "connection_t_Text"
constexpr u32 kText_globals_back = 0xCEB3A8;   // "globals.back"
constexpr u32 kText_globals_multimodeselector_title = 0xCF2CC0;   // "globals.multimodeselector_title"
constexpr u32 kText_globals_navigate = 0xCEB394;   // "globals.navigate"
constexpr u32 kText_globals_newplayer = 0xCEF794;   // "globals.newplayer"
constexpr u32 kText_globals_select = 0xCEB3EC;   // "globals.select"
constexpr u32 kText_server_name_t_Text = 0xCF2CAC;   // "server_name_t_Text"
inline u8& g_E08700 = global<u8>(0xE08700);
inline s32* const table_E0898C = &global<s32>(0xE0898C);
inline Ref<Object_7>* const table_E089A4 = &global<Ref<Object_7>>(0xE089A4);
inline s32* const table_E089BC = &global<s32>(0xE089BC);
inline Ref<Object_7>* const table_E08E00 = &global<Ref<Object_7>>(0xE08E00);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
inline s32& g_E19610 = global<s32>(0xE19610);
inline s32& g_E19614 = global<s32>(0xE19614);
inline Ref<FrontEndScreen>& g_E19698 = global<Ref<FrontEndScreen>>(0xE19698);
inline Ref<Object_33>& g_E198AC = global<Ref<Object_33>>(0xE198AC);
inline Ref<MenuManager>& g_E198B4 = global<Ref<MenuManager>>(0xE198B4);
inline s32& g_E19900 = global<s32>(0xE19900);
inline Ref<Object_31>& g_F8A2FC = global<Ref<Object_31>>(0xF8A2FC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline s32 XenonSystemManager_GetSelectedSignInState(Word self) { return callVia<s32>(k3_00A3EAD0, 0xA3EAD0, self); }
inline bool XenonSystemManager_GetCommunicationPrivilege(Word self, Word a1) { return callVia<bool>(k3_00A3EB30, 0xA3EB30, self, {a1}); }
inline s32 function_A4D452(Word a1, Word a2, Word a3) { return call<s32>(0xA4D452, 0, {a1, a2, a3}); }
inline s32 function_A4D458(Word a1, Word a2, Word a3) { return call<s32>(0xA4D458, 0, {a1, a2, a3}); }
inline s32 function_A4D45E(Word a1) { return call<s32>(0xA4D45E, 0, {a1}); }
inline s32 InputManager_Update(Word self, Word a1) { return call<s32>(0xA92C40, self, {a1}); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, 0xA9BEC0, self); }
inline s32 GuiListbox_SelectFirstSelectable(Word self) { return call<s32>(0xA9C310, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline s32 GuiListbox_ResetHighlight(Word self, Word a1, Word a2) { return call<s32>(0xA9CF30, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, 0xA9D750, self, {a1, a2, a3}); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline Object_29* GuiWidget_GetSize(Word self) { return call<Object_29*>(0xAA6740, self); }
inline Object_20* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Object_20*>(0xAA6750, self, {a1}); }
inline Object_19* GuiWidget_GetLocalPosition(Word self) { return call<Object_19*>(0xAA67F0, self); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline s32 GuiWidget_SetLocalZ(Word self, Word a1) { return call<s32>(0xAA7910, self, {a1}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return call<s32>(0xAA7DC0, self, {a1}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiText*>(0xAA7E00, self, {a1, a2}); }
inline GuiText* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiText*>(0xAAB4C0, self, {a1}); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloat(0xAB6BD0, self); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xABB000, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline AwardRecord* NativeString_FromInt(Word self, Word a1) { return call<AwardRecord*>(0x4260B0, self, {a1}); }
inline float HudDigitGauge_RoundValue(Word a1) { return callFloat(0x4396F0, 0, {a1}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline Object_22* SoundRequestQueue_GetSingleton(Word self) { return call<Object_22*>(0x4C1B90, self); }
inline s32 Game_SelectSceneRecord(Word self, Word a1) { return callVia<s32>(k3_004C6890, 0x4C6890, self, {a1}); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, 0x4D7920, self, {a1}); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return call<bool>(0x4D92B0, self, {a1}); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return call<s32>(0x4F83B0, self); }
inline s32 GuiWidget_SetUniformScale(Word self, Word a1) { return call<s32>(0x4FB9E0, self, {a1}); }
inline Object_17* AwardRecord_DestroyActualStorage(Word self) { return call<Object_17*>(0x501FA0, self); }
inline s32 AwardRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0050A210, 0x50A210, self, {a1}); }
inline s32 AwardTable_FindRecord(Word self, Word a1) { return callVia<s32>(k3_0050FC30, 0x50FC30, self, {a1}); }
inline s32 FrontEndFrame_SetFlag(Word self, Word ebx_) { return callWith<s32>(0x518B90, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x518D60, self, edx_, {a1, a2}); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, 0x531B00, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return call<s32>(0x54A0C0, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0x54B530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 SessionBrowserRow_SetConnectionIcons(Word self, Word edx_) { return callRegistersVia<s32>(k3_00578320, 0x578320, self, edx_); }
inline s32 MultiModeSelector_SetMode(Word self) { return call<s32>(0x5D5660, self); }
inline Object_17* MultiMainMenu_RefreshOnlineState(Word self, Word ebx_) { return callWith<Object_17*>(0x5E7900, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MultiMainMenuScreen_UpdateSessionList(Word self) { return call<s32>(0x5E9BE0, self); }
inline s32 MultiModeSelectorScreen_RefreshServerInfo(Word self) { return callVia<s32>(k3_005EBDD0, 0x5EBDD0, self); }
inline s32 MultiModeSelectorScreen_RefreshMapList(Word self) { return callVia<s32>(k3_005EC250, 0x5EC250, self); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, 0x683300, self, {a1, a2, a3}); }
inline s32 GuiScroller_EndThumbDrag(Word self) { return callVia<s32>(k3_00683320, 0x683320, self); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, 0x6834A0, self, {a1}); }
inline s32 GuiScroller_ScrollTowardStart(Word self, Word a1) { return callVia<s32>(k3_00683680, 0x683680, self, {a1}); }
inline s32 GuiScroller_ScrollTowardEnd(Word self, Word a1) { return callVia<s32>(k3_00683700, 0x683700, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
inline s32 GuiScroller_Update(Word self, Word a1) { return callVia<s32>(k3_00683820, 0x683820, self, {a1}); }
inline s32 GuiScroller_BeginThumbDrag(Word self) { return callVia<s32>(k3_00683A40, 0x683A40, self); }
inline bool MenuManager_HasScreen(Word self, Word a1, Word a2) { return callVia<bool>(k3_00687860, 0x687860, self, {a1, a2}); }
inline s32 Session_SetMode(Word self, Word a1) { return call<s32>(0x76FAD0, self, {a1}); }
inline s32 PlayerProfile_SetDisplayName(Word self, Word a1) { return callVia<s32>(k3_007F9340, 0x7F9340, self, {a1}); }
}
}
