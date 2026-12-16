// xai700840e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai700840e_types.h"

namespace game::xai700840e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_DummyTarget = 0xCFCFFC;   // table of functions
constexpr u32 kTable_DummyTarget_ = 0xCFCFF4;   // table of functions
constexpr u32 kTable_DummyTarget__ = 0xCFCFF0;   // table of functions
constexpr u32 kTable_DummyTarget___ = 0xCFCFE8;   // table of functions
constexpr u32 kTable_DummyTarget____ = 0xCFCFA8;   // table of functions
constexpr u32 kTable_DummyTarget_____ = 0xCFCF90;   // table of functions
constexpr u32 kTable_LuaReader = 0xCE44FC;   // table of functions
constexpr u32 kTable_WarningManager = 0xCE37FC;   // table of functions
constexpr u32 kText_DummyObjectID = 0xCFC840;   // "DummyObjectID"
constexpr u32 kText_HitOnTheFly = 0xCFD208;   // "HitOnTheFly"
constexpr u32 kText_OwnerPlayer = 0xCF882C;   // "OwnerPlayer"
constexpr u32 kText_Party = 0xCE5804;   // "Party"
constexpr u32 kText_Race = 0xCE8EE0;   // "Race"
constexpr u32 kText_Vel3D = 0xCFC85C;   // "Vel3D"
constexpr u32 kText_dummyTargetVehicle = 0xCFCF7C;   // "_dummyTargetVehicle"
constexpr u32 kText_openState = 0xCFCF70;   // "openState"
constexpr u32 kText_velocity = 0xCFCF64;   // "velocity"
inline Ref<Object_17>& g_E188A8 = global<Ref<Object_17>>(0xE188A8);
inline float& g_F8758C = global<float>(0xF8758C);
inline float& g_F87590 = global<float>(0xF87590);
inline float& g_F87594 = global<float>(0xF87594);
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline s32 LuaObject_SetBoolean(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B673A0, 0xB673A0, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBD6830, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_ReadFieldOrDefault(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xBD68D0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline DummyTargetVehicle* operator_new(Word a1) { return call<DummyTargetVehicle*>(0xBF55BE, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 LuaObjectVector_Tidy(Word self) { return call<s32>(0x441210, self); }
inline s32 LuaReader_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4425C0, self, {a1, a2, a3, a4, a5}); }
inline Object_14* MissionEntityLock_Get(Word self) { return call<Object_14*>(0x4C1570, self); }
inline s32 SceneUnit_PlaceOrDefer(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004F04C0, 0x4F04C0, self, edx_, {a1, a2}); }
inline s32 BombProjectile_TickAdvance(Word self, Word a1) { return callVia<s32>(k3_006E1300, 0x6E1300, self, {a1}); }
inline s32 Dummy2D_Construct(Word self, Word a1) { return call<s32>(0x6FF3F0, self, {a1}); }
inline SceneUnit* DummyTargetVehicle_Construct(Word self, Word a1) { return callVia<SceneUnit*>(k3_00700590, 0x700590, self, {a1}); }
inline s32 ObserverMember_SetTarget(Word self, Word a1) { return call<s32>(0x700940, self, {a1}); }
inline SceneUnit* DummyTargetVehicle_Create(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<SceneUnit*>(k3_00701170, 0x701170, self, {a1, a2, a3, a4, a5}); }
inline s32 ReconDetection_ForceLevel(Word self, Word a1) { return callVia<s32>(k3_00805CF0, 0x805CF0, self, {a1}); }
inline s32 UnitWake_HandoffPoseAndTrail(Word self, Word a1) { return call<s32>(0x815E20, self, {a1}); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return call<s32>(0x85DAD0, self); }
inline Ref<Object_18>* PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Ref<Object_18>*>(0x868420, self, edx_, {a1, a2, a3, a4}); }
inline Object_28* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_28*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 ScenePropertyBag_AddIntProperty(Word self, Word a1, Word a2) { return call<s32>(0x8F3710, self, {a1, a2}); }
inline s32 ScenePropertyBag_AddVector3PropertyXYZ(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x8F37E0, self, {a1, a2, a3, a4}); }
inline s32 ScenePropertyBag_Construct(Word self, Word a1) { return callVia<s32>(k3_008F41A0, 0x8F41A0, self, {a1}); }
inline s32 ScenePropertyBag_DestroyOwnedRecords(Word self) { return callVia<s32>(k3_008F5410, 0x8F5410, self); }
inline s32 ScenePropertyBagRef_Construct(Word self, Word a1) { return callVia<s32>(k3_00922E20, 0x922E20, self, {a1}); }
inline s32 EntityAncestor(Word self, Word a1) { return callVia<s32>(k3_00923810, 0x923810, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
inline LuaObject* MissionEntity_LuaSelfObject(Word self, Word a1) { return call<LuaObject*>(0x927B40, self, {a1}); }
inline s32 Unit_SetVehicleClass(Word self, Word a1) { return callVia<s32>(k3_009553D0, 0x9553D0, self, {a1}); }
inline s32 Unit_ReadCommonLuaProperties(Word self) { return call<s32>(0x95E5B0, self); }
}
}
