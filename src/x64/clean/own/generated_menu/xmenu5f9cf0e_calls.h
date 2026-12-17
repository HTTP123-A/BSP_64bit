// xmenu5f9cf0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5f9cf0e_types.h"

namespace game::xmenu5f9cf0e {
constexpr u32 kFunction_5FD420 = game::exe::fn::shared::fn_5FD420;
constexpr u32 kFunction_HintDefinitionRecord_Destruct = game::exe::fn::menu::endPart;
constexpr u32 kTable_HudOrder = game::exe::vtable::HudOrder;   // table of functions
constexpr u32 kTable_SessionMessage81 = game::exe::vtable::SellMessage;   // table of functions
constexpr u32 kTable_SessionMessage87 = game::exe::var::planes::landedMessage;   // table of functions
constexpr u32 kText_attack = game::exe::var::text::attack;   // "attack"
constexpr u32 kText_cancel_Icon = game::exe::var::text::cancel_Icon;   // "cancel_Icon"
constexpr u32 kText_info_Text = game::exe::var::text::info_Text;   // "info_Text"
constexpr u32 kText_ingame_pause_multi_title = game::exe::var::text::ingame_pause_multi_title;   // "ingame.pause_multi_title"
constexpr u32 kText_ingame_paused = game::exe::var::text::ingame_paused;   // "ingame.paused"
constexpr u32 kText_plane_attack_Icon = game::exe::var::text::plane_attack_Icon;   // "plane_attack_Icon"
constexpr u32 kText_plane_formation_Icon = game::exe::var::text::plane_formation_Icon;   // "plane_formation_Icon"
constexpr u32 kText_plane_landing_Icon = game::exe::var::text::plane_landing_Icon;   // "plane_landing_Icon"
constexpr u32 kText_plane_retreat_Icon = game::exe::var::text::plane_retreat_Icon;   // "plane_retreat_Icon"
constexpr u32 kText_regroup = game::exe::var::text::regroup;   // "regroup"
constexpr u32 kText_repair_frame_Icon = game::exe::var::text::repair_frame_Icon;   // "repair_frame_Icon"
constexpr u32 kText_repair_glass_Icon = game::exe::var::text::repair_glass_Icon;   // "repair_glass_Icon"
constexpr u32 kText_repair_hl_east_Icon = game::exe::var::text::repair_hl_east_Icon;   // "repair_hl_east_Icon"
constexpr u32 kText_repair_hl_middle_Icon = game::exe::var::text::repair_hl_middle_Icon;   // "repair_hl_middle_Icon"
constexpr u32 kText_repair_hl_north_Icon = game::exe::var::text::repair_hl_north_Icon;   // "repair_hl_north_Icon"
constexpr u32 kText_repair_hl_south_Icon = game::exe::var::text::repair_hl_south_Icon;   // "repair_hl_south_Icon"
constexpr u32 kText_repair_hl_west_Icon = game::exe::var::text::repair_hl_west_Icon;   // "repair_hl_west_Icon"
constexpr u32 kText_ship_attack_Icon = game::exe::var::text::ship_attack_Icon;   // "ship_attack_Icon"
constexpr u32 kText_ship_formation_Icon = game::exe::var::text::ship_formation_Icon;   // "ship_formation_Icon"
constexpr u32 kText_ship_leave_form_Icon = game::exe::var::text::ship_leave_form_Icon;   // "ship_leave_form_Icon"
constexpr u32 kText_ship_plane_agressive_Icon = game::exe::var::text::ship_plane_agressive_Icon;   // "ship_plane_agressive_Icon"
constexpr u32 kText_ship_plane_defensive_Icon = game::exe::var::text::ship_plane_defensive_Icon;   // "ship_plane_defensive_Icon"
constexpr u32 kText_ship_plane_move_Icon = game::exe::var::text::ship_plane_move_Icon;   // "ship_plane_move_Icon"
constexpr u32 kText_ship_sell_Icon = game::exe::var::text::ship_sell_Icon;   // "ship_sell_Icon"
inline Ref<Object_28>& g_E188A8 = global<Ref<Object_28>>(game::exe::var::theGame);
inline Ref<Plane>& g_E188D8 = global<Ref<Plane>>(game::exe::var::playerObject);
inline Ref<FrontEndManager>& g_E198C4 = global<Ref<FrontEndManager>>(game::exe::var::view);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(game::exe::var::missionEvents);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, game::exe::fn::hud::BSP_GuiListbox_ClearRows, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline Object_8* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<Object_8*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 function_AA85B0(Word self, Word a1) { return callVia<s32>(k3_00AA85B0, game::exe::fn::shared::fn_AA85B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_00465080, game::exe::fn::planes::targetOfUnit, self, {a1, a2}); }
inline s32 InputManager_GetSingleton(Word self) { return callVia<s32>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 FrontEndFrame_SelectDefault() { return callVia<s32>(k3_004C9680, game::exe::fn::pause::leave, 0); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00518D60, game::exe::fn::app::BSP_FrontEndFrame_Select, self, edx_, {a1, a2}); }
inline s32 HudLimboScreen_SetState(Word self, Word a1) { return callVia<s32>(k3_00565FB0, game::exe::fn::planes::showLostScreen, self, {a1}); }
inline s32 HudOrderScreen_Close(Word self) { return callVia<s32>(k3_005F9520, game::exe::fn::hud::BSP_HudOrderScreen_Close, self); }
inline s32 function_5FD120(Word self, Word a1) { return callVia<s32>(k3_005FD120, game::exe::fn::other::fn_5FD120, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, game::exe::fn::message::sendRole, self, {a1, a2}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, game::exe::fn::unit::orderGiven, self, {a1, a2, a3}); }
inline s32 Plane_ResolveReturnToBase(Word self, Word a1) { return callVia<s32>(k3_007F16D0, game::exe::fn::planes::findWayHome, self, {a1}); }
inline s32 WarningManager_ReportConfirm(Word self, Word a1, Word a2) { return callVia<s32>(k3_00977BA0, game::exe::fn::other::BSP_WarningManager_ReportConfirm, self, {a1, a2}); }
}
}
