// xmenu5f9cf0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5f9cf0e_types.h"

namespace game::xmenu5f9cf0e {
constexpr u32 kFunction_5FD420 = 0x5FD420;
constexpr u32 kFunction_HintDefinitionRecord_Destruct = 0x4C5720;
constexpr u32 kTable_HudOrder = 0xCF3BB8;   // table of functions
constexpr u32 kTable_SessionMessage81 = 0xCF3BA4;   // table of functions
constexpr u32 kTable_SessionMessage87 = 0xCECCB4;   // table of functions
constexpr u32 kText_attack = 0xCF3C9C;   // "attack"
constexpr u32 kText_cancel_Icon = 0xCED8D8;   // "cancel_Icon"
constexpr u32 kText_info_Text = 0xCED834;   // "info_Text"
constexpr u32 kText_ingame_pause_multi_title = 0xCF1DC8;   // "ingame.pause_multi_title"
constexpr u32 kText_ingame_paused = 0xCF1DE4;   // "ingame.paused"
constexpr u32 kText_plane_attack_Icon = 0xCF3C3C;   // "plane_attack_Icon"
constexpr u32 kText_plane_formation_Icon = 0xCF3C7C;   // "plane_formation_Icon"
constexpr u32 kText_plane_landing_Icon = 0xCF3BD8;   // "plane_landing_Icon"
constexpr u32 kText_plane_retreat_Icon = 0xCF3BEC;   // "plane_retreat_Icon"
constexpr u32 kText_regroup = 0xCF3C94;   // "regroup"
constexpr u32 kText_repair_frame_Icon = 0xCED840;   // "repair_frame_Icon"
constexpr u32 kText_repair_glass_Icon = 0xCED854;   // "repair_glass_Icon"
constexpr u32 kText_repair_hl_east_Icon = 0xCED8B0;   // "repair_hl_east_Icon"
constexpr u32 kText_repair_hl_middle_Icon = 0xCED868;   // "repair_hl_middle_Icon"
constexpr u32 kText_repair_hl_north_Icon = 0xCED898;   // "repair_hl_north_Icon"
constexpr u32 kText_repair_hl_south_Icon = 0xCED880;   // "repair_hl_south_Icon"
constexpr u32 kText_repair_hl_west_Icon = 0xCED8C4;   // "repair_hl_west_Icon"
constexpr u32 kText_ship_attack_Icon = 0xCF3C28;   // "ship_attack_Icon"
constexpr u32 kText_ship_formation_Icon = 0xCF3C68;   // "ship_formation_Icon"
constexpr u32 kText_ship_leave_form_Icon = 0xCF3C00;   // "ship_leave_form_Icon"
constexpr u32 kText_ship_plane_agressive_Icon = 0xCED94C;   // "ship_plane_agressive_Icon"
constexpr u32 kText_ship_plane_defensive_Icon = 0xCED930;   // "ship_plane_defensive_Icon"
constexpr u32 kText_ship_plane_move_Icon = 0xCF3C50;   // "ship_plane_move_Icon"
constexpr u32 kText_ship_sell_Icon = 0xCF3C18;   // "ship_sell_Icon"
inline Ref<Object_28>& g_E188A8 = global<Ref<Object_28>>(0xE188A8);
inline Ref<Plane>& g_E188D8 = global<Ref<Plane>>(0xE188D8);
inline Ref<FrontEndManager>& g_E198C4 = global<Ref<FrontEndManager>>(0xE198C4);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(0xF8A0C4);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, 0xA9BEC0, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline Object_8* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<Object_8*>(0xAA7E00, self, {a1, a2}); }
inline s32 function_AA85B0(Word self, Word a1) { return callVia<s32>(k3_00AA85B0, 0xAA85B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_00465080, 0x465080, self, {a1, a2}); }
inline s32 InputManager_GetSingleton(Word self) { return call<s32>(0x4BEC00, self); }
inline s32 FrontEndFrame_SelectDefault() { return call<s32>(0x4C9680, 0); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x518D60, self, edx_, {a1, a2}); }
inline s32 HudLimboScreen_SetState(Word self, Word a1) { return call<s32>(0x565FB0, self, {a1}); }
inline s32 HudOrderScreen_Close(Word self) { return call<s32>(0x5F9520, self); }
inline s32 function_5FD120(Word self, Word a1) { return call<s32>(0x5FD120, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, 0x77C470, self, {a1, a2}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, 0x77D600, self, {a1, a2, a3}); }
inline s32 Plane_ResolveReturnToBase(Word self, Word a1) { return callVia<s32>(k3_007F16D0, 0x7F16D0, self, {a1}); }
inline s32 WarningManager_ReportConfirm(Word self, Word a1, Word a2) { return callVia<s32>(k3_00977BA0, 0x977BA0, self, {a1, a2}); }
}
}
