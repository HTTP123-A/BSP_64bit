// xai700840e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai700840e_types.h"

namespace game::xai700840e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_DummyTarget = game::exe::var::rdata::rdata_CFCFFC;   // table of functions
constexpr u32 kTable_DummyTarget_ = game::exe::var::rdata::rdata_CFCFF4;   // table of functions
constexpr u32 kTable_DummyTarget__ = game::exe::var::rdata::rdata_CFCFF0;   // table of functions
constexpr u32 kTable_DummyTarget___ = game::exe::var::rdata::rdata_CFCFE8;   // table of functions
constexpr u32 kTable_DummyTarget____ = game::exe::var::rdata::rdata_CFCFA8;   // table of functions
constexpr u32 kTable_DummyTarget_____ = game::exe::var::rdata::rdata_CFCF90;   // table of functions
constexpr u32 kTable_LuaReader = game::exe::vtable::LuaReader;   // table of functions
constexpr u32 kTable_WarningManager = game::exe::var::rdata::rdata_CE37FC;   // table of functions
constexpr u32 kText_DummyObjectID = game::exe::var::text::DummyObjectID;   // "DummyObjectID"
constexpr u32 kText_HitOnTheFly = game::exe::var::text::HitOnTheFly;   // "HitOnTheFly"
constexpr u32 kText_OwnerPlayer = game::exe::var::planes::nameOwnerPlayer;   // "OwnerPlayer"
constexpr u32 kText_Party = game::exe::var::planes::nameParty;   // "Party"
constexpr u32 kText_Race = game::exe::var::planes::nameRace;   // "Race"
constexpr u32 kText_Vel3D = game::exe::var::text::Vel3D;   // "Vel3D"
constexpr u32 kText_dummyTargetVehicle = game::exe::var::text::dummyTargetVehicle;   // "_dummyTargetVehicle"
constexpr u32 kText_openState = game::exe::var::text::openState;   // "openState"
constexpr u32 kText_velocity = game::exe::var::text::velocity;   // "velocity"
inline Ref<Object_17>& g_E188A8 = global<Ref<Object_17>>(game::exe::var::theGame);
inline float& g_F8758C = global<float>(game::exe::var::data::data_F8758C);
inline float& g_F87590 = global<float>(game::exe::var::data::data_F87590);
inline float& g_F87594 = global<float>(game::exe::var::data::data_F87594);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 LuaObject_SetBoolean(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B673A0, game::exe::fn::lua::setBool, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BD6830, game::exe::fn::saved::readField, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_ReadFieldOrDefault(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00BD68D0, game::exe::fn::script::BSP_LuaReader_ReadFieldOrDefault, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline DummyTargetVehicle* operator_new(Word a1) { return call<DummyTargetVehicle*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 LuaObjectVector_Tidy(Word self) { return callVia<s32>(k3_00441210, game::exe::fn::script::BSP_LuaObjectVector_Tidy, self); }
inline s32 LuaReader_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004425C0, game::exe::fn::script::BSP_LuaReader_Construct, self, {a1, a2, a3, a4, a5}); }
inline Object_14* MissionEntityLock_Get(Word self) { return callVia<Object_14*>(k3_004C1570, game::exe::fn::unitLife::unitsLock, self); }
inline s32 SceneUnit_PlaceOrDefer(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004F04C0, game::exe::fn::other::BSP_SceneUnit_PlaceOrDefer, self, edx_, {a1, a2}); }
inline s32 BombProjectile_TickAdvance(Word self, Word a1) { return callVia<s32>(k3_006E1300, game::exe::fn::bomb::step, self, {a1}); }
inline s32 Dummy2D_Construct(Word self, Word a1) { return callVia<s32>(k3_006FF3F0, game::exe::fn::other::BSP_Dummy2D_Construct, self, {a1}); }
inline SceneUnit* DummyTargetVehicle_Construct(Word self, Word a1) { return callVia<SceneUnit*>(k3_00700590, game::exe::fn::ai::BSP_DummyTargetVehicle_Construct, self, {a1}); }
inline s32 ObserverMember_SetTarget(Word self, Word a1) { return callVia<s32>(k3_00700940, game::exe::fn::ai::BSP_ObserverMember_SetTarget_00700940, self, {a1}); }
inline SceneUnit* DummyTargetVehicle_Create(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<SceneUnit*>(k3_00701170, game::exe::fn::ai::BSP_DummyTargetVehicle_Create, self, {a1, a2, a3, a4, a5}); }
inline s32 ReconDetection_ForceLevel(Word self, Word a1) { return callVia<s32>(k3_00805CF0, game::exe::fn::other::BSP_ReconDetection_ForceLevel, self, {a1}); }
inline s32 UnitWake_HandoffPoseAndTrail(Word self, Word a1) { return callVia<s32>(k3_00815E20, game::exe::fn::ocean::BSP_UnitWake_HandoffPoseAndTrail, self, {a1}); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return callVia<s32>(k3_0085DAD0, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ, self); }
inline Ref<Object_18>* PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Ref<Object_18>*>(k3_00868420, game::exe::fn::effect::startAtMatrix, self, edx_, {a1, a2, a3, a4}); }
inline Object_28* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_28*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 ScenePropertyBag_AddIntProperty(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F3710, game::exe::fn::bag::addInt, self, {a1, a2}); }
inline s32 ScenePropertyBag_AddVector3PropertyXYZ(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_008F37E0, game::exe::fn::bag::addVector, self, {a1, a2, a3, a4}); }
inline s32 ScenePropertyBag_Construct(Word self, Word a1) { return callVia<s32>(k3_008F41A0, game::exe::fn::bag::make, self, {a1}); }
inline s32 ScenePropertyBag_DestroyOwnedRecords(Word self) { return callVia<s32>(k3_008F5410, game::exe::fn::bag::end, self); }
inline s32 ScenePropertyBagRef_Construct(Word self, Word a1) { return callVia<s32>(k3_00922E20, game::exe::fn::bag::keep, self, {a1}); }
inline s32 EntityAncestor(Word self, Word a1) { return callVia<s32>(k3_00923810, game::exe::fn::entity::ancestor, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
inline LuaObject* MissionEntity_LuaSelfObject(Word self, Word a1) { return callVia<LuaObject*>(k3_00927B40, game::exe::fn::scriptArgs::thisTableOf, self, {a1}); }
inline s32 Unit_SetVehicleClass(Word self, Word a1) { return callVia<s32>(k3_009553D0, game::exe::fn::unit::setVehicleClass, self, {a1}); }
inline s32 Unit_ReadCommonLuaProperties(Word self) { return callVia<s32>(k3_0095E5B0, game::exe::fn::planes::readUnitProperties, self); }
}
}
