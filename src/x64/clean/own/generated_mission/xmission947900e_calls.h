// xmission947900e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission947900e_types.h"

namespace game::xmission947900e {
constexpr u32 kTable_SessionMessage66 = game::exe::var::rdata::rdata_D03740;   // table of functions
constexpr u32 kText_supportmanager = game::exe::var::text::supportmanager;   // "[supportmanager]"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_8>& g_E198C4 = global<Ref<Object_8>>(game::exe::var::view);
namespace exe {
inline s32 AiGroup_CreateFromScript(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A16EF0, game::exe::fn::script::BSP_AiGroup_CreateFromScript, self, edx_); }
inline s32 SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline PlaneSquadronTickableEntity* operator_new(Word a1) { return call<PlaneSquadronTickableEntity*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline u32 function_415450(Word self) { return callVia<u32>(k3_00415450, game::exe::fn::shared::fn_415450, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 VehicleClassPartyRows_Resize(Word self, Word a1) { return callVia<s32>(k3_004359E0, game::exe::fn::other::BSP_VehicleClassPartyRows_Resize, self, {a1}); }
inline Object_38* VehicleClassRegistry_GetSingleton(Word self) { return callVia<Object_38*>(k3_00437F50, game::exe::fn::mission::unitClasses, self); }
inline s32 STL_CheckedDwordVector_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_00492210, game::exe::fn::other::STL_CheckedDwordVector_Resize_00492210, self, {a1, a2}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline s32 SceneUnit_DeferHierarchyToProperties(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_004F03C0, game::exe::fn::models::BSP_SceneUnit_DeferHierarchyToProperties, self, edx_, {a1}); }
inline s32 function_647A10(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00647A10, game::exe::fn::other::fn_647A10, self, {a1, a2, a3, a4}); }
inline s32 SpawnRequest_OrderMembers(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0065D070, game::exe::fn::other::BSP_SpawnRequest_OrderMembers, self, {a1, a2, a3, a4}); }
inline s32 IntStringIntRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00660540, game::exe::fn::other::BSP_IntStringIntRecord_CopyConstruct_00660540, self, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, game::exe::fn::script::BSP_LuaVariantVector_Resize, self, {a1}); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_006EDF00, game::exe::fn::luaVariantVector::pushBack, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Entity_RequestJoinFormation(Word self, Word a1) { return callVia<s32>(k3_0077C8D0, game::exe::fn::entity::requestJoinFormation, self, {a1}); }
inline PlaneSquadronTickableEntity* PlaneSquadronTickableEntity_Construct(Word self, Word a1) { return callVia<PlaneSquadronTickableEntity*>(k3_007F2C60, game::exe::fn::planes::makeSquadron, self, {a1}); }
inline s32 variant_construct_entity(Word self, Word a1) { return callVia<s32>(k3_00884A90, game::exe::fn::other::variant_construct_entity_00884a90, self, {a1}); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, game::exe::fn::other::variant_destruct_00884af0, self); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00887E50, game::exe::fn::menu::callLua, self, {a1, a2, a3, a4, a5}); }
inline s32 ScenePropertyBagRef_Construct(Word self, Word a1) { return callVia<s32>(k3_00922E20, game::exe::fn::bag::keep, self, {a1}); }
inline s32 SEntity_InitAll(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::sEntity::initAll, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline u32 function_941350(Word self) { return callVia<u32>(k3_00941350, game::exe::fn::other::fn_941350, self); }
inline u32 function_9413B0(Word self) { return callVia<u32>(k3_009413B0, game::exe::fn::AI::fn_9413B0, self); }
inline s32 function_9416B0(Word self) { return callVia<s32>(k3_009416B0, game::exe::fn::mission::fn_9416B0, self); }
inline Object_37* SpawnList_LinkNode(Word a1, Word a2, Word a3) { return callVia<Object_37*>(k3_00943C00, game::exe::fn::other::BSP_SpawnList_LinkNode, 0, {a1, a2, a3}); }
inline s32 function_9442A0(Word self) { return callVia<s32>(k3_009442A0, game::exe::fn::script::fn_9442A0, self); }
inline s32 record_fill(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00945CF0, game::exe::fn::other::record_fill_00945cf0, 0, {a1, a2, a3}); }
inline s32 record_uninit_copy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00946480, game::exe::fn::app::record_uninit_copy_00946480, self, edx_, {a1, a2, a3, a4}); }
inline s32 record_uninit_copy_9466A0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_009466A0, game::exe::fn::app::record_uninit_copy_009466a0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_946A80() { return callVia<s32>(k3_00946A80, game::exe::fn::mission::fn_946A80, 0); }
inline s32 function_946AF0(Word self, Word a1) { return callVia<s32>(k3_00946AF0, game::exe::fn::other::fn_946AF0, self, {a1}); }
inline s32 function_946C00(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00946C00, game::exe::fn::mission::fn_946C00, 0, {a1, a2, a3}); }
inline s32 record_uninit_fill_n(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00946C80, game::exe::fn::app::record_uninit_fill_n_00946c80, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_946D70(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00946D70, game::exe::fn::mission::fn_946D70, self, edx_, {a1, a2}); }
inline s32 function_947810(Word self, Word a1) { return callVia<s32>(k3_00947810, game::exe::fn::mission::fn_947810, self, {a1}); }
inline s32 function_947900(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00947900, game::exe::fn::mission::fn_947900, self, {a1, a2, a3}); }
inline s32 SpawnRequest_RunCompletion(Word self) { return callVia<s32>(k3_00947A30, game::exe::fn::other::BSP_SpawnRequest_RunCompletion, self); }
inline s32 function_948080(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00948080, game::exe::fn::other::fn_948080, self, {a1, a2, a3}); }
inline s32 SpawnRequest_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14) { return callVia<s32>(k3_00948CC0, game::exe::fn::other::BSP_SpawnRequest_Construct, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14}); }
inline s32 VehicleClass_GetRegistryId(Word self) { return callVia<s32>(k3_0095B9C0, game::exe::fn::other::BSP_VehicleClass_GetRegistryId, self); }
}
}
