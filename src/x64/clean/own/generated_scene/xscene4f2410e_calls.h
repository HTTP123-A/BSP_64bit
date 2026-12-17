// xscene4f2410e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4f2410e_types.h"

namespace game::xscene4f2410e {
constexpr u32 kFunction_4E5B00 = game::exe::fn::shared::fn_4E5B00;
constexpr u32 kFunction_4E5BA0 = game::exe::fn::shared::fn_4E5BA0;
constexpr u32 kFunction_CameraPath_CreateFromScene = game::exe::fn::camera::BSP_CameraPath_CreateFromScene;
constexpr u32 kFunction_Entity5B_CreateFromScene = game::exe::fn::other::BSP_Entity5B_CreateFromScene;
constexpr u32 kFunction_Entity5C_CreateFromScene = game::exe::fn::other::BSP_Entity5C_CreateFromScene;
constexpr u32 kFunction_FreeCamera_SetMatrixReturnZero = game::exe::fn::camera::BSP_FreeCamera_SetMatrixReturnZero;
constexpr u32 kFunction_LandConvoy_CreateFromScene = game::exe::fn::other::BSP_LandConvoy_CreateFromScene;
constexpr u32 kFunction_LandConvoy_PreloadTypeClasses = game::exe::fn::other::BSP_LandConvoy_PreloadTypeClasses;
constexpr u32 kFunction_LandingPoint_CreateFromScene = game::exe::fn::planes::BSP_LandingPoint_CreateFromScene;
constexpr u32 kFunction_MovieCamLookat_CreateNamed = game::exe::fn::other::BSP_MovieCamLookat_CreateNamed;
constexpr u32 kFunction_MovieCamPos_CreateNamed = game::exe::fn::other::BSP_MovieCamPos_CreateNamed;
constexpr u32 kFunction_NavPoint_CreateNamed = game::exe::fn::other::BSP_NavPoint_CreateNamed;
constexpr u32 kFunction_SceneAirField_RegisterStock = game::exe::fn::planes::BSP_SceneAirField_RegisterStock;
constexpr u32 kFunction_SceneClass_ReadStockLists = game::exe::fn::other::BSP_SceneClass_ReadStockLists;
constexpr u32 kFunction_SceneCloud_Instantiate = game::exe::fn::ocean::BSP_SceneCloud_Instantiate;
constexpr u32 kFunction_SceneCloud_RegisterClass = game::exe::fn::ocean::BSP_SceneCloud_RegisterClass;
constexpr u32 kFunction_SceneDatabase_CreateLandscape = game::exe::fn::ocean::BSP_SceneDatabase_CreateLandscape;
constexpr u32 kFunction_SceneDatabase_CreatePath = game::exe::fn::other::BSP_SceneDatabase_CreatePath;
constexpr u32 kFunction_SceneMotherShip_RegisterStock = game::exe::fn::ships::BSP_SceneMotherShip_RegisterStock;
constexpr u32 kFunction_SceneShipyard_RegisterStock = game::exe::fn::ships::BSP_SceneShipyard_RegisterStock;
constexpr u32 kFunction_SceneSquadron_RegisterStock = game::exe::fn::ai::BSP_SceneSquadron_RegisterStock;
constexpr u32 kFunction_SceneUnit_CreateAirField = game::exe::fn::planes::BSP_SceneUnit_CreateAirField;
constexpr u32 kFunction_SceneUnit_CreateCommandBuilding = game::exe::fn::other::BSP_SceneUnit_CreateCommandBuilding;
constexpr u32 kFunction_SceneUnit_CreateDestroyerGen = game::exe::fn::other::BSP_SceneUnit_CreateDestroyerGen;
constexpr u32 kFunction_SceneUnit_CreateLandFort = game::exe::fn::other::BSP_SceneUnit_CreateLandFort;
constexpr u32 kFunction_SceneUnit_CreateLandingShipGen = game::exe::fn::planes::BSP_SceneUnit_CreateLandingShipGen;
constexpr u32 kFunction_SceneUnit_CreateMotherShipGen = game::exe::fn::ships::BSP_SceneUnit_CreateMotherShipGen;
constexpr u32 kFunction_SceneUnit_CreatePlaneSquadronGen = game::exe::fn::squadron::create;
constexpr u32 kFunction_SceneUnit_CreateShipyard = game::exe::fn::ships::BSP_SceneUnit_CreateShipyard;
constexpr u32 kFunction_SceneUnit_CreateSubmarineGen = game::exe::fn::ships::BSP_SceneUnit_CreateSubmarineGen;
constexpr u32 kFunction_SceneUnit_CreateTBoatGen = game::exe::fn::other::BSP_SceneUnit_CreateTBoatGen;
constexpr u32 kFunction_SceneUnit_RegisterStockThunk = game::exe::fn::other::BSP_SceneUnit_RegisterStockThunk;
constexpr u32 kFunction_SceneWaterMine_Instantiate = game::exe::fn::ocean::BSP_SceneWaterMine_Instantiate;
constexpr u32 kFunction_SpawnPoint_CreateFromScene = game::exe::fn::other::BSP_SpawnPoint_CreateFromScene;
constexpr u32 kFunction_Stationary_CreateFromScene = game::exe::fn::other::BSP_Stationary_CreateFromScene;
constexpr u32 kFunction_Wreck_CreateFromScene = game::exe::fn::other::BSP_Wreck_CreateFromScene;
constexpr u32 kTable_LandConvoy = game::exe::var::rdata::rdata_CEA570;   // table of functions
constexpr u32 kTable_LandConvoy_ = game::exe::var::rdata::rdata_CEA54C;   // table of functions
constexpr u32 kTable_LandConvoy__ = game::exe::var::rdata::rdata_CEA548;   // table of functions
constexpr u32 kTable_LandConvoy___ = game::exe::var::rdata::rdata_CEA540;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_AirField = game::exe::var::text::AirField;   // "AirField"
constexpr u32 kText_CameraPath = game::exe::var::text::CameraPath;   // "CameraPath"
constexpr u32 kText_Cloud = game::exe::var::text::Cloud;   // "Cloud"
constexpr u32 kText_CommandBuilding = game::exe::var::text::CommandBuilding;   // "CommandBuilding"
constexpr u32 kText_DestroyerGen = game::exe::var::text::DestroyerGen;   // "DestroyerGen"
constexpr u32 kText_FreeCamPos = game::exe::var::text::FreeCamPos;   // "FreeCamPos"
constexpr u32 kText_LandConvoy = game::exe::var::scene::textLandConvoy;   // "LandConvoy"
constexpr u32 kText_LandFort = game::exe::var::text::LandFort;   // "LandFort"
constexpr u32 kText_LandingPoint = game::exe::var::text::LandingPoint;   // "LandingPoint"
constexpr u32 kText_LandingShipGen = game::exe::var::text::LandingShipGen;   // "LandingShipGen"
constexpr u32 kText_Landscape = game::exe::var::text::Landscape;   // "Landscape"
constexpr u32 kText_MotherShipGen = game::exe::var::text::MotherShipGen;   // "MotherShipGen"
constexpr u32 kText_MovieCamLookat = game::exe::var::text::MovieCamLookat;   // "MovieCamLookat"
constexpr u32 kText_MovieCamPos = game::exe::var::text::MovieCamPos;   // "MovieCamPos"
constexpr u32 kText_NavPoint = game::exe::var::text::NavPoint;   // "NavPoint"
constexpr u32 kText_P_O = game::exe::var::text::P_O;   // "P%O"
constexpr u32 kText_Path = game::exe::var::text::Path;   // "Path"
constexpr u32 kText_PeriodicEffect = game::exe::var::text::PeriodicEffect;   // "PeriodicEffect"
constexpr u32 kText_PlaneSquadronGen = game::exe::var::text::PlaneSquadronGen;   // "PlaneSquadronGen"
constexpr u32 kText_Shipyard = game::exe::var::text::Shipyard;   // "Shipyard"
constexpr u32 kText_SimpleEffect = game::exe::var::text::SimpleEffect;   // "SimpleEffect"
constexpr u32 kText_SpawnPoint = game::exe::var::scene::textSpawnPoint;   // "SpawnPoint"
constexpr u32 kText_Stationary = game::exe::var::text::Stationary;   // "Stationary"
constexpr u32 kText_SubmarineGen = game::exe::var::text::SubmarineGen;   // "SubmarineGen"
constexpr u32 kText_TBoatGen = game::exe::var::text::TBoatGen;   // "TBoatGen"
constexpr u32 kText_WaterMine = game::exe::var::text::WaterMine;   // "WaterMine"
constexpr u32 kText_Wreck = game::exe::var::text::Wreck;   // "Wreck"
constexpr u32 kText__0_O = game::exe::var::rdata::rdata_CEA554;   // "0%O"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<SceneClassMap>& g_E18680 = global<Ref<SceneClassMap>>(game::exe::var::mission::unitStock);
namespace exe {
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline float Geometry_AsinClamped(Word a1) { return callFloatVia(k3_0042CF10, game::exe::fn::other::BSP_Geometry_AsinClamped, 0, {a1}); }
inline s32 function_442190(Word self, Word a1) { return callVia<s32>(k3_00442190, game::exe::fn::other::fn_442190, self, {a1}); }
inline s32 STL_CheckedDwordVector_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_00492210, game::exe::fn::other::STL_CheckedDwordVector_Resize_00492210, self, {a1, a2}); }
inline s32 TrafficRecord_Construct(Word self) { return callVia<s32>(k3_0049F9B0, game::exe::fn::other::BSP_TrafficRecord_Construct, self); }
inline s32 SceneClassMap_RegisterClass(Word self, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::other::BSP_SceneClassMap_RegisterClass, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline s32 Geometry_NormalizeVector2DWithCutoff(Word self) { return callVia<s32>(k3_004F2F40, game::exe::fn::other::BSP_Geometry_NormalizeVector2DWithCutoff, self); }
inline float Geometry_NormalizedSignedAngle2D(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callFloatVia(k3_004F4C60, game::exe::fn::other::BSP_Geometry_NormalizedSignedAngle2D, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 PolygonPartition_ActiveChainOutsideTriangle(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004F4CD0, game::exe::fn::other::BSP_PolygonPartition_ActiveChainOutsideTriangle, self, {a1, a2, a3, a4, a5}); }
inline bool PolygonPartition_SelectAdmissibleSeed(Word self) { return callVia<bool>(k3_004F4EC0, game::exe::fn::other::BSP_PolygonPartition_SelectAdmissibleSeed, self); }
inline s32 function_4F60E0(Word self, Word a1) { return callVia<s32>(k3_004F60E0, game::exe::fn::shared::fn_4F60E0, self, {a1}); }
inline s32 UnitOwnerEntity_Construct(Word self, Word a1) { return callVia<s32>(k3_0077EED0, game::exe::fn::ordnance::construct, self, {a1}); }
inline s32 TickRegistration_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00875890, game::exe::fn::step::construct, self, {a1, a2}); }
}
}
