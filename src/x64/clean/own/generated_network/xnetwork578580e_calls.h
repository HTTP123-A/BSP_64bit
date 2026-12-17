// xnetwork578580e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork578580e_types.h"

namespace game::xnetwork578580e {
constexpr u32 kText_Connection_Group = game::exe::var::text::Connection_Group;   // "Connection_Group"
constexpr u32 kText_FE_multi_browser_title = game::exe::var::text::FE_multi_browser_title;   // "FE.multi_browser_title"
constexpr u32 kText_mode_Text = game::exe::var::text::mode_Text;   // "mode_Text"
constexpr u32 kText_players_Text = game::exe::var::text::players_Text;   // "players_Text"
constexpr u32 kText_scroll_left_Icon = game::exe::var::text::scroll_left_Icon;   // "scroll_left_Icon"
constexpr u32 kText_scroll_right_Icon = game::exe::var::text::scroll_right_Icon;   // "scroll_right_Icon"
constexpr u32 kText_server_Text = game::exe::var::text::server_Text;   // "server_Text"
inline s32& g_E086C0 = global<s32>(game::exe::var::data::data_E086C0);
inline u8& g_E08700 = global<u8>(game::exe::var::data::data_E08700);
inline u8& g_E08701 = global<u8>(game::exe::var::data::data_E08701);
inline u8& g_E08702 = global<u8>(game::exe::var::data::data_E08702);
inline float& g_E08760 = global<float>(game::exe::var::data::data_E08760);
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(game::exe::var::theGame);
inline float& g_E19498 = global<float>(game::exe::var::data::data_E19498);
inline float& g_E1949C = global<float>(game::exe::var::data::data_E1949C);
inline float& g_E194A0 = global<float>(game::exe::var::data::data_E194A0);
inline float& g_E194A4 = global<float>(game::exe::var::data::data_E194A4);
inline u8& g_E194A8 = global<u8>(game::exe::var::data::data_E194A8);
inline s32& g_E19610 = global<s32>(game::exe::var::menu::modeResetValue);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline Ref<Object_37>& g_F8A2FC = global<Ref<Object_37>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline s32 cNetworkClient_PollCreateResult(Word self) { return callVia<s32>(k3_00A39750, game::exe::fn::network::BSP_cNetworkClient_PollCreateResult, self); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline s32 function_A4D440(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D440, game::exe::fn::network::showGamerCard, 0, {a1, a2, a3}); }
inline s32 InputManager_Update(Word self, Word a1) { return callVia<s32>(k3_00A92C40, game::exe::fn::input::update, self, {a1}); }
inline GuiWidget* STL_inst(Word self, Word a1) { return callVia<GuiWidget*>(k3_00A9BE00, game::exe::fn::other::STL_inst_00a9be00, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiListbox_Clear(Word self) { return callVia<s32>(k3_00A9CDC0, game::exe::fn::hud::BSP_GuiListbox_Clear, self); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline SessionBrowserRow* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<SessionBrowserRow*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415510, game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 STL_inst_425E50(Word self) { return callVia<s32>(k3_00425E50, game::exe::fn::other::STL_inst_00425e50, self); }
inline String* NativeString_FromInt(Word self, Word a1) { return callVia<String*>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline s32 NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return callVia<s32>(k3_00436630, game::exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes, self, {a1}); }
inline bool Game_HasLocalPlayerSlot(Word self) { return callVia<bool>(k3_004B6BC0, game::exe::fn::other::BSP_Game_HasLocalPlayerSlot, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return callVia<bool>(k3_004C43C0, game::exe::fn::input::actionPressed, 0, {a1}); }
inline bool InputManager_IsActionHeld(Word a1) { return callVia<bool>(k3_004C5090, game::exe::fn::camera::BSP_InputManager_IsActionHeld, 0, {a1}); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return callVia<bool>(k3_004D92B0, game::exe::fn::input::actionRepeats, self, {a1}); }
inline Object_50* function_4E7AE0() { return callVia<Object_50*>(k3_004E7AE0, game::exe::fn::other::fn_4E7AE0, 0); }
inline s32 function_4F02E0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004F02E0, game::exe::fn::other::fn_4F02E0, self, {a1, a2, a3, a4, a5}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00518D60, game::exe::fn::app::BSP_FrontEndFrame_Select, self, edx_, {a1, a2}); }
inline s32 MultiSessionBrowserScreen_GetSelectedSessionIndex(Word self) { return callVia<s32>(k3_005661C0, game::exe::fn::network::BSP_MultiSessionBrowserScreen_GetSelectedSession, self); }
inline SessionRecord* function_566370(Word self, Word a1) { return callVia<SessionRecord*>(k3_00566370, game::exe::fn::network::fn_566370, self, {a1}); }
inline SessionRecord* function_5663B0(Word self, Word a1) { return callVia<SessionRecord*>(k3_005663B0, game::exe::fn::network::fn_5663B0, self, {a1}); }
inline s32 MultiSessionBrowserScreen_LayoutFilterRows(Word self) { return callVia<s32>(k3_00568930, game::exe::fn::network::BSP_MultiSessionBrowserScreen_LayoutFilterRows, self); }
inline s32 MultiSessionBrowserScreen_BackFromResults() { return callVia<s32>(k3_00568CB0, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BackFromResults, 0); }
inline u64 MultiSessionBrowserScreen_GetSelectedXuid(Word self) { callVia<u32>(k3_00568D40, game::exe::fn::network::BSP_MultiSessionBrowserScreen_GetSelectedXuid, self); return bothWords(); }
inline s32 MultiSessionBrowserScreen_SelectToggle(Word self, Word a1) { return callVia<s32>(k3_00568DF0, game::exe::fn::network::BSP_MultiSessionBrowserScreen_SelectToggle, self, {a1}); }
inline s32 function_56A090(Word self, Word a1) { return callVia<s32>(k3_0056A090, game::exe::fn::other::fn_56A090, self, {a1}); }
inline s32 MultiSessionBrowserScreen_FocusList(Word self, Word a1) { return callVia<s32>(k3_0056AA70, game::exe::fn::network::BSP_MultiSessionBrowserScreen_FocusList, self, {a1}); }
inline s32 MultiSessionBrowserScreen_ReturnToList(Word self) { return callVia<s32>(k3_0056AAD0, game::exe::fn::network::BSP_MultiSessionBrowserScreen_ReturnToList, self); }
inline s32 MultiSessionBrowserScreen_MoveSelection(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0056B610, game::exe::fn::network::BSP_MultiSessionBrowserScreen_MoveSelection, self, {a1, a2, a3, a4}); }
inline Object_36* SessionBrowser_FindSessionById(Word self, Word a1, Word a2) { return callVia<Object_36*>(k3_0056B850, game::exe::fn::network::BSP_SessionBrowser_FindSessionById, self, {a1, a2}); }
inline s32 MultiSessionBrowserScreen_RefreshFilterRows(Word self) { return callVia<s32>(k3_0056DD80, game::exe::fn::network::BSP_MultiSessionBrowserScreen_RefreshFilterRows, self); }
inline s32 MultiSessionBrowserScreen_BeginFilterEdit(Word self) { return callVia<s32>(k3_0056E360, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BeginFilterEdit, self); }
inline s32 MultiSessionBrowserScreen_UpdateCommandBar(Word self) { return callVia<s32>(k3_0056E3E0, game::exe::fn::network::BSP_MultiSessionBrowserScreen_UpdateCommandBar, self); }
inline s32 MultiSessionBrowserScreen_FilterValueDown(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::network::BSP_MultiSessionBrowserScreen_FilterValueDown, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MultiSessionBrowserScreen_FilterValueUp(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::network::BSP_MultiSessionBrowserScreen_FilterValueUp, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MultiSessionBrowserScreen_PrepareEnter(Word self) { return callVia<s32>(k3_00570300, game::exe::fn::network::BSP_MultiSessionBrowserScreen_PrepareEnter, self); }
inline s32 function_571FD0(Word self, Word a1, Word a2) { return callVia<s32>(k3_00571FD0, game::exe::fn::other::fn_571FD0, self, {a1, a2}); }
inline s32* function_5732C0(Word self, Word a1) { return callVia<s32*>(k3_005732C0, game::exe::fn::network::fn_5732C0, self, {a1}); }
inline bool SessionRecord_IsJoinable(Word self) { return callVia<bool>(k3_00574100, game::exe::fn::network::BSP_SessionRecord_IsJoinable, self); }
inline s32 function_575E80(Word self, Word a1) { return callVia<s32>(k3_00575E80, game::exe::fn::network::fn_575E80, self, {a1}); }
inline s32 MultiLobbyOptionRegistry_GetSingleton(Word self) { return callVia<s32>(k3_00576B10, game::exe::fn::network::BSP_MultiLobbyOptionRegistry_GetSingleton, self); }
inline s32 MultiSessionBrowserScreen_RefreshRowDetails(Word self) { return callVia<s32>(k3_00577650, game::exe::fn::network::BSP_MultiSessionBrowserScreen_RefreshRowDetails, self); }
inline s32 SessionBrowserRow_SetConnectionIcons(Word self, Word edx_) { return callRegistersVia<s32>(k3_00578320, game::exe::fn::hud::BSP_SessionBrowserRow_SetConnectionIcons, self, edx_); }
inline s32 MultiSessionBrowserScreen_BuildRows(Word self, Word a1) { return callVia<s32>(k3_005789C0, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildRows, self, {a1}); }
inline s32 MultiSessionBrowserScreen_SetPage(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::network::BSP_MultiSessionBrowserScreen_SetPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 MultiSessionBrowserScreen_ApplyFilterEdit(Word self) { return callVia<s32>(k3_0057A910, game::exe::fn::network::BSP_MultiSessionBrowserScreen_ApplyFilterEdit, self); }
inline s32 MultiSessionBrowserScreen_JoinSession(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::network::BSP_MultiSessionBrowserScreen_JoinSession, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 MultiSessionBrowserScreen_FinishJoin(Word self) { return callVia<s32>(k3_0057AC10, game::exe::fn::network::BSP_MultiSessionBrowserScreen_FinishJoin, self); }
inline s32 MultiSessionBrowserScreen_JoinSelected(Word self) { return callVia<s32>(k3_0057AE50, game::exe::fn::network::BSP_MultiSessionBrowserScreen_JoinSelected, self); }
inline s32 MultiSessionBrowserScreen_PollSessionList(Word self) { return callVia<s32>(k3_0057B530, game::exe::fn::network::BSP_MultiSessionBrowserScreen_PollSessionList, self); }
inline Object_46* function_5C4800(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_46*>(k3_005C4800, game::exe::fn::other::fn_5C4800, self, {a1, a2, a3, a4}); }
inline s32 function_5C4A40(Word self, Word a1) { return callVia<s32>(k3_005C4A40, game::exe::fn::other::fn_5C4A40, self, {a1}); }
inline Object_51* function_5C65D0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_51*>(k3_005C65D0, game::exe::fn::other::fn_5C65D0, self, {a1, a2, a3, a4}); }
inline s32 MultiErrorScreen_SetErrorCode(Word self, Word a1) { return callVia<s32>(k3_005D2E70, game::exe::fn::other::BSP_MultiErrorScreen_SetErrorCode, self, {a1}); }
inline s32 GuiScroller_Update(Word self, Word a1) { return callVia<s32>(k3_00683820, game::exe::fn::hud::BSP_GuiScroller_Update, self, {a1}); }
inline s32 InterfaceManager_RequestCount(Word self) { return callVia<s32>(k3_006878D0, game::exe::fn::other::BSP_InterfaceManager_RequestCount, self); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return callVia<s32>(k3_006881F0, game::exe::fn::menu::popNetworkScreen, self); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, game::exe::fn::menu::pushNetworkScreen, self, {a1}); }
inline s32 MultiMenu_LeaveToMainInterface(Word self) { return callVia<s32>(k3_00688C70, game::exe::fn::hud::BSP_MultiMenu_LeaveToMainInterface, self); }
inline s32 function_76A7A0(Word self, Word a1) { return callVia<s32>(k3_0076A7A0, game::exe::fn::network::fn_76A7A0, self, {a1}); }
inline s32 Session_SetMode(Word self, Word a1) { return callVia<s32>(k3_0076FAD0, game::exe::fn::menu::setSession, self, {a1}); }
inline s32 ByteListRecord_Assign(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_007FBA30, game::exe::fn::other::BSP_ByteListRecord_Assign, self, {a1, a2, a3, a4, a5}); }
}
}
