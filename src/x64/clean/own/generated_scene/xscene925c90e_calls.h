// xscene925c90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene925c90e_types.h"

namespace game::xscene925c90e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_EntityRegistry = game::exe::var::rdata::rdata_D19284;   // table of functions
constexpr u32 kTable_GameEntity = game::exe::var::rdata::rdata_D192E0;   // table of functions
constexpr u32 kTable_GameEntity_ = game::exe::var::rdata::rdata_D192C8;   // table of functions
constexpr u32 kTable_GameEntity__ = game::exe::var::rdata::rdata_D192C0;   // table of functions
constexpr u32 kTable_GameEntity___ = game::exe::var::rdata::rdata_D192BC;   // table of functions
constexpr u32 kTable_VehicleClass = game::exe::var::rdata::rdata_CFF378;   // table of functions
constexpr u32 kTable_WarningManager = game::exe::var::rdata::rdata_CE37FC;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_gameEntity = game::exe::var::text::gameEntity;   // "_gameEntity"
constexpr u32 kText_roleAvailable = game::exe::var::text::roleAvailable;   // "roleAvailable"
constexpr u32 kText_thinkFunction = game::exe::var::text::thinkFunction;   // "thinkFunction"
constexpr u32 kText_timing = game::exe::var::text::timing;   // "timing"
inline u8& g_E18684 = global<u8>(game::exe::var::data::data_E18684);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline Ref<Object_21>& g_F899B8 = global<Ref<Object_21>>(game::exe::var::data::data_F899B8);
inline Ref<Object_9>& g_F899C4 = global<Ref<Object_9>>(game::exe::var::data::queueHead);
inline s32& g_F899C8 = global<s32>(game::exe::var::data::data_F899C8);
inline Ref<Object_16>& g_F899D0 = global<Ref<Object_16>>(game::exe::var::data::data_F899D0);
inline s32& g_F899FC = global<s32>(game::exe::var::entityRegistry::at2);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 HitRecord_Reset(Word self) { return callVia<s32>(k3_00470470, game::exe::fn::hit::reset, self); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, game::exe::fn::hit::letGo, self); }
inline Object_2* ObserverLockOwner_Get(Word self) { return callVia<Object_2*>(k3_00694280, game::exe::fn::shared::lockOfLinks, self); }
inline s32 ObserverEndpoint_NotifySlot08(Word self) { return callVia<s32>(k3_00696340, game::exe::fn::other::BSP_ObserverEndpoint_NotifySlot08, self); }
inline s32 Entity_InheritRaceAndActivate(Word self) { return callVia<s32>(k3_00923840, game::exe::fn::physics::wakeThing, self); }
inline s32 Entity_DispatchQueuedHit(Word self, Word a1, Word a2) { return callVia<s32>(k3_009239A0, game::exe::fn::other::BSP_Entity_DispatchQueuedHit, self, {a1, a2}); }
inline Object_14* EntityRegistry_GetPendingInitLock(Word self) { return callVia<Object_14*>(k3_00924810, game::exe::fn::app::BSP_EntityRegistry_GetPendingInitLock, self); }
inline Object_19* PendingEntityLock_Get(Word self) { return callVia<Object_19*>(k3_009248D0, game::exe::fn::other::BSP_PendingEntityLock_Get, self); }
inline Object_24* DeferredEntityEventLock_Get(Word self) { return callVia<Object_24*>(k3_00924990, game::exe::fn::other::BSP_DeferredEntityEventLock_Get, self); }
inline Object_17* STL_list_BuyNodeEntityPtr(Word a1, Word a2, Word a3) { return callVia<Object_17*>(k3_00924B10, game::exe::fn::other::STL_list_BuyNodeEntityPtr_00924b10, 0, {a1, a2, a3}); }
inline s32 EntityWriteArchive(Word self, Word a1) { return callVia<s32>(k3_00924D90, game::exe::fn::saved::writeEntity, self, {a1}); }
inline s32 HitRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00925050, game::exe::fn::other::BSP_HitRecord_Assign, self, {a1}); }
inline s32 SceneNode_Construct(Word self) { return callVia<s32>(k3_00925CE0, game::exe::fn::other::BSP_SceneNode_Construct, self); }
inline Object_9* STL_list_BuyNodeHitRecord(Word a1, Word a2, Word a3) { return callVia<Object_9*>(k3_00926670, game::exe::fn::other::STL_list_BuyNodeHitRecord_00926670, 0, {a1, a2, a3}); }
inline s32 STL_xlen_throw(Word self, Word a1) { return callVia<s32>(k3_009267F0, game::exe::fn::other::STL_xlen_throw_009267f0, self, {a1}); }
inline s32 function_926890(Word self, Word a1) { return callVia<s32>(k3_00926890, game::exe::fn::other::fn_926890, self, {a1}); }
inline s32 SEntity_PushPending(Word self) { return callVia<s32>(k3_00926BE0, game::exe::fn::other::BSP_SEntity_PushPending, self); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
inline s32 MissionScoring_NotifyEntity(Word self) { return callVia<s32>(k3_00927F60, game::exe::fn::mission::notifyUnit, self); }
inline Object_33* EntityRegistry_GetSceneLock(Word self) { return callVia<Object_33*>(k3_00928240, game::exe::fn::other::BSP_EntityRegistry_GetSceneLock, self); }
inline s32 EntityIdTable_Allocate(Word self, Word a1, Word a2) { return callVia<s32>(k3_009517C0, game::exe::fn::other::BSP_EntityIdTable_Allocate, self, {a1, a2}); }
}
}
