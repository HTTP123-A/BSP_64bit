// xmenu5161c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5161c0e_types.h"

namespace game::xmenu5161c0e {
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_P_Q = game::exe::var::menu::textPQ;   // "P}Q"
constexpr u32 kText__0_Q = game::exe::var::menu::text0Q;   // "0}Q"
constexpr u32 kText__99999 = game::exe::var::rdata::rdata_CEC170;   // "99999"
constexpr u32 kText_frame_flag_Icon = game::exe::var::text::frame_flag_Icon;   // "frame_flag_Icon"
constexpr u32 kText_ingame_pilotai = game::exe::var::text::ingame_pilotai;   // "ingame.pilotai"
constexpr u32 kText_ingame_pilotplayer = game::exe::var::text::ingame_pilotplayer;   // "ingame.pilotplayer"
constexpr u32 kText_role_Text = game::exe::var::text::role_Text;   // "role_Text"
constexpr u32 kText_szarnyas_FrameBox = game::exe::var::text::szarnyas_FrameBox;   // "szarnyas_FrameBox"
constexpr u32 kText_title_Text = game::exe::var::text::title_Text;   // "title_Text"
inline s32* const table_E08500 = &global<s32>(game::exe::var::data::data_E08500);
inline s32* const table_E08604 = &global<s32>(game::exe::var::data::data_E08604);
inline s32* const table_E0862C = &global<s32>(game::exe::var::data::data_E0862C);
inline Ref<FrontEndFrame>& g_E08654 = global<Ref<FrontEndFrame>>(game::exe::var::data::data_E08654);
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(game::exe::var::theGame);
inline s32& g_E18D80 = global<s32>(game::exe::var::data::data_E18D80);
inline s32& g_E18D84 = global<s32>(game::exe::var::menu::frameSelectValue);
inline s32& g_E18D88 = global<s32>(game::exe::var::menu::frameSelectWithTitleValue);
inline s32& g_E18D8C = global<s32>(game::exe::var::menu::frameSelectWithTitleValue2);
inline Ref<Object_8>& g_E198AC = global<Ref<Object_8>>(game::exe::var::menus::main);
inline Ref<FrontEndManager>& g_E198C4 = global<Ref<FrontEndManager>>(game::exe::var::view);
namespace exe {
inline Object_13* STL_inst(Word self, Word a1) { return callVia<Object_13*>(k3_00A9BE00, game::exe::fn::other::STL_inst_00a9be00, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline Object_7* function_A9CA00(Word self) { return callVia<Object_7*>(k3_00A9CA00, game::exe::fn::other::fn_A9CA00, self); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline Object_19* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<Object_19*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_30* GuiWidget_GetSize(Word self) { return callVia<Object_30*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiText*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 function_BF8417(Word a1) { return callVia<s32>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline Object_27* FrontEndFrame_GetOrCreate(Word self) { return callVia<Object_27*>(k3_004C1AC0, game::exe::fn::menu::frameOwner, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline s32 function_4D6790(Word self, Word a1) { return callVia<s32>(k3_004D6790, game::exe::fn::gui::addPage, self, {a1}); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline bool TacticalLibraryScreen_IsEntryUnlocked(Word self) { return callVia<bool>(k3_004FC9D0, game::exe::fn::other::BSP_TacticalLibraryScreen_IsEntryUnlocked, self); }
inline s32 TacticalLibraryScreen_FindRowById(Word self, Word a1) { return callVia<s32>(k3_004FCB30, game::exe::fn::other::BSP_TacticalLibraryScreen_FindRowById, self, {a1}); }
inline s32 TacticalLibraryScreen_PlayEntryMovie(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibraryScreen_PlayEntryMovie, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 FrontEnd_ShowDifficultySelect(Word self) { return callVia<s32>(k3_004FF6F0, game::exe::fn::other::BSP_FrontEnd_ShowDifficultySelect, self); }
inline s32 TacticalLibraryScreen_SwitchView(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibraryScreen_SwitchView, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 TacticalLibraryScreen_OpenOrderOfBattleView(Word self) { return callVia<s32>(k3_00514FB0, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenOrderOfBattleView, self); }
inline s32 TacticalLibraryScreen_Back(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibraryScreen_Back, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 TacticalLibraryScreen_StepCarousel(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibraryScreen_StepCarousel, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 TacticalLibraryScreen_ApplyNoseArt(Word self) { return callVia<s32>(k3_005161C0, game::exe::fn::other::BSP_TacticalLibraryScreen_ApplyNoseArt, self); }
inline s32 HudPilotScreen_PulseAttachedKind25(Word self) { return callVia<s32>(k3_00519020, game::exe::fn::planes::BSP_HudPilotScreen_PulseAttachedKind25, self); }
inline s32 HudPilotScreen_UpdateBinocularView(Word a1) { return callVia<s32>(k3_005191B0, game::exe::fn::planes::BSP_HudPilotScreen_UpdateBinocularView, 0, {a1}); }
inline s32 PlanePilotView_BuildPlayerCommand(Word self, Word a1) { return callVia<s32>(k3_00519520, game::exe::fn::planes::BSP_PlanePilotView_BuildPlayerCommand, self, {a1}); }
inline s32 HudWeaponGroupScreen_Update(Word self) { return callVia<s32>(k3_005484F0, game::exe::fn::weaponGroups::update, self); }
inline s32 HudMarkersScreen_SetViewCentre(Word self, Word a1, Word a2) { return callVia<s32>(k3_00637620, game::exe::fn::hud::BSP_HudMarkersScreen_SetViewCentre, self, {a1, a2}); }
inline s32 InGameHudRoot_SetSpectatedUnit(Word self, Word a1) { return callVia<s32>(k3_00647300, game::exe::fn::unit::show, self, {a1}); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, game::exe::fn::hud::BSP_GuiScroller_SetAutoScroll, self, {a1, a2, a3}); }
inline s32 GuiScroller_BeginThumbDrag(Word self) { return callVia<s32>(k3_00683A40, game::exe::fn::hud::BSP_GuiScroller_BeginThumbDrag, self); }
inline bool Plane_IsLocalInputEnabled(Word self) { return callVia<bool>(k3_007BB9A0, game::exe::fn::planes::BSP_Plane_IsLocalInputEnabled, self); }
inline s32 Session_SendMessageE3(Word a1) { return callVia<s32>(k3_007F8690, game::exe::fn::network::BSP_Session_SendMessageE3, 0, {a1}); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, game::exe::fn::unit::isLocalPlayersRole, self, {a1}); }
}
}
