#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "had7fe0_types.h"

namespace game::had7fe0 {
constexpr u32 kText_Effects_Foliage = game::exe::var::text::Effects_Foliage;   // "Effects\Foliage\"
constexpr u32 kText_ats = game::exe::var::text::ats;   // ".ats"
constexpr u32 kText_normal_ats = game::exe::var::text::normal_ats;   // "normal.ats"
constexpr u32 kText_normal_dds = game::exe::var::text::normal_dds;   // "normal.dds"
namespace exe {
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline void NativeString_Assign(Word self, Word a1) { callVia<u32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, game::exe::fn::menu::equalNames, self, {a1}); }
inline String* NativeString_ConstructPrefixedHeader(Word result, Word prefix, Word text) { return callRegistersVia<String*>(k3_0043C130, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, result, prefix, {text}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
}
}
