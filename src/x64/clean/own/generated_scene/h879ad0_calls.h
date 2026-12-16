#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h879ad0_types.h"

namespace game::h879ad0 {
constexpr u32 kText_emberke = 0xD0DF20;   // "emberke"
constexpr u32 kText_explosion = 0xD05A18;   // "explosion"
constexpr u32 kText_fakeexplosion = 0xD0DF10;   // "fakeexplosion"
inline s32& g_E08138 = global<s32>(0xE08138);
inline s32* const table_E08138 = &global<s32>(0xE08138);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, 0x438E10, self, edx_); }
inline u32 STL_UnsignedByteSequence_Compare(Word a1, Word a2, Word a3) { return call<u32>(0x4B3FC0, 0, {a1, a2, a3}); }
inline Object_7* GameResource_LookupNamedPointGroup(Word self, Word a1, Word a2) { return callVia<Object_7*>(k3_00718870, 0x718870, self, {a1, a2}); }
inline s32 PointsArray_ReserveCapacity(Word self, Word a1) { return callVia<s32>(k3_0074D190, 0x74D190, self, {a1}); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return call<s32>(0x85DC80, self); }
inline Object_14* DamageableClass_FindFirstEffectRow(Word self, Word a1, Word a2) { return call<Object_14*>(0x876DA0, self, {a1, a2}); }
inline s32 STL_DamageableFrameTree_Advance(Word self) { return call<s32>(0x8772B0, self); }
inline Object_12* PointGroup_CopyCategoryString(Word self, Word a1) { return callVia<Object_12*>(k3_00879A70, 0x879A70, self, {a1}); }
}
}
