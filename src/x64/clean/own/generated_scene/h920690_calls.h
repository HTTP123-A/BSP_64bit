#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h920690_types.h"

namespace game::h920690 {
constexpr u32 kText_IJN = 0xD18780;   // "IJN"
constexpr u32 kText_USN = 0xCF1468;   // "USN"
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline s32 NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<s32>(0x4263B0, self, {a1, a2}); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x469840, self, {a1, a2, a3}); }
inline u8 NativeString_HasPrefixAt(Word self, Word a1, Word a2) { return callVia<u8>(k3_00553C80, 0x553C80, self, {a1, a2}); }
inline Object_5* STL_MissionScoreMap_Index(Word self, Word a1) { return callVia<Object_5*>(k3_00594A70, 0x594A70, self, {a1}); }
}
}
