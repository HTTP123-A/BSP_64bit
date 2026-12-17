// xai538f80f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai538f80f_types.h"

namespace game::xai538f80f {
constexpr u32 kFunction_HudFormationScreen_ReadNavigationActions = game::exe::fn::ai::BSP_HudFormationScreen_ReadNavigationActions;
constexpr u32 kText_FlagJP_Icon = game::exe::var::text::FlagJP_Icon;   // "FlagJP_Icon"
constexpr u32 kText_FlagUS_Icon = game::exe::var::text::FlagUS_Icon;   // "FlagUS_Icon"
constexpr u32 kText_GUI_classicons = game::exe::var::text::GUI_classicons;   // "GUI_classicons"
constexpr u32 kText_GUI_formation = game::exe::var::text::GUI_formation;   // "GUI_formation"
constexpr u32 kText_GUI_formationOvrly = game::exe::var::text::GUI_formationOvrly;   // "GUI_formationOvrly"
constexpr u32 kText_GUI_formation_circle = game::exe::var::text::GUI_formation_circle;   // "GUI_formation_circle"
constexpr u32 kText_GUI_unit = game::exe::var::text::GUI_unit;   // "GUI_unit"
constexpr u32 kText_Jobboldali_Listbox = game::exe::var::text::Jobboldali_Listbox;   // "Jobboldali_Listbox"
constexpr u32 kText_all_ship_leave_form_Icon = game::exe::var::text::all_ship_leave_form_Icon;   // "all_ship_leave_form_Icon"
constexpr u32 kText_cancel_Icon = game::exe::var::text::cancel_Icon;   // "cancel_Icon"
constexpr u32 kText_circle_Group = game::exe::var::text::circle_Group;   // "circle_Group"
constexpr u32 kText_form_gem_Icon = game::exe::var::text::form_gem_Icon;   // "form_gem_Icon"
constexpr u32 kText_form_line_Icon = game::exe::var::text::form_line_Icon;   // "form_line_Icon"
constexpr u32 kText_form_side_Icon = game::exe::var::text::form_side_Icon;   // "form_side_Icon"
constexpr u32 kText_guialphastencildiff_mshd = game::exe::var::text::guialphastencildiff_mshd;   // "guialphastencildiff.mshd"
constexpr u32 kText_guialphawrite_mshd = game::exe::var::text::guialphawrite_mshd;   // "guialphawrite.mshd"
constexpr u32 kText_info_Text = game::exe::var::text::info_Text;   // "info_Text"
constexpr u32 kText_map_class_Icon = game::exe::var::text::map_class_Icon;   // "map_class_Icon"
constexpr u32 kText_map_texturednonormal_ocean_mshd = game::exe::var::text::map_texturednonormal_ocean_mshd;   // "map_texturednonormal_ocean.mshd"
constexpr u32 kText_mapzone = game::exe::var::text::mapzone;   // "mapzone"
constexpr u32 kText_repair_frame_Icon = game::exe::var::text::repair_frame_Icon;   // "repair_frame_Icon"
constexpr u32 kText_repair_glass_Icon = game::exe::var::text::repair_glass_Icon;   // "repair_glass_Icon"
constexpr u32 kText_repair_hl_east_Icon = game::exe::var::text::repair_hl_east_Icon;   // "repair_hl_east_Icon"
constexpr u32 kText_repair_hl_middle_Icon = game::exe::var::text::repair_hl_middle_Icon;   // "repair_hl_middle_Icon"
constexpr u32 kText_repair_hl_north_Icon = game::exe::var::text::repair_hl_north_Icon;   // "repair_hl_north_Icon"
constexpr u32 kText_repair_hl_south_Icon = game::exe::var::text::repair_hl_south_Icon;   // "repair_hl_south_Icon"
constexpr u32 kText_repair_hl_west_Icon = game::exe::var::text::repair_hl_west_Icon;   // "repair_hl_west_Icon"
constexpr u32 kText_ship_plane_agressive_Icon = game::exe::var::text::ship_plane_agressive_Icon;   // "ship_plane_agressive_Icon"
constexpr u32 kText_ship_plane_defensive_Icon = game::exe::var::text::ship_plane_defensive_Icon;   // "ship_plane_defensive_Icon"
constexpr u32 kText_unit_HP_damage_Icon = game::exe::var::text::unit_HP_damage_Icon;   // "unit_HP_damage_Icon"
constexpr u32 kText_unit_HP_healthy_Icon = game::exe::var::text::unit_HP_healthy_Icon;   // "unit_HP_healthy_Icon"
constexpr u32 kText_unit_command_Icon = game::exe::var::text::unit_command_Icon;   // "unit_command_Icon"
constexpr u32 kText_unit_name_Text = game::exe::var::text::unit_name_Text;   // "unit_name_Text"
constexpr u32 kText_unit_payload_Icon = game::exe::var::text::unit_payload_Icon;   // "unit_payload_Icon"
inline float& g_E0CF40 = global<float>(game::exe::var::data::data_E0CF40);
inline Ref<Object_11>& g_E188A8 = global<Ref<Object_11>>(game::exe::var::theGame);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline s32 GuiListbox_SetInputFilter(Word self, Word a1) { return callVia<s32>(k3_00A9AC70, game::exe::fn::camera::BSP_GuiListbox_SetInputFilter, self, {a1}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline GuiListbox* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiListbox*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline Object_15* Node_GetNameHeader(Word self) { return callVia<Object_15*>(k3_00B6D800, game::exe::fn::node::nameOf, self); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 Node_SetParent(Word self, Word a1) { return callVia<s32>(k3_00B6E680, game::exe::fn::node::putBelow, self, {a1}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, game::exe::fn::render::clearFlags, self, {a1}); }
inline s32 NativeResourceManager_LoadDefaultFactory(Word self, Word a1) { return callVia<s32>(k3_00B80D70, game::exe::fn::effects::loadDefaultResource, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_10* GameSettings_GetSingleton(Word self) { return callVia<Object_10*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 ResourceManager_GetSingleton(Word self) { return callVia<s32>(k3_004C1400, game::exe::fn::effects::resources, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline Object_25* function_5357E0(Word a1, Word a2, Word a3) { return callVia<Object_25*>(k3_005357E0, game::exe::fn::AI::fn_5357E0, 0, {a1, a2, a3}); }
inline Object_23* function_535880(Word a1, Word a2, Word a3) { return callVia<Object_23*>(k3_00535880, game::exe::fn::AI::fn_535880, 0, {a1, a2, a3}); }
inline s32 HudFormationScreen_BuildQuadModel(Word self, Word a1) { return callVia<s32>(k3_00536310, game::exe::fn::models::BSP_HudFormationScreen_BuildQuadModel, self, {a1}); }
inline s32 function_537B80(Word self, Word a1) { return callVia<s32>(k3_00537B80, game::exe::fn::other::fn_537B80, self, {a1}); }
inline s32 function_537E80(Word self, Word a1) { return callVia<s32>(k3_00537E80, game::exe::fn::other::fn_537E80, self, {a1}); }
inline s32 Simple3dScene_Init(Word self) { return callVia<s32>(k3_0093CCC0, game::exe::fn::app::BSP_Simple3dScene_Init, self); }
inline s32 MapScene_SetupOceanMaterials(Word self, Word a1, Word a2) { return callVia<s32>(k3_0093D2D0, game::exe::fn::render::BSP_MapScene_SetupOceanMaterials, self, {a1, a2}); }
inline s32 MapScene_BuildQuad(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_0093DE10, game::exe::fn::other::BSP_MapScene_BuildQuad, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
}
}
