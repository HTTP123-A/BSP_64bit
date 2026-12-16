// xsceneb83be0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneb83be0e_types.h"

namespace game::xsceneb83be0e {
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_ResourceInterface = 0xD63208;   // table of functions
constexpr u32 kTable_SceneResource = 0xD63168;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kTable_out_of_range_std = 0xD6926C;   // table of functions
constexpr u32 kText_cNullSceneResource = 0xD631F4;   // "cNullSceneResource"
constexpr u32 kText_cSceneResource = 0xD631E4;   // "cSceneResource"
constexpr u32 kText_invalid_map_set_T_iterator = 0xCE44E0;   // "invalid map/set<T> iterator"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline u8& g_109020C = global<u8>(0x109020C);
inline u8& g_109020D = global<u8>(0x109020D);
inline s32& g_1090210 = global<s32>(0x1090210);
inline Ref<TypeId>& g_1090214 = global<Ref<TypeId>>(0x1090214);
inline s32& g_1090218 = global<s32>(0x1090218);
inline Ref<TypeId>& g_109DB84 = global<Ref<TypeId>>(0x109DB84);
namespace exe {
inline Object_9* AmbientLight_Construct(Word self) { return callVia<Object_9*>(k3_00B7C290, 0xB7C290, self); }
inline s32 SceneRegistry_CountIteratorRange(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xB820B0, 0, {a1, a2, a3, a4, a5}); }
inline s32 SceneResource_SetAmbientLight(Word self, Word a1) { return callVia<s32>(k3_00B825D0, 0xB825D0, self, {a1}); }
inline s32 SceneRegistry_EqualRange(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B82650, 0xB82650, self, {a1, a2}); }
inline s32 SceneRegistry_AssignBucketBoundaries(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B83560, 0xB83560, self, {a1, a2}); }
inline s32 SceneRegistry_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B83600, 0xB83600, self, {a1, a2}); }
inline s32 SceneRegistry_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B83D90, 0xB83D90, self, {a1, a2, a3, a4, a5}); }
inline s32 ResourceInstanceTypeTree_RotateLeft(Word self, Word a1) { return call<s32>(0xB86D00, self, {a1}); }
inline ResourceInstanceTypeTree* ResourceInstanceTypeTree_Maximum(Word self) { return call<ResourceInstanceTypeTree*>(0xB86DF0, self); }
inline ResourceInstanceTypeTree* function_B86E10(Word self) { return call<ResourceInstanceTypeTree*>(0xB86E10, self); }
inline s32 STL_ResourceInstanceTypeTree_IteratorIncrement(Word self) { return call<s32>(0xB86ED0, self); }
inline s32 STL_ResourceInstanceTypeTree_RotateLeft(Word self, Word a1) { return call<s32>(0xB874D0, self, {a1}); }
inline s32 GroupPool_ReturnRawSlot(Word self, Word a1) { return call<s32>(0xB8ED40, self, {a1}); }
inline s32 Group_Destroy(Word self, Word ebx_) { return callWith<s32>(0xB8F680, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Mit_PoolAllocator_404_32_Free(Word self, Word a1) { return call<s32>(0xB90020, self, {a1}); }
inline s32 Mit_PoolAllocator_400_32_Free(Word self, Word a1) { return call<s32>(0xB90150, self, {a1}); }
inline s32 BoneModel_Destruct(Word self, Word ebx_) { return callWith<s32>(0xB91280, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 SkinModel_Destruct(Word self) { return call<s32>(0xB91650, self); }
inline s32 TypeInfo_InitializeRoot(Word self) { return callVia<s32>(k3_00BEA780, 0xBEA780, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline ResourceInstanceTypeTree* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<ResourceInstanceTypeTree*>(k3_00411700, 0x411700, self, {a1}); }
inline Object_12* TypeId_GetCounterSingleton(Word self) { return callVia<Object_12*>(k3_006FAC20, 0x6FAC20, self); }
}
}
