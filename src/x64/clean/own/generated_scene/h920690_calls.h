#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h920690_types.h"

namespace game::h920690 {
constexpr u32 kText_IJN = game::exe::var::text::IJN;   // "IJN"
constexpr u32 kText_USN = game::exe::var::text::USN;   // "USN"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline u8 NativeString_HasPrefixAt(Word self, Word a1, Word a2) { return callVia<u8>(k3_00553C80, game::exe::fn::other::BSP_NativeString_HasPrefixAt, self, {a1, a2}); }
inline Object_5* STL_MissionScoreMap_Index(Word self, Word a1) { return callVia<Object_5*>(k3_00594A70, game::exe::fn::script::STL_MissionScoreMap_Index_00594a70, self, {a1}); }
}
}
