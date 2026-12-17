// xmission7f8180e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission7f8180e_types.h"

namespace game::xmission7f8180e {
constexpr u32 kTable_RaceRecord = game::exe::var::rdata::rdata_D08D20;   // table of functions
constexpr u32 kText_thrust = game::exe::var::text::thrust;   // "thrust"
constexpr u32 kText_toTurn = game::exe::var::text::toTurn;   // "toTurn"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_7>* const table_E0B080 = &global<Ref<Object_7>>(game::exe::var::mission::partyNames);
inline u16& g_E0B6CC = global<u16>(game::exe::var::planes::nextStep);
inline u8& g_E0B6CE = global<u8>(game::exe::var::data::data_E0B6CE);
inline Ref<Object_20>& g_E188A8 = global<Ref<Object_20>>(game::exe::var::theGame);
inline Ref<Object_35>& g_E198C4 = global<Ref<Object_35>>(game::exe::var::view);
inline u8& g_F876A1 = global<u8>(game::exe::var::data::data_F876A1);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline float& g_F876A8 = global<float>(game::exe::var::clockA8);
inline float& g_F876AC = global<float>(game::exe::var::stepSeconds);
inline s32& g_F876B0 = global<s32>(game::exe::var::stepNumber);
inline float& g_F876B4 = global<float>(game::exe::var::data::data_F876B4);
inline u16& g_F876B8 = global<u16>(game::exe::var::pictureParity);
inline s32& g_F8AB04 = global<s32>(game::exe::var::data::data_F8AB04);
namespace exe {
inline s32 SpatialIndex_RefreshMovedNodes(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_SpatialIndex_RefreshMovedNodes, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 FixedStep_TailHookStub() { return callVia<s32>(k3_00A317F0, game::exe::fn::other::BSP_FixedStep_TailHookStub, 0); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 DYN_PhysicsWorld_Simulate(Word self, Word a1) { return callVia<s32>(k3_00C5C540, game::exe::fn::other::DYN_PhysicsWorld_Simulate, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return callVia<SpatialIndex*>(k3_0042E630, game::exe::fn::hit::space, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 GameDynamicsList_ApplyBuoyancyStep(Word self, Word a1) { return callVia<s32>(k3_004462D0, game::exe::fn::ships::BSP_GameDynamicsList_ApplyBuoyancyStep, self, {a1}); }
inline Object_29* FrameJobPool_GetSingleton(Word self) { return callVia<Object_29*>(k3_004C1130, game::exe::fn::app::BSP_FrameJobPool_GetSingleton, self); }
inline s32 function_4E6050(Word self) { return callVia<s32>(k3_004E6050, game::exe::fn::other::fn_4E6050, self); }
inline s32 Session_FlushOutboundStep(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076FFC0, game::exe::fn::network::BSP_Session_FlushOutboundStep, self, {a1, a2}); }
inline s32 Session_PumpStep(Word self, Word a1) { return callVia<s32>(k3_00778450, game::exe::fn::network::BSP_Session_PumpStep, self, {a1}); }
inline s32 Replication_ApplyPendingEntityCreates() { return callVia<s32>(k3_0077EC20, game::exe::fn::other::BSP_Replication_ApplyPendingEntityCreates, 0); }
inline s32 Recon_ServicePeriodicRefresh(Word a1) { return callVia<s32>(k3_008079B0, game::exe::fn::ship::lookNow, 0, {a1}); }
inline s32 TickRegistry_FlushPendingGroups() { return callVia<s32>(k3_00874C90, game::exe::fn::other::BSP_TickRegistry_FlushPendingGroups, 0); }
inline s32 FixedStepCallbackList_Run() { return callVia<s32>(k3_00874DE0, game::exe::fn::other::BSP_FixedStepCallbackList_Run, 0); }
inline s32 StepJobWave3_GetDescriptor(Word self) { return callVia<s32>(k3_008754D0, game::exe::fn::script::BSP_StepJobWave3_GetDescriptor, self); }
inline s32 StepJobWave1_GetDescriptor(Word self) { return callVia<s32>(k3_008755A0, game::exe::fn::script::BSP_StepJobWave1_GetDescriptor, self); }
inline Object_32* StepJobInterpolation_GetDescriptor(Word self) { return callVia<Object_32*>(k3_00875670, game::exe::fn::script::BSP_StepJobInterpolation_GetDescriptor, self); }
inline s32 StepJobWave2_GetDescriptor(Word self) { return callVia<s32>(k3_00875750, game::exe::fn::script::BSP_StepJobWave2_GetDescriptor, self); }
inline s32 MissionLuaHost_DrainQueuedCalls(Word self) { return callVia<s32>(k3_00888230, game::exe::fn::script::BSP_MissionLuaHost_DrainQueuedCalls, self); }
inline s32 World_ReleaseExpiredObjects(Word self) { return callVia<s32>(k3_00903610, game::exe::fn::other::BSP_World_ReleaseExpiredObjects, self); }
inline UnitInstance* EntityAncestor(Word self, Word a1) { return callVia<UnitInstance*>(k3_00923810, game::exe::fn::entity::ancestor, self, {a1}); }
inline float UnitInstance_GetHealth(Word self) { return callFloatVia(k3_00923BE0, game::exe::fn::entity::health, self); }
inline s32 SEntity_InitAll(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::sEntity::initAll, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 DeferredEntityEventQueue_Drain() { return callVia<s32>(k3_00926700, game::exe::fn::other::BSP_DeferredEntityEventQueue_Drain, 0); }
inline s32 EntityEventQueues_FlushPending() { return callVia<s32>(k3_009273A0, game::exe::fn::other::BSP_EntityEventQueues_FlushPending, 0); }
inline s32 EntityThinkList_RunDue(Word a1) { return callVia<s32>(k3_00929460, game::exe::fn::other::BSP_EntityThinkList_RunDue, 0, {a1}); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloatVia(k3_0092D730, game::exe::fn::body::axisSpeed, self); }
}
}
