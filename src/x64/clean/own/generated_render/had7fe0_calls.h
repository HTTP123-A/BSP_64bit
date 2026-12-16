#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "had7fe0_types.h"

namespace game::had7fe0 {
constexpr u32 kText_Effects_Foliage = 0xCFEF10;   // "Effects\Foliage\"
constexpr u32 kText_ats = 0xD5D23C;   // ".ats"
constexpr u32 kText_normal_ats = 0xD5D230;   // "normal.ats"
constexpr u32 kText_normal_dds = 0xD5D244;   // "normal.dds"
namespace exe {
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline void NativeString_Assign(Word self, Word a1) { callVia<u32>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, 0x435C40, self, {a1}); }
inline String* NativeString_ConstructPrefixedHeader(Word result, Word prefix, Word text) { return callRegisters<String*>(0x43C130, result, prefix, {text}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
}
}
