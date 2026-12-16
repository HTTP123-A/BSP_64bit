// xscene4f2410e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4f2410e_types.h"

namespace game::xscene4f2410e {
constexpr u32 kFunction_4E5B00 = 0x4E5B00;
constexpr u32 kFunction_4E5BA0 = 0x4E5BA0;
constexpr u32 kFunction_CameraPath_CreateFromScene = 0x4EA760;
constexpr u32 kFunction_Entity5B_CreateFromScene = 0x4F0DB0;
constexpr u32 kFunction_Entity5C_CreateFromScene = 0x4F0EB0;
constexpr u32 kFunction_FreeCamera_SetMatrixReturnZero = 0x4E5BB0;
constexpr u32 kFunction_LandConvoy_CreateFromScene = 0x4F2700;
constexpr u32 kFunction_LandConvoy_PreloadTypeClasses = 0x4EE300;
constexpr u32 kFunction_LandingPoint_CreateFromScene = 0x4E9D40;
constexpr u32 kFunction_MovieCamLookat_CreateNamed = 0x4E9C10;
constexpr u32 kFunction_MovieCamPos_CreateNamed = 0x4E9AE0;
constexpr u32 kFunction_NavPoint_CreateNamed = 0x4E99B0;
constexpr u32 kFunction_SceneAirField_RegisterStock = 0x4E9900;
constexpr u32 kFunction_SceneClass_ReadStockLists = 0x4EA080;
constexpr u32 kFunction_SceneCloud_Instantiate = 0x4E9E40;
constexpr u32 kFunction_SceneCloud_RegisterClass = 0x4E9920;
constexpr u32 kFunction_SceneDatabase_CreateLandscape = 0x4F1460;
constexpr u32 kFunction_SceneDatabase_CreatePath = 0x4EA650;
constexpr u32 kFunction_SceneMotherShip_RegisterStock = 0x4E98F0;
constexpr u32 kFunction_SceneShipyard_RegisterStock = 0x4E9910;
constexpr u32 kFunction_SceneSquadron_RegisterStock = 0x4E6BC0;
constexpr u32 kFunction_SceneUnit_CreateAirField = 0x4F0930;
constexpr u32 kFunction_SceneUnit_CreateCommandBuilding = 0x4F10B0;
constexpr u32 kFunction_SceneUnit_CreateDestroyerGen = 0x4F0520;
constexpr u32 kFunction_SceneUnit_CreateLandFort = 0x4F0FB0;
constexpr u32 kFunction_SceneUnit_CreateLandingShipGen = 0x4F0790;
constexpr u32 kFunction_SceneUnit_CreateMotherShipGen = 0x4F0860;
constexpr u32 kFunction_SceneUnit_CreatePlaneSquadronGen = 0x4F0AD0;
constexpr u32 kFunction_SceneUnit_CreateShipyard = 0x4F0A00;
constexpr u32 kFunction_SceneUnit_CreateSubmarineGen = 0x4F05F0;
constexpr u32 kFunction_SceneUnit_CreateTBoatGen = 0x4F06C0;
constexpr u32 kFunction_SceneUnit_RegisterStockThunk = 0x4E98E0;
constexpr u32 kFunction_SceneWaterMine_Instantiate = 0x4E9F80;
constexpr u32 kFunction_SpawnPoint_CreateFromScene = 0x4F1A60;
constexpr u32 kFunction_Stationary_CreateFromScene = 0x4F0BE0;
constexpr u32 kFunction_Wreck_CreateFromScene = 0x4F0CC0;
constexpr u32 kTable_LandConvoy = 0xCEA570;   // table of functions
constexpr u32 kTable_LandConvoy_ = 0xCEA54C;   // table of functions
constexpr u32 kTable_LandConvoy__ = 0xCEA548;   // table of functions
constexpr u32 kTable_LandConvoy___ = 0xCEA540;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_AirField = 0xCE5738;   // "AirField"
constexpr u32 kText_CameraPath = 0xCE851C;   // "CameraPath"
constexpr u32 kText_Cloud = 0xCE7524;   // "Cloud"
constexpr u32 kText_CommandBuilding = 0xCE5870;   // "CommandBuilding"
constexpr u32 kText_DestroyerGen = 0xCEA7A0;   // "DestroyerGen"
constexpr u32 kText_FreeCamPos = 0xCEA72C;   // "FreeCamPos"
constexpr u32 kText_LandConvoy = 0xCEA700;   // "LandConvoy"
constexpr u32 kText_LandFort = 0xCE5864;   // "LandFort"
constexpr u32 kText_LandingPoint = 0xCE9238;   // "LandingPoint"
constexpr u32 kText_LandingShipGen = 0xCEA774;   // "LandingShipGen"
constexpr u32 kText_Landscape = 0xCEA740;   // "Landscape"
constexpr u32 kText_MotherShipGen = 0xCE5728;   // "MotherShipGen"
constexpr u32 kText_MovieCamLookat = 0xCE89B8;   // "MovieCamLookat"
constexpr u32 kText_MovieCamPos = 0xCE8830;   // "MovieCamPos"
constexpr u32 kText_NavPoint = 0xCE86A8;   // "NavPoint"
constexpr u32 kText_P_O = 0xCEA528;   // "P%O"
constexpr u32 kText_Path = 0xCEA738;   // "Path"
constexpr u32 kText_PeriodicEffect = 0xCEA70C;   // "PeriodicEffect"
constexpr u32 kText_PlaneSquadronGen = 0xCEA760;   // "PlaneSquadronGen"
constexpr u32 kText_Shipyard = 0xCE56E8;   // "Shipyard"
constexpr u32 kText_SimpleEffect = 0xCEA71C;   // "SimpleEffect"
constexpr u32 kText_SpawnPoint = 0xCE56B8;   // "SpawnPoint"
constexpr u32 kText_Stationary = 0xCEA044;   // "Stationary"
constexpr u32 kText_SubmarineGen = 0xCEA790;   // "SubmarineGen"
constexpr u32 kText_TBoatGen = 0xCEA784;   // "TBoatGen"
constexpr u32 kText_WaterMine = 0xCEA74C;   // "WaterMine"
constexpr u32 kText_Wreck = 0xCEA758;   // "Wreck"
constexpr u32 kText__0_O = 0xCEA554;   // "0%O"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<SceneClassMap>& g_E18680 = global<Ref<SceneClassMap>>(0xE18680);
namespace exe {
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline float Geometry_AsinClamped(Word a1) { return callFloat(0x42CF10, 0, {a1}); }
inline s32 function_442190(Word self, Word a1) { return call<s32>(0x442190, self, {a1}); }
inline s32 STL_CheckedDwordVector_Resize(Word self, Word a1, Word a2) { return call<s32>(0x492210, self, {a1, a2}); }
inline s32 TrafficRecord_Construct(Word self) { return callVia<s32>(k3_0049F9B0, 0x49F9B0, self); }
inline s32 SceneClassMap_RegisterClass(Word self, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(0x4EE250, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline s32 Geometry_NormalizeVector2DWithCutoff(Word self) { return callVia<s32>(k3_004F2F40, 0x4F2F40, self); }
inline float Geometry_NormalizedSignedAngle2D(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callFloatVia(k3_004F4C60, 0x4F4C60, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 PolygonPartition_ActiveChainOutsideTriangle(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4F4CD0, self, {a1, a2, a3, a4, a5}); }
inline bool PolygonPartition_SelectAdmissibleSeed(Word self) { return call<bool>(0x4F4EC0, self); }
inline s32 function_4F60E0(Word self, Word a1) { return callVia<s32>(k3_004F60E0, 0x4F60E0, self, {a1}); }
inline s32 UnitOwnerEntity_Construct(Word self, Word a1) { return call<s32>(0x77EED0, self, {a1}); }
inline s32 TickRegistration_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00875890, 0x875890, self, {a1, a2}); }
}
}
