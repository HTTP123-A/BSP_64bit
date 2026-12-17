#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5ab190_types.h"

namespace game::h5ab190 {
constexpr u32 kText_GUI_classicons = game::exe::var::text::GUI_classicons;   // "GUI_classicons"
constexpr u32 kText_GUI_map = game::exe::var::text::GUI_map;   // "GUI_map"
constexpr u32 kText_Terrain_child_s = game::exe::var::text::Terrain_child_s;   // "Terrain child %s"
constexpr u32 kText_cLength = game::exe::var::text::cLength;   // "cLength"
constexpr u32 kText_cOffset = game::exe::var::text::cOffset;   // "cOffset"
constexpr u32 kText_guialphamul_mshd = game::exe::var::text::guialphamul_mshd;   // "guialphamul.mshd"
constexpr u32 kText_guialphamulborder_mshd = game::exe::var::text::guialphamulborder_mshd;   // "guialphamulborder.mshd"
constexpr u32 kText_guialphamuldarken_mshd = game::exe::var::text::guialphamuldarken_mshd;   // "guialphamuldarken.mshd"
constexpr u32 kText_guialphastencildiff_mshd = game::exe::var::text::guialphastencildiff_mshd;   // "guialphastencildiff.mshd"
constexpr u32 kText_guialphawrite_mshd = game::exe::var::text::guialphawrite_mshd;   // "guialphawrite.mshd"
constexpr u32 kText_map_ocean_shadow_mshd = game::exe::var::text::map_ocean_shadow_mshd;   // "map_ocean_shadow.mshd"
constexpr u32 kText_map_texturednonormal_bordergrid_mshd = game::exe::var::text::map_texturednonormal_bordergrid_mshd;   // "map_texturednonormal_bordergrid.mshd"
constexpr u32 kText_map_texturednonormal_ocean_mshd = game::exe::var::text::map_texturednonormal_ocean_mshd;   // "map_texturednonormal_ocean.mshd"
constexpr u32 kText_models_gui_map_icons_map_arrow_leader_MM = game::exe::var::text::models_gui_map_icons_map_arrow_leader_MM;   // "models/gui/map/icons/map_arrow_leader.MMOD"
constexpr u32 kText_models_gui_map_icons_map_obj_primary_MMO = game::exe::var::text::models_gui_map_icons_map_obj_primary_MMO;   // "models/gui/map/icons/map_obj_primary.MMOD"
constexpr u32 kText_models_gui_map_icons_map_obj_secondary_M = game::exe::var::text::models_gui_map_icons_map_obj_secondary_M;   // "models/gui/map/icons/map_obj_secondary.MMOD"
constexpr u32 kText_models_gui_map_units_Ohkamap_MMOD = game::exe::var::text::models_gui_map_units_Ohkamap_MMOD;   // "models/gui/map/units/Ohkamap.MMOD"
constexpr u32 kText_models_gui_map_units_aagunmap_MMOD = game::exe::var::text::models_gui_map_units_aagunmap_MMOD;   // "models/gui/map/units/aagunmap.MMOD"
constexpr u32 kText_models_gui_map_units_airfieldmap_MMOD = game::exe::var::text::models_gui_map_units_airfieldmap_MMOD;   // "models/gui/map/units/airfieldmap.MMOD"
constexpr u32 kText_models_gui_map_units_battleshipmap_MMOD = game::exe::var::text::models_gui_map_units_battleshipmap_MMOD;   // "models/gui/map/units/battleshipmap.MMOD"
constexpr u32 kText_models_gui_map_units_biglandingmap_MMOD = game::exe::var::text::models_gui_map_units_biglandingmap_MMOD;   // "models/gui/map/units/biglandingmap.MMOD"
constexpr u32 kText_models_gui_map_units_bombermap_MMOD = game::exe::var::text::models_gui_map_units_bombermap_MMOD;   // "models/gui/map/units/bombermap.MMOD"
constexpr u32 kText_models_gui_map_units_buildingsmap_jap_dd = game::exe::var::text::models_gui_map_units_buildingsmap_jap_dd;   // "models/gui/map/units/buildingsmap_jap.dds"
constexpr u32 kText_models_gui_map_units_buildingsmap_neutra = game::exe::var::text::models_gui_map_units_buildingsmap_neutra;   // "models/gui/map/units/buildingsmap_neutral.dds"
constexpr u32 kText_models_gui_map_units_buildingsmap_us_dds = game::exe::var::text::models_gui_map_units_buildingsmap_us_dds;   // "models/gui/map/units/buildingsmap_us.dds"
constexpr u32 kText_models_gui_map_units_bulletmap_jap_dds = game::exe::var::text::models_gui_map_units_bulletmap_jap_dds;   // "models/gui/map/units/bulletmap_jap.dds"
constexpr u32 kText_models_gui_map_units_bulletmap_neutral_d = game::exe::var::text::models_gui_map_units_bulletmap_neutral_d;   // "models/gui/map/units/bulletmap_neutral.dds"
constexpr u32 kText_models_gui_map_units_bulletmap_us_dds = game::exe::var::text::models_gui_map_units_bulletmap_us_dds;   // "models/gui/map/units/bulletmap_us.dds"
constexpr u32 kText_models_gui_map_units_bunkermap_MMOD = game::exe::var::text::models_gui_map_units_bunkermap_MMOD;   // "models/gui/map/units/bunkermap.MMOD"
constexpr u32 kText_models_gui_map_units_carriermap_MMOD = game::exe::var::text::models_gui_map_units_carriermap_MMOD;   // "models/gui/map/units/carriermap.MMOD"
constexpr u32 kText_models_gui_map_units_carriermap_low_MMOD = game::exe::var::text::models_gui_map_units_carriermap_low_MMOD;   // "models/gui/map/units/carriermap_low.MMOD"
constexpr u32 kText_models_gui_map_units_coastalgunmap_MMOD = game::exe::var::text::models_gui_map_units_coastalgunmap_MMOD;   // "models/gui/map/units/coastalgunmap.MMOD"
constexpr u32 kText_models_gui_map_units_commanbuildingmap2 = game::exe::var::text::models_gui_map_units_commanbuildingmap2;   // "models/gui/map/units/commanbuildingmap2.MMOD"
constexpr u32 kText_models_gui_map_units_commanbuildingmap3 = game::exe::var::text::models_gui_map_units_commanbuildingmap3;   // "models/gui/map/units/commanbuildingmap3.MMOD"
constexpr u32 kText_models_gui_map_units_commanbuildingmap_M = game::exe::var::text::models_gui_map_units_commanbuildingmap_M;   // "models/gui/map/units/commanbuildingmap.MMOD"
constexpr u32 kText_models_gui_map_units_cruisermap_MMOD = game::exe::var::text::models_gui_map_units_cruisermap_MMOD;   // "models/gui/map/units/cruisermap.MMOD"
constexpr u32 kText_models_gui_map_units_destroyermap_MMOD = game::exe::var::text::models_gui_map_units_destroyermap_MMOD;   // "models/gui/map/units/destroyermap.MMOD"
constexpr u32 kText_models_gui_map_units_destroyermap_low_MM = game::exe::var::text::models_gui_map_units_destroyermap_low_MM;   // "models/gui/map/units/destroyermap_low.MMOD"
constexpr u32 kText_models_gui_map_units_divebombermap_MMOD = game::exe::var::text::models_gui_map_units_divebombermap_MMOD;   // "models/gui/map/units/divebombermap.MMOD"
constexpr u32 kText_models_gui_map_units_fightermap_MMOD = game::exe::var::text::models_gui_map_units_fightermap_MMOD;   // "models/gui/map/units/fightermap.MMOD"
constexpr u32 kText_models_gui_map_units_fightermap_low_MMOD = game::exe::var::text::models_gui_map_units_fightermap_low_MMOD;   // "models/gui/map/units/fightermap_low.MMOD"
constexpr u32 kText_models_gui_map_units_fortressmap_MMOD = game::exe::var::text::models_gui_map_units_fortressmap_MMOD;   // "models/gui/map/units/fortressmap.MMOD"
constexpr u32 kText_models_gui_map_units_landingmap_MMOD = game::exe::var::text::models_gui_map_units_landingmap_MMOD;   // "models/gui/map/units/landingmap.MMOD"
constexpr u32 kText_models_gui_map_units_mapparticle_bowwave = game::exe::var::text::models_gui_map_units_mapparticle_bowwave;   // "models/gui/map/units/mapparticle_bowwave_00.dds"
constexpr u32 kText_models_gui_map_units_mapparticle_bowwave_ = game::exe::var::text::models_gui_map_units_mapparticle_bowwave_CF0228;   // "models/gui/map/units/mapparticle_bowwave_01.dds"
constexpr u32 kText_models_gui_map_units_mapparticle_bowwave__ = game::exe::var::text::models_gui_map_units_mapparticle_bowwave_CF01F8;   // "models/gui/map/units/mapparticle_bowwave_02.dds"
constexpr u32 kText_models_gui_map_units_paramap_MMOD = game::exe::var::text::models_gui_map_units_paramap_MMOD;   // "models/gui/map/units/paramap.MMOD"
constexpr u32 kText_models_gui_map_units_planemap_jap_dds = game::exe::var::text::models_gui_map_units_planemap_jap_dds;   // "models/gui/map/units/planemap_jap.dds"
constexpr u32 kText_models_gui_map_units_planemap_neutral_dd = game::exe::var::text::models_gui_map_units_planemap_neutral_dd;   // "models/gui/map/units/planemap_neutral.dds"
constexpr u32 kText_models_gui_map_units_planemap_us_dds = game::exe::var::text::models_gui_map_units_planemap_us_dds;   // "models/gui/map/units/planemap_us.dds"
constexpr u32 kText_models_gui_map_units_ptboatmap_MMOD = game::exe::var::text::models_gui_map_units_ptboatmap_MMOD;   // "models/gui/map/units/ptboatmap.MMOD"
constexpr u32 kText_models_gui_map_units_radarmap_MMOD = game::exe::var::text::models_gui_map_units_radarmap_MMOD;   // "models/gui/map/units/radarmap.MMOD"
constexpr u32 kText_models_gui_map_units_reconmap_MMOD = game::exe::var::text::models_gui_map_units_reconmap_MMOD;   // "models/gui/map/units/reconmap.MMOD"
constexpr u32 kText_models_gui_map_units_shipmap_jap_dds = game::exe::var::text::models_gui_map_units_shipmap_jap_dds;   // "models/gui/map/units/shipmap_jap.dds"
constexpr u32 kText_models_gui_map_units_shipmap_neutral_dds = game::exe::var::text::models_gui_map_units_shipmap_neutral_dds;   // "models/gui/map/units/shipmap_neutral.dds"
constexpr u32 kText_models_gui_map_units_shipmap_us_dds = game::exe::var::text::models_gui_map_units_shipmap_us_dds;   // "models/gui/map/units/shipmap_us.dds"
constexpr u32 kText_models_gui_map_units_shipyardmap_MMOD = game::exe::var::text::models_gui_map_units_shipyardmap_MMOD;   // "models/gui/map/units/shipyardmap.MMOD"
constexpr u32 kText_models_gui_map_units_submarinemap_MMOD = game::exe::var::text::models_gui_map_units_submarinemap_MMOD;   // "models/gui/map/units/submarinemap.MMOD"
constexpr u32 kText_models_gui_map_units_torpedomap_MMOD = game::exe::var::text::models_gui_map_units_torpedomap_MMOD;   // "models/gui/map/units/torpedomap.MMOD"
constexpr u32 kText_models_gui_map_units_waterminemap_MMOD = game::exe::var::text::models_gui_map_units_waterminemap_MMOD;   // "models/gui/map/units/waterminemap.MMOD"
inline float& g_E0CF40 = global<float>(game::exe::var::data::data_E0CF40);
inline float* const table_E0CF40 = &global<float>(game::exe::var::data::data_E0CF40);
inline float& g_E0CF44 = global<float>(game::exe::var::data::data_E0CF44);
inline float& g_E0CF48 = global<float>(game::exe::var::data::data_E0CF48);
inline float& g_E0CF4C = global<float>(game::exe::var::data::data_E0CF4C);
inline float& g_E0CF50 = global<float>(game::exe::var::data::data_E0CF50);
inline float& g_E0CF54 = global<float>(game::exe::var::data::data_E0CF54);
inline float& g_E0CF58 = global<float>(game::exe::var::data::data_E0CF58);
inline float& g_E0CF5C = global<float>(game::exe::var::data::data_E0CF5C);
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(game::exe::var::theGame);
inline float& g_F89AE4 = global<float>(game::exe::var::data::data_F89AE4);
inline float* const table_F89AE4 = &global<float>(game::exe::var::data::data_F89AE4);
inline float& g_F89AE8 = global<float>(game::exe::var::data::data_F89AE8);
inline float& g_F89AEC = global<float>(game::exe::var::data::data_F89AEC);
inline float& g_F89AF0 = global<float>(game::exe::var::data::data_F89AF0);
inline Ref<Object_29>& g_F8D394 = global<Ref<Object_29>>(game::exe::var::mission::renderer);
namespace exe {
inline Object_12* DirectionalLight_CreateShadowOwner(Word self) { return callVia<Object_12*>(k3_00A8FD30, game::exe::fn::render::BSP_DirectionalLight_CreateShadowOwner, self); }
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 Material_RegisterFloat2Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B00, game::exe::fn::material::registerFloat2Parameter, self, {a1, a2}); }
inline Object_15* Node_GetNameHeader(Word self) { return callVia<Object_15*>(k3_00B6D800, game::exe::fn::node::nameOf, self); }
inline s32 Node_PropagateRootRegistration(Word self, Word a1) { return callVia<s32>(k3_00B6D890, game::exe::fn::ship::initModel, self, {a1}); }
inline s32 Node_SetParent(Word self, Word a1) { return callVia<s32>(k3_00B6E680, game::exe::fn::node::putBelow, self, {a1}); }
inline Object_25* MeshObject_GetElement(Word self, Word a1) { return callVia<Object_25*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<MeshObject*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline s32 DirectionalLight_SetShadowOwner(Word self, Word a1) { return callVia<s32>(k3_00B7BDF0, game::exe::fn::render::BSP_DirectionalLight_SetShadowOwner, self, {a1}); }
inline s32 NativeResourceManager_LoadDefaultFactory(Word self, Word a1) { return callVia<s32>(k3_00B80D70, game::exe::fn::effects::loadDefaultResource, self, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 function_4254B0(Word a1, Word a2) { return call<s32>(game::exe::fn::planes::complain, 0, {a1, a2}); }
inline Object_27* GlobalConfig_GetSingleton(Word self) { return callVia<Object_27*>(k3_00432650, game::exe::fn::score::settings, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 ResourceManager_GetSingleton(Word self) { return callVia<s32>(k3_004C1400, game::exe::fn::effects::resources, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 STL_CheckedDwordVector_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00505D50, game::exe::fn::other::STL_CheckedDwordVector_InsertOne_00505d50, self, {a1, a2, a3, a4}); }
inline Object_23* function_5357E0(Word a1, Word a2, Word a3) { return callVia<Object_23*>(k3_005357E0, game::exe::fn::AI::fn_5357E0, 0, {a1, a2, a3}); }
inline s32 function_537B80(Word self, Word a1) { return callVia<s32>(k3_00537B80, game::exe::fn::other::fn_537B80, self, {a1}); }
inline s32 Simple3dScene_Init(Word self) { return callVia<s32>(k3_0093CCC0, game::exe::fn::app::BSP_Simple3dScene_Init, self); }
inline s32 MapScene_SetupOceanMaterials(Word self, Word a1, Word a2) { return callVia<s32>(k3_0093D2D0, game::exe::fn::render::BSP_MapScene_SetupOceanMaterials, self, {a1, a2}); }
inline GeneratedModel* MapScene_BuildQuad(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<GeneratedModel*>(k3_0093DE10, game::exe::fn::other::BSP_MapScene_BuildQuad, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
}
}
