// xai9fb190e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9fb190e_types.h"

namespace game::xai9fb190e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_BotApproachTargetRef = game::exe::var::rdata::rdata_D21CB4;   // table of functions
constexpr u32 kTable_ObserverHandleDerived = game::exe::vtable::EntityWatcherB;   // table of functions
constexpr u32 kText_bullpos = game::exe::var::text::bullpos;   // "bullpos"
constexpr u32 kText_error = game::exe::var::text::error;   // "error"
constexpr u32 kText_precision = game::exe::var::text::precision;   // "precision"
constexpr u32 kText_projtime = game::exe::var::text::projtime;   // "projtime"
constexpr u32 kText_vehicle = game::exe::var::text::vehicle;   // "vehicle"
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline BotPathLegManager* BotPathLegManager_Get(Word self) { return callVia<BotPathLegManager*>(k3_009BD400, game::exe::fn::other::BSP_BotPathLegManager_Get, self); }
inline s32 PilotBot_OpportunisticRocketRangeSlot(Word self) { return callVia<s32>(k3_009F99B0, game::exe::fn::weapons::BSP_PilotBot_OpportunisticRocketRangeSlot, self); }
inline s32 BotApproachTargetRef_PickBodyFrameAimOffset(Word self) { return callVia<s32>(k3_009FA260, game::exe::fn::ai::BSP_BotApproachTargetRef_PickBodyFrameAimOffset, self); }
inline s32 BotApproachTargetRef_Update(Word self, Word a1) { return callVia<s32>(k3_009FADA0, game::exe::fn::ai::BSP_BotApproachTargetRef_Update, self, {a1}); }
inline Object_17* BotPathLegLock_Get(Word self) { return callVia<Object_17*>(k3_009FB010, game::exe::fn::other::BSP_BotPathLegLock_Get, self); }
inline s32 BotApproachTargetRef_BindTarget(Word self, Word a1) { return callVia<s32>(k3_009FB190, game::exe::fn::ai::BSP_BotApproachTargetRef_BindTarget, self, {a1}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude, self, {a1, a2}); }
inline s32 BotPathLegManager_Register(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FC000, game::exe::fn::other::BSP_BotPathLegManager_Register, self, {a1, a2}); }
inline s32 BotPathLegManager_Remove(Word self, Word a1) { return callVia<s32>(k3_009FC1C0, game::exe::fn::other::BSP_BotPathLegManager_Remove, self, {a1}); }
inline s32 PilotBot_OpportunisticRocketSetRocketRef(Word self, Word a1) { return callVia<s32>(k3_009FCF90, game::exe::fn::weapons::BSP_PilotBot_OpportunisticRocketSetRocketRef, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 ArchiveReaderRef_Destroy(Word self) { return callVia<s32>(k3_00410630, game::exe::fn::files::BSP_ArchiveReaderRef_Destroy, self); }
inline s32 Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00414D10, game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch, self, edx_, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 EntityPose_GetDerivedAffineInverse(Word self) { return callVia<s32>(k3_00414E10, game::exe::fn::entity::inverseOf, self); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline float Math_ClampFloatByRef(Word self, Word edx_, Word a1) { return callFloatRegistersVia(k3_00415620, game::exe::fn::other::BSP_Math_ClampFloatByRef, self, edx_, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline Vector3* Vector3f_SubtractTo(Word self, Word a1, Word a2) { return callVia<Vector3*>(k3_00427C90, game::exe::fn::other::BSP_Vector3f_SubtractTo, self, {a1, a2}); }
inline Vector3f* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Vector3f*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline Object_10* GameTuning_GetSingleton(Word self) { return callVia<Object_10*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline bool UnitInstance_IsAliveAndVisible(Word self) { return callVia<bool>(k3_0043F080, game::exe::fn::entity::isAliveAndVisible, self); }
inline bool Unit_UsesSmallTurnRollLimit(Word self) { return callVia<bool>(k3_0047B880, game::exe::fn::planes::turnsWell, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return callVia<s32>(k3_007BBBA0, game::exe::fn::planes::releaseOrdnance, self); }
inline s32 Unit_FindAimRocket(Word self, Word a1, Word a2) { return callVia<s32>(k3_007C1EB0, game::exe::fn::weapons::BSP_Unit_FindAimRocket, self, {a1, a2}); }
inline float Rocket_FlightTimeToRange(Word self, Word a1) { return callFloatVia(k3_00809E10, game::exe::fn::render::BSP_Rocket_FlightTimeToRange, self, {a1}); }
inline s32 Rocket_SetHomingTarget(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0080AA20, game::exe::fn::weapons::BSP_Rocket_SetHomingTarget, self, {a1, a2, a3}); }
inline s32 EntityAncestor(Word self, Word a1) { return callVia<s32>(k3_00923810, game::exe::fn::entity::ancestor, self, {a1}); }
}
}
