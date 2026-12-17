// xsceneb75820e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneb75820e_types.h"

namespace game::xsceneb75820e {
constexpr u32 kTable_AnimationRegistry = game::exe::var::rdata::rdata_D62EF4;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kText_c3dNodeAnimator = game::exe::var::text::c3dNodeAnimator;   // "c3dNodeAnimator"
constexpr u32 kText_cOptimized3dNodeAnimator = game::exe::var::text::cOptimized3dNodeAnimator;   // "cOptimized3dNodeAnimator"
inline u8& g_10900C5 = global<u8>(game::exe::var::data::data_10900C5);
inline u8& g_10900C7 = global<u8>(game::exe::var::data::data_10900C7);
inline s32& g_10900E0 = global<s32>(game::exe::var::data::data_10900E0);
inline Ref<TypeId>& g_10900E4 = global<Ref<TypeId>>(game::exe::var::data::data_10900E4);
inline s32& g_10900E8 = global<s32>(game::exe::var::data::data_10900E8);
inline Ref<TypeId>& g_109DB84 = global<Ref<TypeId>>(game::exe::var::scene::rootTypeId);
namespace exe {
inline char* STL_AnimationNameTree_AllocateHead() { return callVia<char*>(k3_00B77710, game::exe::fn::models::STL_AnimationNameTree_AllocateHead, 0); }
inline s32 PostprocessItemPointers_Copy(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_PostprocessItemPointers_Copy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 STL_AnimationNameTree_Find(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B78310, game::exe::fn::models::STL_AnimationNameTree_Find, self, {a1, a2}); }
inline s32 PostprocessNodeTracks_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B78A90, game::exe::fn::other::BSP_PostprocessNodeTracks_Reserve, self, {a1}); }
inline s32 STL_AnimationNameTree_InsertUniquePair(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B795F0, game::exe::fn::models::STL_AnimationNameTree_InsertUniquePair, self, {a1, a2}); }
inline s32 function_B798C0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B798C0, game::exe::fn::animationMap::f, self, {a1, a2, a3, a4, a5}); }
inline s32 ResourceDumpEntries_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B7D6A0, game::exe::fn::files::BSP_ResourceDumpEntries_Reserve, self, {a1}); }
inline s32 ResourceNameTree_ConstructNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B7F220, game::exe::fn::files::BSP_ResourceNameTree_ConstructNode, self, {a1, a2, a3, a4, a5}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 TypeInfo_InitializeRoot(Word self) { return callVia<s32>(k3_00BEA780, game::exe::fn::scene::rootType, self); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
inline s32 FloatArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00818030, game::exe::fn::floatArray::resize, self, {a1}); }
}
}
