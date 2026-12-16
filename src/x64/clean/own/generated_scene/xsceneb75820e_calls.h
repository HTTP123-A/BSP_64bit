// xsceneb75820e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneb75820e_types.h"

namespace game::xsceneb75820e {
constexpr u32 kTable_AnimationRegistry = 0xD62EF4;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kText_c3dNodeAnimator = 0xD62E50;   // "c3dNodeAnimator"
constexpr u32 kText_cOptimized3dNodeAnimator = 0xD62E94;   // "cOptimized3dNodeAnimator"
inline u8& g_10900C5 = global<u8>(0x10900C5);
inline u8& g_10900C7 = global<u8>(0x10900C7);
inline s32& g_10900E0 = global<s32>(0x10900E0);
inline Ref<TypeId>& g_10900E4 = global<Ref<TypeId>>(0x10900E4);
inline s32& g_10900E8 = global<s32>(0x10900E8);
inline Ref<TypeId>& g_109DB84 = global<Ref<TypeId>>(0x109DB84);
namespace exe {
inline char* STL_AnimationNameTree_AllocateHead() { return call<char*>(0xB77710, 0); }
inline s32 PostprocessItemPointers_Copy(Word self, Word ebx_, Word a1) { return callWith<s32>(0xB77790, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 STL_AnimationNameTree_Find(Word self, Word a1, Word a2) { return call<s32>(0xB78310, self, {a1, a2}); }
inline s32 PostprocessNodeTracks_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B78A90, 0xB78A90, self, {a1}); }
inline s32 STL_AnimationNameTree_InsertUniquePair(Word self, Word a1, Word a2) { return call<s32>(0xB795F0, self, {a1, a2}); }
inline s32 function_B798C0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xB798C0, self, {a1, a2, a3, a4, a5}); }
inline s32 ResourceDumpEntries_Reserve(Word self, Word a1) { return call<s32>(0xB7D6A0, self, {a1}); }
inline s32 ResourceNameTree_ConstructNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xB7F220, self, {a1, a2, a3, a4, a5}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 TypeInfo_InitializeRoot(Word self) { return callVia<s32>(k3_00BEA780, 0xBEA780, self); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, 0x6FAC20, self); }
inline s32 FloatArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00818030, 0x818030, self, {a1}); }
}
}
