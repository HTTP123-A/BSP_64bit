#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5ab190_types.h"

namespace game::h5ab190 {
constexpr u32 kText_GUI_classicons = 0xCED9A0;   // "GUI_classicons"
constexpr u32 kText_GUI_map = 0xCF0A7C;   // "GUI_map"
constexpr u32 kText_Terrain_child_s = 0xCF0A68;   // "Terrain child %s"
constexpr u32 kText_cLength = 0xCF09CC;   // "cLength"
constexpr u32 kText_cOffset = 0xCF09C4;   // "cOffset"
constexpr u32 kText_guialphamul_mshd = 0xCF0A30;   // "guialphamul.mshd"
constexpr u32 kText_guialphamulborder_mshd = 0xCF09AC;   // "guialphamulborder.mshd"
constexpr u32 kText_guialphamuldarken_mshd = 0xCF0990;   // "guialphamuldarken.mshd"
constexpr u32 kText_guialphastencildiff_mshd = 0xCED728;   // "guialphastencildiff.mshd"
constexpr u32 kText_guialphawrite_mshd = 0xCED76C;   // "guialphawrite.mshd"
constexpr u32 kText_map_ocean_shadow_mshd = 0xCF0A48;   // "map_ocean_shadow.mshd"
constexpr u32 kText_map_texturednonormal_bordergrid_mshd = 0xCF09D4;   // "map_texturednonormal_bordergrid.mshd"
constexpr u32 kText_map_texturednonormal_ocean_mshd = 0xCED744;   // "map_texturednonormal_ocean.mshd"
constexpr u32 kText_models_gui_map_icons_map_arrow_leader_MM = 0xCF04D8;   // "models/gui/map/icons/map_arrow_leader.MMOD"
constexpr u32 kText_models_gui_map_icons_map_obj_primary_MMO = 0xCF04AC;   // "models/gui/map/icons/map_obj_primary.MMOD"
constexpr u32 kText_models_gui_map_icons_map_obj_secondary_M = 0xCF0480;   // "models/gui/map/icons/map_obj_secondary.MMOD"
constexpr u32 kText_models_gui_map_units_Ohkamap_MMOD = 0xCF0710;   // "models/gui/map/units/Ohkamap.MMOD"
constexpr u32 kText_models_gui_map_units_aagunmap_MMOD = 0xCF0624;   // "models/gui/map/units/aagunmap.MMOD"
constexpr u32 kText_models_gui_map_units_airfieldmap_MMOD = 0xCF06E8;   // "models/gui/map/units/airfieldmap.MMOD"
constexpr u32 kText_models_gui_map_units_battleshipmap_MMOD = 0xCF0964;   // "models/gui/map/units/battleshipmap.MMOD"
constexpr u32 kText_models_gui_map_units_biglandingmap_MMOD = 0xCF086C;   // "models/gui/map/units/biglandingmap.MMOD"
constexpr u32 kText_models_gui_map_units_bombermap_MMOD = 0xCF0758;   // "models/gui/map/units/bombermap.MMOD"
constexpr u32 kText_models_gui_map_units_buildingsmap_jap_dd = 0xCF0334;   // "models/gui/map/units/buildingsmap_jap.dds"
constexpr u32 kText_models_gui_map_units_buildingsmap_neutra = 0xCF0304;   // "models/gui/map/units/buildingsmap_neutral.dds"
constexpr u32 kText_models_gui_map_units_buildingsmap_us_dds = 0xCF0360;   // "models/gui/map/units/buildingsmap_us.dds"
constexpr u32 kText_models_gui_map_units_bulletmap_jap_dds = 0xCF02B4;   // "models/gui/map/units/bulletmap_jap.dds"
constexpr u32 kText_models_gui_map_units_bulletmap_neutral_d = 0xCF0288;   // "models/gui/map/units/bulletmap_neutral.dds"
constexpr u32 kText_models_gui_map_units_bulletmap_us_dds = 0xCF02DC;   // "models/gui/map/units/bulletmap_us.dds"
constexpr u32 kText_models_gui_map_units_bunkermap_MMOD = 0xCF05D8;   // "models/gui/map/units/bunkermap.MMOD"
constexpr u32 kText_models_gui_map_units_carriermap_MMOD = 0xCF08C0;   // "models/gui/map/units/carriermap.MMOD"
constexpr u32 kText_models_gui_map_units_carriermap_low_MMOD = 0xCF0894;   // "models/gui/map/units/carriermap_low.MMOD"
constexpr u32 kText_models_gui_map_units_coastalgunmap_MMOD = 0xCF0648;   // "models/gui/map/units/coastalgunmap.MMOD"
constexpr u32 kText_models_gui_map_units_commanbuildingmap2 = 0xCF0558;   // "models/gui/map/units/commanbuildingmap2.MMOD"
constexpr u32 kText_models_gui_map_units_commanbuildingmap3 = 0xCF0528;   // "models/gui/map/units/commanbuildingmap3.MMOD"
constexpr u32 kText_models_gui_map_units_commanbuildingmap_M = 0xCF0588;   // "models/gui/map/units/commanbuildingmap.MMOD"
constexpr u32 kText_models_gui_map_units_cruisermap_MMOD = 0xCF093C;   // "models/gui/map/units/cruisermap.MMOD"
constexpr u32 kText_models_gui_map_units_destroyermap_MMOD = 0xCF0914;   // "models/gui/map/units/destroyermap.MMOD"
constexpr u32 kText_models_gui_map_units_destroyermap_low_MM = 0xCF08E8;   // "models/gui/map/units/destroyermap_low.MMOD"
constexpr u32 kText_models_gui_map_units_divebombermap_MMOD = 0xCF077C;   // "models/gui/map/units/divebombermap.MMOD"
constexpr u32 kText_models_gui_map_units_fightermap_MMOD = 0xCF07D0;   // "models/gui/map/units/fightermap.MMOD"
constexpr u32 kText_models_gui_map_units_fightermap_low_MMOD = 0xCF07A4;   // "models/gui/map/units/fightermap_low.MMOD"
constexpr u32 kText_models_gui_map_units_fortressmap_MMOD = 0xCF05FC;   // "models/gui/map/units/fortressmap.MMOD"
constexpr u32 kText_models_gui_map_units_landingmap_MMOD = 0xCF0844;   // "models/gui/map/units/landingmap.MMOD"
constexpr u32 kText_models_gui_map_units_mapparticle_bowwave = 0xCF0258;   // "models/gui/map/units/mapparticle_bowwave_00.dds"
constexpr u32 kText_models_gui_map_units_mapparticle_bowwave_ = 0xCF0228;   // "models/gui/map/units/mapparticle_bowwave_01.dds"
constexpr u32 kText_models_gui_map_units_mapparticle_bowwave__ = 0xCF01F8;   // "models/gui/map/units/mapparticle_bowwave_02.dds"
constexpr u32 kText_models_gui_map_units_paramap_MMOD = 0xCF0504;   // "models/gui/map/units/paramap.MMOD"
constexpr u32 kText_models_gui_map_units_planemap_jap_dds = 0xCF03B8;   // "models/gui/map/units/planemap_jap.dds"
constexpr u32 kText_models_gui_map_units_planemap_neutral_dd = 0xCF038C;   // "models/gui/map/units/planemap_neutral.dds"
constexpr u32 kText_models_gui_map_units_planemap_us_dds = 0xCF03E0;   // "models/gui/map/units/planemap_us.dds"
constexpr u32 kText_models_gui_map_units_ptboatmap_MMOD = 0xCF0820;   // "models/gui/map/units/ptboatmap.MMOD"
constexpr u32 kText_models_gui_map_units_radarmap_MMOD = 0xCF05B4;   // "models/gui/map/units/radarmap.MMOD"
constexpr u32 kText_models_gui_map_units_reconmap_MMOD = 0xCF0734;   // "models/gui/map/units/reconmap.MMOD"
constexpr u32 kText_models_gui_map_units_shipmap_jap_dds = 0xCF0434;   // "models/gui/map/units/shipmap_jap.dds"
constexpr u32 kText_models_gui_map_units_shipmap_neutral_dds = 0xCF0408;   // "models/gui/map/units/shipmap_neutral.dds"
constexpr u32 kText_models_gui_map_units_shipmap_us_dds = 0xCF045C;   // "models/gui/map/units/shipmap_us.dds"
constexpr u32 kText_models_gui_map_units_shipyardmap_MMOD = 0xCF06C0;   // "models/gui/map/units/shipyardmap.MMOD"
constexpr u32 kText_models_gui_map_units_submarinemap_MMOD = 0xCF07F8;   // "models/gui/map/units/submarinemap.MMOD"
constexpr u32 kText_models_gui_map_units_torpedomap_MMOD = 0xCF0698;   // "models/gui/map/units/torpedomap.MMOD"
constexpr u32 kText_models_gui_map_units_waterminemap_MMOD = 0xCF0670;   // "models/gui/map/units/waterminemap.MMOD"
inline float& g_E0CF40 = global<float>(0xE0CF40);
inline float* const table_E0CF40 = &global<float>(0xE0CF40);
inline float& g_E0CF44 = global<float>(0xE0CF44);
inline float& g_E0CF48 = global<float>(0xE0CF48);
inline float& g_E0CF4C = global<float>(0xE0CF4C);
inline float& g_E0CF50 = global<float>(0xE0CF50);
inline float& g_E0CF54 = global<float>(0xE0CF54);
inline float& g_E0CF58 = global<float>(0xE0CF58);
inline float& g_E0CF5C = global<float>(0xE0CF5C);
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(0xE188A8);
inline float& g_F89AE4 = global<float>(0xF89AE4);
inline float* const table_F89AE4 = &global<float>(0xF89AE4);
inline float& g_F89AE8 = global<float>(0xF89AE8);
inline float& g_F89AEC = global<float>(0xF89AEC);
inline float& g_F89AF0 = global<float>(0xF89AF0);
inline Ref<Object_29>& g_F8D394 = global<Ref<Object_29>>(0xF8D394);
namespace exe {
inline Object_12* DirectionalLight_CreateShadowOwner(Word self) { return callVia<Object_12*>(k3_00A8FD30, 0xA8FD30, self); }
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 Material_RegisterFloat2Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B00, self, {a1, a2}); }
inline Object_15* Node_GetNameHeader(Word self) { return call<Object_15*>(0xB6D800, self); }
inline s32 Node_PropagateRootRegistration(Word self, Word a1) { return call<s32>(0xB6D890, self, {a1}); }
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(0xB6E680, self, {a1}); }
inline Object_25* MeshObject_GetElement(Word self, Word a1) { return call<Object_25*>(0xB732C0, self, {a1}); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline s32 DirectionalLight_SetShadowOwner(Word self, Word a1) { return call<s32>(0xB7BDF0, self, {a1}); }
inline s32 NativeResourceManager_LoadDefaultFactory(Word self, Word a1) { return callVia<s32>(k3_00B80D70, 0xB80D70, self, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 function_4254B0(Word a1, Word a2) { return call<s32>(0x4254B0, 0, {a1, a2}); }
inline Object_27* GlobalConfig_GetSingleton(Word self) { return call<Object_27*>(0x432650, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 ResourceManager_GetSingleton(Word self) { return call<s32>(0x4C1400, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 STL_CheckedDwordVector_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x505D50, self, {a1, a2, a3, a4}); }
inline Object_23* function_5357E0(Word a1, Word a2, Word a3) { return call<Object_23*>(0x5357E0, 0, {a1, a2, a3}); }
inline s32 function_537B80(Word self, Word a1) { return call<s32>(0x537B80, self, {a1}); }
inline s32 Simple3dScene_Init(Word self) { return call<s32>(0x93CCC0, self); }
inline s32 MapScene_SetupOceanMaterials(Word self, Word a1, Word a2) { return call<s32>(0x93D2D0, self, {a1, a2}); }
inline GeneratedModel* MapScene_BuildQuad(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return call<GeneratedModel*>(0x93DE10, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
}
}
