// xsceneb83be0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneb83be0e_types.h"

namespace game::xsceneb83be0e {
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_ResourceInterface = game::exe::var::rdata::rdata_D63208;   // table of functions
constexpr u32 kTable_SceneResource = game::exe::var::rdata::rdata_D63168;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kTable_out_of_range_std = game::exe::var::rdata::logicErrorVtable;   // table of functions
constexpr u32 kText_cNullSceneResource = game::exe::var::text::cNullSceneResource;   // "cNullSceneResource"
constexpr u32 kText_cSceneResource = game::exe::var::text::cSceneResource;   // "cSceneResource"
constexpr u32 kText_invalid_map_set_T_iterator = game::exe::var::text::invalid_map_set_T_iterator;   // "invalid map/set<T> iterator"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline u8& g_109020C = global<u8>(game::exe::var::data::data_109020C);
inline u8& g_109020D = global<u8>(game::exe::var::data::data_109020D);
inline s32& g_1090210 = global<s32>(game::exe::var::data::sceneResourceType);
inline Ref<TypeId>& g_1090214 = global<Ref<TypeId>>(game::exe::var::data::sceneResourceTypeHigh);
inline s32& g_1090218 = global<s32>(game::exe::var::data::data_1090218);
inline Ref<TypeId>& g_109DB84 = global<Ref<TypeId>>(game::exe::var::scene::rootTypeId);
namespace exe {
inline Object_9* AmbientLight_Construct(Word self) { return callVia<Object_9*>(k3_00B7C290, game::exe::fn::render::BSP_AmbientLight_Construct, self); }
inline s32 SceneRegistry_CountIteratorRange(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B820B0, game::exe::fn::other::BSP_SceneRegistry_CountIteratorRange, 0, {a1, a2, a3, a4, a5}); }
inline s32 SceneResource_SetAmbientLight(Word self, Word a1) { return callVia<s32>(k3_00B825D0, game::exe::fn::render::BSP_SceneResource_SetAmbientLight, self, {a1}); }
inline s32 SceneRegistry_EqualRange(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B82650, game::exe::fn::other::BSP_SceneRegistry_EqualRange, self, {a1, a2}); }
inline s32 SceneRegistry_AssignBucketBoundaries(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B83560, game::exe::fn::other::BSP_SceneRegistry_AssignBucketBoundaries, self, {a1, a2}); }
inline s32 SceneRegistry_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B83600, game::exe::fn::other::BSP_SceneRegistry_Construct, self, {a1, a2}); }
inline s32 SceneRegistry_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B83D90, game::exe::fn::other::BSP_SceneRegistry_EraseRange, self, {a1, a2, a3, a4, a5}); }
inline s32 ResourceInstanceTypeTree_RotateLeft(Word self, Word a1) { return callVia<s32>(k3_00B86D00, game::exe::fn::files::BSP_ResourceInstanceTypeTree_RotateLeft, self, {a1}); }
inline ResourceInstanceTypeTree* ResourceInstanceTypeTree_Maximum(Word self) { return callVia<ResourceInstanceTypeTree*>(k3_00B86DF0, game::exe::fn::files::BSP_ResourceInstanceTypeTree_Maximum, self); }
inline ResourceInstanceTypeTree* function_B86E10(Word self) { return callVia<ResourceInstanceTypeTree*>(k3_00B86E10, game::exe::fn::other::fn_B86E10, self); }
inline s32 STL_ResourceInstanceTypeTree_IteratorIncrement(Word self) { return callVia<s32>(k3_00B86ED0, game::exe::fn::files::STL_ResourceInstanceTypeTree_IteratorIncrement, self); }
inline s32 STL_ResourceInstanceTypeTree_RotateLeft(Word self, Word a1) { return callVia<s32>(k3_00B874D0, game::exe::fn::files::STL_ResourceInstanceTypeTree_RotateLeft, self, {a1}); }
inline s32 GroupPool_ReturnRawSlot(Word self, Word a1) { return callVia<s32>(k3_00B8ED40, game::exe::fn::groupPool::returnRawSlot, self, {a1}); }
inline s32 Group_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_Group_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Mit_PoolAllocator_404_32_Free(Word self, Word a1) { return callVia<s32>(k3_00B90020, game::exe::fn::mit::poolAllocator40432Free, self, {a1}); }
inline s32 Mit_PoolAllocator_400_32_Free(Word self, Word a1) { return callVia<s32>(k3_00B90150, game::exe::fn::mit::poolAllocator40032Free, self, {a1}); }
inline s32 BoneModel_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::models::BSP_BoneModel_Destruct, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 SkinModel_Destruct(Word self) { return callVia<s32>(k3_00B91650, game::exe::fn::models::BSP_SkinModel_Destruct, self); }
inline s32 TypeInfo_InitializeRoot(Word self) { return callVia<s32>(k3_00BEA780, game::exe::fn::scene::rootType, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline ResourceInstanceTypeTree* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<ResourceInstanceTypeTree*>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline Object_12* TypeId_GetCounterSingleton(Word self) { return callVia<Object_12*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
