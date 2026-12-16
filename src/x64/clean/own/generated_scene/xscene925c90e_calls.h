// xscene925c90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene925c90e_types.h"

namespace game::xscene925c90e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_EntityRegistry = 0xD19284;   // table of functions
constexpr u32 kTable_GameEntity = 0xD192E0;   // table of functions
constexpr u32 kTable_GameEntity_ = 0xD192C8;   // table of functions
constexpr u32 kTable_GameEntity__ = 0xD192C0;   // table of functions
constexpr u32 kTable_GameEntity___ = 0xD192BC;   // table of functions
constexpr u32 kTable_VehicleClass = 0xCFF378;   // table of functions
constexpr u32 kTable_WarningManager = 0xCE37FC;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_gameEntity = 0xD192B0;   // "_gameEntity"
constexpr u32 kText_roleAvailable = 0xD19288;   // "roleAvailable"
constexpr u32 kText_thinkFunction = 0xD192A0;   // "thinkFunction"
constexpr u32 kText_timing = 0xD19298;   // "timing"
inline u8& g_E18684 = global<u8>(0xE18684);
inline float& g_F876A4 = global<float>(0xF876A4);
inline Ref<Object_21>& g_F899B8 = global<Ref<Object_21>>(0xF899B8);
inline Ref<Object_9>& g_F899C4 = global<Ref<Object_9>>(0xF899C4);
inline s32& g_F899C8 = global<s32>(0xF899C8);
inline Ref<Object_16>& g_F899D0 = global<Ref<Object_16>>(0xF899D0);
inline s32& g_F899FC = global<s32>(0xF899FC);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, 0xBD1860, 0); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 HitRecord_Reset(Word self) { return call<s32>(0x470470, self); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, 0x4704B0, self); }
inline Object_2* ObserverLockOwner_Get(Word self) { return call<Object_2*>(0x694280, self); }
inline s32 ObserverEndpoint_NotifySlot08(Word self) { return callVia<s32>(k3_00696340, 0x696340, self); }
inline s32 Entity_InheritRaceAndActivate(Word self) { return callVia<s32>(k3_00923840, 0x923840, self); }
inline s32 Entity_DispatchQueuedHit(Word self, Word a1, Word a2) { return call<s32>(0x9239A0, self, {a1, a2}); }
inline Object_14* EntityRegistry_GetPendingInitLock(Word self) { return call<Object_14*>(0x924810, self); }
inline Object_19* PendingEntityLock_Get(Word self) { return call<Object_19*>(0x9248D0, self); }
inline Object_24* DeferredEntityEventLock_Get(Word self) { return call<Object_24*>(0x924990, self); }
inline Object_17* STL_list_BuyNodeEntityPtr(Word a1, Word a2, Word a3) { return call<Object_17*>(0x924B10, 0, {a1, a2, a3}); }
inline s32 EntityWriteArchive(Word self, Word a1) { return call<s32>(0x924D90, self, {a1}); }
inline s32 HitRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00925050, 0x925050, self, {a1}); }
inline s32 SceneNode_Construct(Word self) { return call<s32>(0x925CE0, self); }
inline Object_9* STL_list_BuyNodeHitRecord(Word a1, Word a2, Word a3) { return call<Object_9*>(0x926670, 0, {a1, a2, a3}); }
inline s32 STL_xlen_throw(Word self, Word a1) { return call<s32>(0x9267F0, self, {a1}); }
inline s32 function_926890(Word self, Word a1) { return call<s32>(0x926890, self, {a1}); }
inline s32 SEntity_PushPending(Word self) { return callVia<s32>(k3_00926BE0, 0x926BE0, self); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
inline s32 MissionScoring_NotifyEntity(Word self) { return call<s32>(0x927F60, self); }
inline Object_33* EntityRegistry_GetSceneLock(Word self) { return call<Object_33*>(0x928240, self); }
inline s32 EntityIdTable_Allocate(Word self, Word a1, Word a2) { return call<s32>(0x9517C0, self, {a1, a2}); }
}
}
