// xai538f80f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai538f80f_types.h"

namespace game::xai538f80f {
constexpr u32 kFunction_HudFormationScreen_ReadNavigationActions = 0x5353A0;
constexpr u32 kText_FlagJP_Icon = 0xCED818;   // "FlagJP_Icon"
constexpr u32 kText_FlagUS_Icon = 0xCED80C;   // "FlagUS_Icon"
constexpr u32 kText_GUI_classicons = 0xCED9A0;   // "GUI_classicons"
constexpr u32 kText_GUI_formation = 0xCED9B0;   // "GUI_formation"
constexpr u32 kText_GUI_formationOvrly = 0xCED968;   // "GUI_formationOvrly"
constexpr u32 kText_GUI_formation_circle = 0xCED97C;   // "GUI_formation_circle"
constexpr u32 kText_GUI_unit = 0xCED994;   // "GUI_unit"
constexpr u32 kText_Jobboldali_Listbox = 0xCED784;   // "Jobboldali_Listbox"
constexpr u32 kText_all_ship_leave_form_Icon = 0xCED8E4;   // "all_ship_leave_form_Icon"
constexpr u32 kText_cancel_Icon = 0xCED8D8;   // "cancel_Icon"
constexpr u32 kText_circle_Group = 0xCED7A8;   // "circle_Group"
constexpr u32 kText_form_gem_Icon = 0xCED900;   // "form_gem_Icon"
constexpr u32 kText_form_line_Icon = 0xCED920;   // "form_line_Icon"
constexpr u32 kText_form_side_Icon = 0xCED910;   // "form_side_Icon"
constexpr u32 kText_guialphastencildiff_mshd = 0xCED728;   // "guialphastencildiff.mshd"
constexpr u32 kText_guialphawrite_mshd = 0xCED76C;   // "guialphawrite.mshd"
constexpr u32 kText_info_Text = 0xCED834;   // "info_Text"
constexpr u32 kText_map_class_Icon = 0xCED798;   // "map_class_Icon"
constexpr u32 kText_map_texturednonormal_ocean_mshd = 0xCED744;   // "map_texturednonormal_ocean.mshd"
constexpr u32 kText_mapzone = 0xCED764;   // "mapzone"
constexpr u32 kText_repair_frame_Icon = 0xCED840;   // "repair_frame_Icon"
constexpr u32 kText_repair_glass_Icon = 0xCED854;   // "repair_glass_Icon"
constexpr u32 kText_repair_hl_east_Icon = 0xCED8B0;   // "repair_hl_east_Icon"
constexpr u32 kText_repair_hl_middle_Icon = 0xCED868;   // "repair_hl_middle_Icon"
constexpr u32 kText_repair_hl_north_Icon = 0xCED898;   // "repair_hl_north_Icon"
constexpr u32 kText_repair_hl_south_Icon = 0xCED880;   // "repair_hl_south_Icon"
constexpr u32 kText_repair_hl_west_Icon = 0xCED8C4;   // "repair_hl_west_Icon"
constexpr u32 kText_ship_plane_agressive_Icon = 0xCED94C;   // "ship_plane_agressive_Icon"
constexpr u32 kText_ship_plane_defensive_Icon = 0xCED930;   // "ship_plane_defensive_Icon"
constexpr u32 kText_unit_HP_damage_Icon = 0xCED7E4;   // "unit_HP_damage_Icon"
constexpr u32 kText_unit_HP_healthy_Icon = 0xCED7CC;   // "unit_HP_healthy_Icon"
constexpr u32 kText_unit_command_Icon = 0xCED7B8;   // "unit_command_Icon"
constexpr u32 kText_unit_name_Text = 0xCED824;   // "unit_name_Text"
constexpr u32 kText_unit_payload_Icon = 0xCED7F8;   // "unit_payload_Icon"
inline float& g_E0CF40 = global<float>(0xE0CF40);
inline Ref<Object_11>& g_E188A8 = global<Ref<Object_11>>(0xE188A8);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline s32 GuiListbox_SetInputFilter(Word self, Word a1) { return callVia<s32>(k3_00A9AC70, 0xA9AC70, self, {a1}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline GuiListbox* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiListbox*>(0xAA7E00, self, {a1, a2}); }
inline Object_15* Node_GetNameHeader(Word self) { return call<Object_15*>(0xB6D800, self); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(0xB6E680, self, {a1}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, 0xB6FE10, self, {a1}); }
inline s32 NativeResourceManager_LoadDefaultFactory(Word self, Word a1) { return callVia<s32>(k3_00B80D70, 0xB80D70, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_10* GameSettings_GetSingleton(Word self) { return call<Object_10*>(0x424C40, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 ResourceManager_GetSingleton(Word self) { return call<s32>(0x4C1400, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline Object_25* function_5357E0(Word a1, Word a2, Word a3) { return call<Object_25*>(0x5357E0, 0, {a1, a2, a3}); }
inline Object_23* function_535880(Word a1, Word a2, Word a3) { return call<Object_23*>(0x535880, 0, {a1, a2, a3}); }
inline s32 HudFormationScreen_BuildQuadModel(Word self, Word a1) { return callVia<s32>(k3_00536310, 0x536310, self, {a1}); }
inline s32 function_537B80(Word self, Word a1) { return call<s32>(0x537B80, self, {a1}); }
inline s32 function_537E80(Word self, Word a1) { return call<s32>(0x537E80, self, {a1}); }
inline s32 Simple3dScene_Init(Word self) { return call<s32>(0x93CCC0, self); }
inline s32 MapScene_SetupOceanMaterials(Word self, Word a1, Word a2) { return call<s32>(0x93D2D0, self, {a1, a2}); }
inline s32 MapScene_BuildQuad(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return call<s32>(0x93DE10, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
}
}
