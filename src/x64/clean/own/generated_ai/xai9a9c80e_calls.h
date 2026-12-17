// xai9a9c80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9a9c80e_types.h"

namespace game::xai9a9c80e {
constexpr u32 kTable_BotTaskDogfight = game::exe::var::rdata::rdata_D1F9B0;   // table of functions
constexpr u32 kTable_BotTaskDogfight_ = game::exe::var::rdata::rdata_D1F9AC;   // table of functions
constexpr u32 kTable_BotTaskDogfight__ = game::exe::var::rdata::rdata_D1F9A8;   // table of functions
constexpr u32 kText_autoaim = game::exe::var::text::autoaim;   // "_autoaim"
constexpr u32 kText_follow = game::exe::var::text::follow;   // "_follow"
constexpr u32 kText_goaway = game::exe::var::text::goaway;   // "_goaway"
constexpr u32 kText_state_moveTo = game::exe::var::text::state_moveTo;   // "_state_moveTo"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
namespace exe {
inline s32 BotTask_ConstructBaseFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099C8B0, game::exe::fn::ai::BSP_BotTask_ConstructBaseFromStream, self, {a1, a2, a3}); }
inline s32 BotTask_SaveBase(Word self, Word a1) { return callVia<s32>(k3_0099D060, game::exe::fn::ai::BSP_BotTask_SaveBase, self, {a1}); }
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, game::exe::fn::ai::BSP_BotTask_DescribeAvoidFlags, self, {a1}); }
inline s32 BotTaskDogfight_SetTarget(Word self, Word a1) { return callVia<s32>(k3_009A7650, game::exe::fn::ai::BSP_BotTaskDogfight_SetTarget, self, {a1}); }
inline s32 BotTaskDogfight_ConstructApproachBlockFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A9670, game::exe::fn::ai::BSP_BotTaskDogfight_ConstructApproachBlockFromSt, self, {a1, a2}); }
inline s32 BotTaskDogfight_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A9810, game::exe::fn::ai::BSP_BotTaskDogfight_Construct, self, {a1, a2}); }
inline s32 BotTaskDogfight_SwitchState(Word self, Word a1) { return callVia<s32>(k3_009A9D50, game::exe::fn::ai::BSP_BotTaskDogfight_SwitchState, self, {a1}); }
inline s32 BotApproachDogfight_Save(Word self, Word a1) { return callVia<s32>(k3_009AA410, game::exe::fn::other::BSP_BotApproachDogfight_Save, self, {a1}); }
inline s32 BotApproach_SaveAltitudeLeg(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009BEAA0, game::exe::fn::other::BSP_BotApproach_SaveAltitudeLeg, self, {a1, a2, a3}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, game::exe::fn::ai::BSP_BotApproach_BindToTask, self, {a1}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD5010, game::exe::fn::files::BSP_ArchiveWriterRef_Open, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BotStateRegistry_ReadCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411170, game::exe::fn::other::BSP_BotStateRegistry_ReadCurrent, self, {a1, a2}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, game::exe::fn::other::BSP_BotStateRegistry_NameOrUndefined, self, {a1}); }
inline s32 BotStateRegistry_WriteCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411450, game::exe::fn::other::BSP_BotStateRegistry_WriteCurrent, self, {a1, a2}); }
inline Object_10* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<Object_10*>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline Object_10* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_10*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
template <class... A> s32 FormatString256(A... a) { return callVia<s32>(k3_004B8490, game::exe::fn::other::BSP_FormatString256, 0, {Word(a)...}); }
inline EntityPose* CommandTarget_ResolveObject(Word self) { return callVia<EntityPose*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, game::exe::fn::director::currentOrder, self); }
inline u8 Game_PointOutsideMapBounds(Word self, Word a1) { return callVia<u8>(k3_0071C4F0, game::exe::fn::planes::isOutsideMap, self, {a1}); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<CommandTarget*>(k3_0071EB60, game::exe::fn::planes::orderedTarget, self); }
inline s32 STL_String_AppendPtrCount(Word self, Word a1, Word a2) { return callVia<s32>(k3_007B7CC0, game::exe::fn::other::STL_String_AppendPtrCount_007b7cc0, self, {a1, a2}); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007B7E70, game::exe::fn::ai::BSP_BotTask_BuildDebugString, 0, {a1, a2, a3}); }
inline EntityPose* Unit_FindGunTarget(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<EntityPose*>(k3_007B96F0, game::exe::fn::weapons::BSP_Unit_FindGunTarget, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 Plane_NeighboursClearTarget(Word self) { return callVia<s32>(k3_007B9740, game::exe::fn::planes::BSP_Plane_NeighboursClearTarget, self); }
inline bool Unit_PilotTargetIs(Word self, Word a1) { return callVia<bool>(k3_007BBC10, game::exe::fn::planes::BSP_Unit_PilotTargetIs, self, {a1}); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
inline float PlaneClass_StallRangeSpeed(Word self) { return callFloatVia(k3_007C4830, game::exe::fn::planes::BSP_PlaneClass_StallRangeSpeed, self); }
}
}
