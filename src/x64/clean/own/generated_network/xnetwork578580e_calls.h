// xnetwork578580e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork578580e_types.h"

namespace game::xnetwork578580e {
constexpr u32 kText_Connection_Group = 0xCEF170;   // "Connection_Group"
constexpr u32 kText_FE_multi_browser_title = 0xCEF22C;   // "FE.multi_browser_title"
constexpr u32 kText_mode_Text = 0xCEF194;   // "mode_Text"
constexpr u32 kText_players_Text = 0xCEF184;   // "players_Text"
constexpr u32 kText_scroll_left_Icon = 0xCEF0BC;   // "scroll_left_Icon"
constexpr u32 kText_scroll_right_Icon = 0xCEF0D0;   // "scroll_right_Icon"
constexpr u32 kText_server_Text = 0xCEF1A0;   // "server_Text"
inline s32& g_E086C0 = global<s32>(0xE086C0);
inline u8& g_E08700 = global<u8>(0xE08700);
inline u8& g_E08701 = global<u8>(0xE08701);
inline u8& g_E08702 = global<u8>(0xE08702);
inline float& g_E08760 = global<float>(0xE08760);
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(0xE188A8);
inline float& g_E19498 = global<float>(0xE19498);
inline float& g_E1949C = global<float>(0xE1949C);
inline float& g_E194A0 = global<float>(0xE194A0);
inline float& g_E194A4 = global<float>(0xE194A4);
inline u8& g_E194A8 = global<u8>(0xE194A8);
inline s32& g_E19610 = global<s32>(0xE19610);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(0xE198B4);
inline Ref<Object_37>& g_F8A2FC = global<Ref<Object_37>>(0xF8A2FC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline s32 cNetworkClient_PollCreateResult(Word self) { return callVia<s32>(k3_00A39750, 0xA39750, self); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, 0xA3EAC0, self); }
inline s32 function_A4D440(Word a1, Word a2, Word a3) { return call<s32>(0xA4D440, 0, {a1, a2, a3}); }
inline s32 InputManager_Update(Word self, Word a1) { return call<s32>(0xA92C40, self, {a1}); }
inline GuiWidget* STL_inst(Word self, Word a1) { return call<GuiWidget*>(0xA9BE00, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline s32 GuiListbox_Clear(Word self) { return call<s32>(0xA9CDC0, self); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, 0xA9D750, self, {a1, a2, a3}); }
inline SessionBrowserRow* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<SessionBrowserRow*>(0xAA7E00, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(0xAAB4C0, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xABB000, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415510, self, edx_); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 STL_inst_425E50(Word self) { return call<s32>(0x425E50, self); }
inline String* NativeString_FromInt(Word self, Word a1) { return call<String*>(0x4260B0, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
inline s32 NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return call<s32>(0x436630, self, {a1}); }
inline bool Game_HasLocalPlayerSlot(Word self) { return callVia<bool>(k3_004B6BC0, 0x4B6BC0, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return call<bool>(0x4C43C0, 0, {a1}); }
inline bool InputManager_IsActionHeld(Word a1) { return call<bool>(0x4C5090, 0, {a1}); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return call<bool>(0x4D92B0, self, {a1}); }
inline Object_50* function_4E7AE0() { return call<Object_50*>(0x4E7AE0, 0); }
inline s32 function_4F02E0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4F02E0, self, {a1, a2, a3, a4, a5}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x518D60, self, edx_, {a1, a2}); }
inline s32 MultiSessionBrowserScreen_GetSelectedSessionIndex(Word self) { return call<s32>(0x5661C0, self); }
inline SessionRecord* function_566370(Word self, Word a1) { return callVia<SessionRecord*>(k3_00566370, 0x566370, self, {a1}); }
inline SessionRecord* function_5663B0(Word self, Word a1) { return call<SessionRecord*>(0x5663B0, self, {a1}); }
inline s32 MultiSessionBrowserScreen_LayoutFilterRows(Word self) { return callVia<s32>(k3_00568930, 0x568930, self); }
inline s32 MultiSessionBrowserScreen_BackFromResults() { return callVia<s32>(k3_00568CB0, 0x568CB0, 0); }
inline u64 MultiSessionBrowserScreen_GetSelectedXuid(Word self) { call(0x568D40, self); return bothWords(); }
inline s32 MultiSessionBrowserScreen_SelectToggle(Word self, Word a1) { return callVia<s32>(k3_00568DF0, 0x568DF0, self, {a1}); }
inline s32 function_56A090(Word self, Word a1) { return call<s32>(0x56A090, self, {a1}); }
inline s32 MultiSessionBrowserScreen_FocusList(Word self, Word a1) { return callVia<s32>(k3_0056AA70, 0x56AA70, self, {a1}); }
inline s32 MultiSessionBrowserScreen_ReturnToList(Word self) { return callVia<s32>(k3_0056AAD0, 0x56AAD0, self); }
inline s32 MultiSessionBrowserScreen_MoveSelection(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0056B610, 0x56B610, self, {a1, a2, a3, a4}); }
inline Object_36* SessionBrowser_FindSessionById(Word self, Word a1, Word a2) { return callVia<Object_36*>(k3_0056B850, 0x56B850, self, {a1, a2}); }
inline s32 MultiSessionBrowserScreen_RefreshFilterRows(Word self) { return call<s32>(0x56DD80, self); }
inline s32 MultiSessionBrowserScreen_BeginFilterEdit(Word self) { return callVia<s32>(k3_0056E360, 0x56E360, self); }
inline s32 MultiSessionBrowserScreen_UpdateCommandBar(Word self) { return call<s32>(0x56E3E0, self); }
inline s32 MultiSessionBrowserScreen_FilterValueDown(Word self, Word ebx_) { return callWith<s32>(0x56EE00, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MultiSessionBrowserScreen_FilterValueUp(Word self, Word ebx_) { return callWith<s32>(0x56EFB0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MultiSessionBrowserScreen_PrepareEnter(Word self) { return call<s32>(0x570300, self); }
inline s32 function_571FD0(Word self, Word a1, Word a2) { return call<s32>(0x571FD0, self, {a1, a2}); }
inline s32* function_5732C0(Word self, Word a1) { return callVia<s32*>(k3_005732C0, 0x5732C0, self, {a1}); }
inline bool SessionRecord_IsJoinable(Word self) { return callVia<bool>(k3_00574100, 0x574100, self); }
inline s32 function_575E80(Word self, Word a1) { return callVia<s32>(k3_00575E80, 0x575E80, self, {a1}); }
inline s32 MultiLobbyOptionRegistry_GetSingleton(Word self) { return call<s32>(0x576B10, self); }
inline s32 MultiSessionBrowserScreen_RefreshRowDetails(Word self) { return call<s32>(0x577650, self); }
inline s32 SessionBrowserRow_SetConnectionIcons(Word self, Word edx_) { return callRegistersVia<s32>(k3_00578320, 0x578320, self, edx_); }
inline s32 MultiSessionBrowserScreen_BuildRows(Word self, Word a1) { return call<s32>(0x5789C0, self, {a1}); }
inline s32 MultiSessionBrowserScreen_SetPage(Word self, Word ebx_, Word a1) { return callWith<s32>(0x57A0F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 MultiSessionBrowserScreen_ApplyFilterEdit(Word self) { return callVia<s32>(k3_0057A910, 0x57A910, self); }
inline s32 MultiSessionBrowserScreen_JoinSession(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0x57A9C0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 MultiSessionBrowserScreen_FinishJoin(Word self) { return call<s32>(0x57AC10, self); }
inline s32 MultiSessionBrowserScreen_JoinSelected(Word self) { return call<s32>(0x57AE50, self); }
inline s32 MultiSessionBrowserScreen_PollSessionList(Word self) { return callVia<s32>(k3_0057B530, 0x57B530, self); }
inline Object_46* function_5C4800(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_46*>(0x5C4800, self, {a1, a2, a3, a4}); }
inline s32 function_5C4A40(Word self, Word a1) { return call<s32>(0x5C4A40, self, {a1}); }
inline Object_51* function_5C65D0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_51*>(0x5C65D0, self, {a1, a2, a3, a4}); }
inline s32 MultiErrorScreen_SetErrorCode(Word self, Word a1) { return call<s32>(0x5D2E70, self, {a1}); }
inline s32 GuiScroller_Update(Word self, Word a1) { return callVia<s32>(k3_00683820, 0x683820, self, {a1}); }
inline s32 InterfaceManager_RequestCount(Word self) { return callVia<s32>(k3_006878D0, 0x6878D0, self); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return call<s32>(0x6881F0, self); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, 0x688AD0, self, {a1}); }
inline s32 MultiMenu_LeaveToMainInterface(Word self) { return callVia<s32>(k3_00688C70, 0x688C70, self); }
inline s32 function_76A7A0(Word self, Word a1) { return callVia<s32>(k3_0076A7A0, 0x76A7A0, self, {a1}); }
inline s32 Session_SetMode(Word self, Word a1) { return call<s32>(0x76FAD0, self, {a1}); }
inline s32 ByteListRecord_Assign(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_007FBA30, 0x7FBA30, self, {a1, a2, a3, a4, a5}); }
}
}
