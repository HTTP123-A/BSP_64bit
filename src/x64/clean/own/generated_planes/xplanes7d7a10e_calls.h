// xplanes7d7a10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes7d7a10e_types.h"

namespace game::xplanes7d7a10e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_CommandControllerBase = game::exe::var::rdata::rdata_CFD99C;   // table of functions
constexpr u32 kTable_MPlaneFighter = game::exe::var::rdata::rdata_D06920;   // table of functions
constexpr u32 kTable_MPlaneFighter_ = game::exe::var::rdata::rdata_D06908;   // table of functions
constexpr u32 kTable_MPlaneFighter__ = game::exe::var::rdata::rdata_D06900;   // table of functions
constexpr u32 kTable_MPlaneFighter___ = game::exe::var::rdata::rdata_D068FC;   // table of functions
constexpr u32 kTable_MPlaneFighter____ = game::exe::var::rdata::rdata_D068F4;   // table of functions
constexpr u32 kTable_MPlaneFighter_____ = game::exe::var::rdata::rdata_D068DC;   // table of functions
constexpr u32 kTable_MPlaneFighter______ = game::exe::var::rdata::rdata_D068D8;   // table of functions
constexpr u32 kTable_MPlaneFighter_______ = game::exe::var::rdata::rdata_D06898;   // table of functions
constexpr u32 kTable_PlaneActuatorBlock = game::exe::var::rdata::rdata_D0862C;   // table of functions
constexpr u32 kTable_PlaneFlightController = game::exe::vtable::PlanesController;   // table of functions
constexpr u32 kTable_PlaneFlightController_ = game::exe::vtable::PlanesDynamics;   // table of functions
constexpr u32 kTable_PlaneNeighbours = game::exe::var::rdata::rdata_D06B88;   // table of functions
constexpr u32 kText_default = game::exe::var::text::default_;   // "default"
inline s32& g_F87330 = global<s32>(game::exe::var::planes::tumbleLeast);
inline s32& g_F87334 = global<s32>(game::exe::var::planes::tumbleMost);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 function_B78670(Word self, Word a1) { return callVia<s32>(k3_00B78670, game::exe::fn::scene::movementNumber, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline MPlaneFighter* operator_new(Word a1) { return call<MPlaneFighter*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline Vec3* function_4181A0(Word self, Word a1) { return callVia<Vec3*>(k3_004181A0, game::exe::fn::weapons::fn_4181A0, self, {a1}); }
inline Vec3* Vector3f_SetRandomUnitDirection(Word self) { return callVia<Vec3*>(k3_00439950, game::exe::fn::planes::randomDirection, self); }
inline s32 RetainedReference_Assign(Word self, Word a1) { return callVia<s32>(k3_004845D0, game::exe::fn::effect::keepEffect, self, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, game::exe::fn::followObserverMember::destroy, self); }
inline s32 PlaneUnitInstance_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_007CFD20, game::exe::fn::plane::construct, self, {a1, a2}); }
inline MPlaneFighter* MPlaneFighter_Construct(Word self, Word a1) { return callVia<MPlaneFighter*>(k3_007DD9B0, game::exe::fn::planes::BSP_MPlaneFighter_Construct, self, {a1}); }
inline s32 PointEffect_Create(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<s32>(k3_008689C0, game::exe::fn::planes::effectOnPart, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 TickSubnode_BaseCleanup(Word self) { return callVia<s32>(k3_00875B30, game::exe::fn::other::BSP_TickSubnode_BaseCleanup, self); }
inline s32 TickSubnode_Reparent(Word self, Word a1) { return callVia<s32>(k3_00876020, game::exe::fn::step::move, self, {a1}); }
inline s32 Unit_SetVehicleClass(Word self, Word a1) { return callVia<s32>(k3_009553D0, game::exe::fn::unit::setVehicleClass, self, {a1}); }
}
}
