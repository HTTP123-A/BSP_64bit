// xships74bc50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships74bc50e_types.h"

namespace game::xships74bc50e {
constexpr u32 kText_CommandBuilding = 0xCE5870;   // "CommandBuilding"
constexpr u32 kText_LandingCommanderPlayer = 0xCFFC94;   // "LandingCommanderPlayer"
constexpr u32 kText_LandingPoint = 0xCE9238;   // "LandingPoint"
constexpr u32 kText_SpawnPhase = 0xCFFCAC;   // "SpawnPhase"
constexpr u32 kText_gyorsPartraszallas = 0xCFF974;   // "gyorsPartraszallas"
constexpr u32 kText_horgony = 0xCFF998;   // "horgony"
constexpr u32 kText_horgonyMatrix = 0xCFF91C;   // "horgonyMatrix"
constexpr u32 kText_horgonyPont = 0xCFF92C;   // "horgonyPont"
constexpr u32 kText_landingship = 0xCFF9A8;   // "_landingship"
constexpr u32 kText_lastTalaj = 0xCFF948;   // "lastTalaj"
constexpr u32 kText_nyitva = 0xCFF9A0;   // "nyitva"
constexpr u32 kText_nyitzarTimer = 0xCFF938;   // "nyitzarTimer"
constexpr u32 kText_partraszallas = 0xCFF988;   // "partraszallas"
constexpr u32 kText_partraszalltunk = 0xCFF964;   // "partraszalltunk"
constexpr u32 kText_rampaElfordulas = 0xCFF954;   // "rampaElfordulas"
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBD6830, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline Object_11* operator_new(Word a1) { return call<Object_11*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, 0x441A20, self); }
inline s32 EntityHandleTable_Resolve(Word self) { return call<s32>(0x521E30, self); }
inline s32 LandConvoy_OnMemberDamaged(Word self, Word a1) { return callVia<s32>(k3_00742330, 0x742330, self, {a1}); }
inline ScenePropertyBag* LandingShip_BeginLandingAtPad(Word self, Word a1, Word a2) { return callVia<ScenePropertyBag*>(k3_0074A990, 0x74A990, self, {a1, a2}); }
inline s32 PointsArray_ReserveCapacity(Word self, Word a1) { return callVia<s32>(k3_0074D190, 0x74D190, self, {a1}); }
inline s32 UnitVehicleBase_Destruct(Word self) { return call<s32>(0x81F3A0, self); }
inline s32 ShipUnit_BindSectionPoints_Provisional(Word self) { return call<s32>(0x81F980, self); }
inline ScenePropertyBag* ScenePropertyBag_Find(Word self, Word a1) { return callVia<ScenePropertyBag*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
inline s32 UnitInstance_AddDamage(Word self, Word a1) { return call<s32>(0x95DA00, self, {a1}); }
}
}
