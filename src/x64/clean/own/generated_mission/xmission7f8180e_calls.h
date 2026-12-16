// xmission7f8180e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission7f8180e_types.h"

namespace game::xmission7f8180e {
constexpr u32 kTable_RaceRecord = 0xD08D20;   // table of functions
constexpr u32 kText_thrust = 0xD09478;   // "thrust"
constexpr u32 kText_toTurn = 0xD09470;   // "toTurn"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_7>* const table_E0B080 = &global<Ref<Object_7>>(0xE0B080);
inline u16& g_E0B6CC = global<u16>(0xE0B6CC);
inline u8& g_E0B6CE = global<u8>(0xE0B6CE);
inline Ref<Object_20>& g_E188A8 = global<Ref<Object_20>>(0xE188A8);
inline Ref<Object_35>& g_E198C4 = global<Ref<Object_35>>(0xE198C4);
inline u8& g_F876A1 = global<u8>(0xF876A1);
inline float& g_F876A4 = global<float>(0xF876A4);
inline float& g_F876A8 = global<float>(0xF876A8);
inline float& g_F876AC = global<float>(0xF876AC);
inline s32& g_F876B0 = global<s32>(0xF876B0);
inline float& g_F876B4 = global<float>(0xF876B4);
inline u16& g_F876B8 = global<u16>(0xF876B8);
inline s32& g_F8AB04 = global<s32>(0xF8AB04);
namespace exe {
inline s32 SpatialIndex_RefreshMovedNodes(Word self, Word ebx_, Word a1) { return callWith<s32>(0x98BDB0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 FixedStep_TailHookStub() { return call<s32>(0xA317F0, 0); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 DYN_PhysicsWorld_Simulate(Word self, Word a1) { return call<s32>(0xC5C540, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return call<SpatialIndex*>(0x42E630, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 GameDynamicsList_ApplyBuoyancyStep(Word self, Word a1) { return call<s32>(0x4462D0, self, {a1}); }
inline Object_29* FrameJobPool_GetSingleton(Word self) { return call<Object_29*>(0x4C1130, self); }
inline s32 function_4E6050(Word self) { return call<s32>(0x4E6050, self); }
inline s32 Session_FlushOutboundStep(Word self, Word a1, Word a2) { return call<s32>(0x76FFC0, self, {a1, a2}); }
inline s32 Session_PumpStep(Word self, Word a1) { return call<s32>(0x778450, self, {a1}); }
inline s32 Replication_ApplyPendingEntityCreates() { return call<s32>(0x77EC20, 0); }
inline s32 Recon_ServicePeriodicRefresh(Word a1) { return call<s32>(0x8079B0, 0, {a1}); }
inline s32 TickRegistry_FlushPendingGroups() { return call<s32>(0x874C90, 0); }
inline s32 FixedStepCallbackList_Run() { return call<s32>(0x874DE0, 0); }
inline s32 StepJobWave3_GetDescriptor(Word self) { return call<s32>(0x8754D0, self); }
inline s32 StepJobWave1_GetDescriptor(Word self) { return call<s32>(0x8755A0, self); }
inline Object_32* StepJobInterpolation_GetDescriptor(Word self) { return call<Object_32*>(0x875670, self); }
inline s32 StepJobWave2_GetDescriptor(Word self) { return call<s32>(0x875750, self); }
inline s32 MissionLuaHost_DrainQueuedCalls(Word self) { return call<s32>(0x888230, self); }
inline s32 World_ReleaseExpiredObjects(Word self) { return call<s32>(0x903610, self); }
inline UnitInstance* EntityAncestor(Word self, Word a1) { return callVia<UnitInstance*>(k3_00923810, 0x923810, self, {a1}); }
inline float UnitInstance_GetHealth(Word self) { return callFloat(0x923BE0, self); }
inline s32 SEntity_InitAll(Word self, Word ebx_) { return callWith<s32>(0x925F20, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 DeferredEntityEventQueue_Drain() { return callVia<s32>(k3_00926700, 0x926700, 0); }
inline s32 EntityEventQueues_FlushPending() { return call<s32>(0x9273A0, 0); }
inline s32 EntityThinkList_RunDue(Word a1) { return call<s32>(0x929460, 0, {a1}); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloat(0x92D730, self); }
}
}
