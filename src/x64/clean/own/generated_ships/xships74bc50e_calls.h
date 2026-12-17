// xships74bc50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships74bc50e_types.h"

namespace game::xships74bc50e {
constexpr u32 kText_CommandBuilding = game::exe::var::text::CommandBuilding;   // "CommandBuilding"
constexpr u32 kText_LandingCommanderPlayer = game::exe::var::text::LandingCommanderPlayer;   // "LandingCommanderPlayer"
constexpr u32 kText_LandingPoint = game::exe::var::text::LandingPoint;   // "LandingPoint"
constexpr u32 kText_SpawnPhase = game::exe::var::text::SpawnPhase;   // "SpawnPhase"
constexpr u32 kText_gyorsPartraszallas = game::exe::var::text::gyorsPartraszallas;   // "gyorsPartraszallas"
constexpr u32 kText_horgony = game::exe::var::text::horgony;   // "horgony"
constexpr u32 kText_horgonyMatrix = game::exe::var::text::horgonyMatrix;   // "horgonyMatrix"
constexpr u32 kText_horgonyPont = game::exe::var::text::horgonyPont;   // "horgonyPont"
constexpr u32 kText_landingship = game::exe::var::text::landingship;   // "_landingship"
constexpr u32 kText_lastTalaj = game::exe::var::text::lastTalaj;   // "lastTalaj"
constexpr u32 kText_nyitva = game::exe::var::text::nyitva;   // "nyitva"
constexpr u32 kText_nyitzarTimer = game::exe::var::text::nyitzarTimer;   // "nyitzarTimer"
constexpr u32 kText_partraszallas = game::exe::var::text::partraszallas;   // "partraszallas"
constexpr u32 kText_partraszalltunk = game::exe::var::text::partraszalltunk;   // "partraszalltunk"
constexpr u32 kText_rampaElfordulas = game::exe::var::text::rampaElfordulas;   // "rampaElfordulas"
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BD6830, game::exe::fn::saved::readField, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline Object_11* operator_new(Word a1) { return call<Object_11*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, game::exe::fn::saved::endReader, self); }
inline s32 EntityHandleTable_Resolve(Word self) { return callVia<s32>(k3_00521E30, game::exe::fn::entity::ofHandle, self); }
inline s32 LandConvoy_OnMemberDamaged(Word self, Word a1) { return callVia<s32>(k3_00742330, game::exe::fn::other::BSP_LandConvoy_OnMemberDamaged, self, {a1}); }
inline ScenePropertyBag* LandingShip_BeginLandingAtPad(Word self, Word a1, Word a2) { return callVia<ScenePropertyBag*>(k3_0074A990, game::exe::fn::planes::BSP_LandingShip_BeginLandingAtPad, self, {a1, a2}); }
inline s32 PointsArray_ReserveCapacity(Word self, Word a1) { return callVia<s32>(k3_0074D190, game::exe::fn::other::BSP_PointsArray_ReserveCapacity, self, {a1}); }
inline s32 UnitVehicleBase_Destruct(Word self) { return callVia<s32>(k3_0081F3A0, game::exe::fn::unitLife::destructShip, self); }
inline s32 ShipUnit_BindSectionPoints_Provisional(Word self) { return callVia<s32>(k3_0081F980, game::exe::fn::ship::bindSectionPoints, self); }
inline ScenePropertyBag* ScenePropertyBag_Find(Word self, Word a1) { return callVia<ScenePropertyBag*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
inline s32 UnitInstance_AddDamage(Word self, Word a1) { return callVia<s32>(k3_0095DA00, game::exe::fn::other::BSP_UnitInstance_AddDamage, self, {a1}); }
}
}
