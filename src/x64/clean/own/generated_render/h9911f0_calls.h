#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9911f0_types.h"

namespace game::h9911f0 {
constexpr u32 kText_bad_cast = 0xD1D500;   // "bad cast"
inline Ref<Facet>& g_F8A2EC = global<Ref<Facet>>(0xF8A2EC);
inline u32& g_109DCBC = global<u32>(0x109DCBC);
inline u32& g_109DCB8 = global<u32>(0x109DCB8);
namespace exe {
inline void function_98D9C0(Word self) { callVia<u32>(k3_0098D9C0, 0x98D9C0, self); }
inline s32 std_ctype_char_Getcat(Word a1) { return callVia<s32>(k3_00990F90, 0x990F90, 0, {a1}); }
inline void function_BF5993(Word self, Word a1) { call(0xBF5993, self, {a1}); }
inline void function_BF59B4(Word self) { call(0xBF59B4, self); }
inline FacetTable* function_BF5ACC() { return call<FacetTable*>(0xBF5ACC, 0); }
inline void function_BF5BC4(Word a1) { call(0xBF5BC4, 0, {a1}); }
inline void function_BF6477(Word self, Word a1) { call(0xBF6477, self, {a1}); }
inline void throwException(Word a1, Word a2) { call(0xBF6885, 0, {a1, a2}); }
}
}
