// xai99c8b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai99c8b0e_types.h"

namespace game::xai99c8b0e {
constexpr u32 kTable_BotApproachCloseToShip = game::exe::var::rdata::rdata_D1F470;   // table of functions
constexpr u32 kTable_BotTask = game::exe::var::rdata::rdata_D05708;   // table of functions
constexpr u32 kTable_BotTaskFactory = game::exe::var::rdata::rdata_D1F3E0;   // table of functions
constexpr u32 kText_AV_GUN = game::exe::var::text::AV_GUN;   // "AV_GUN "
constexpr u32 kText_AV_TERR = game::exe::var::text::AV_TERR;   // "AV_TERR"
constexpr u32 kText_AV_VEH = game::exe::var::text::AV_VEH;   // "AV_VEH "
constexpr u32 kText_avoidFlags = game::exe::var::text::avoidFlags;   // "avoidFlags"
constexpr u32 kText_x = game::exe::var::rdata::rdata_D05704;   // "@>{"
inline Ref<Object_17>& g_E188A8 = global<Ref<Object_17>>(game::exe::var::theGame);
inline s32& g_F8A30C = global<s32>(game::exe::var::data::data_F8A30C);
inline Ref<BotTaskFactory>& g_F8A314 = global<Ref<BotTaskFactory>>(game::exe::var::data::data_F8A314);
namespace exe {
inline s32 PilotBot_AvoidVehicles(Word self) { return callVia<s32>(k3_0099B670, game::exe::fn::planes::BSP_PilotBot_AvoidVehicles, self); }
inline s32 PilotAvoidBands_Insert(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099B790, game::exe::fn::planes::BSP_PilotAvoidBands_Insert, self, {a1, a2}); }
inline s32 Plane_LatchYawRateMultiplier(Word self, Word a1) { return callVia<s32>(k3_0099BB00, game::exe::fn::planes::BSP_Plane_LatchYawRateMultiplier, self, {a1}); }
inline s32 PilotPlan_Construct(Word self, Word a1) { return callVia<s32>(k3_0099BE30, game::exe::fn::planes::BSP_PilotPlan_Construct_0099be30, self, {a1}); }
inline float PilotBot_HeadingDiffCalc(Word self, Word a1) { return callFloatVia(k3_0099D0A0, game::exe::fn::planes::BSP_PilotBot_HeadingDiffCalc, self, {a1}); }
inline s32 PilotBot_AvoidGunfire(Word self) { return callVia<s32>(k3_0099EC40, game::exe::fn::weapons::BSP_PilotBot_AvoidGunfire, self); }
inline s32 PilotBot_AvoidTerrain(Word self) { return callVia<s32>(k3_0099F1C0, game::exe::fn::planes::BSP_PilotBot_AvoidTerrain, self); }
inline s32 BotTaskGun_Construct(Word self, Word a1) { return callVia<s32>(k3_009FAAD0, game::exe::fn::weapons::BSP_BotTaskGun_Construct, self, {a1}); }
inline s32 BotTaskGun_InitAimParameters(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009FAB60, game::exe::fn::weapons::BSP_BotTaskGun_InitAimParameters, self, {a1, a2, a3, a4}); }
inline s32 PilotBot_OpportunisticRocketConstruct(Word self, Word a1) { return callVia<s32>(k3_009FCEF0, game::exe::fn::weapons::BSP_PilotBot_OpportunisticRocketConstruct, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415510, game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline s32 ObservedOwnerBase_Destroy(Word self) { return callVia<s32>(k3_0064A610, game::exe::fn::other::BSP_ObservedOwnerBase_Destroy, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
}
}
