#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h879ad0_types.h"

namespace game::h879ad0 {
constexpr u32 kText_emberke = game::exe::var::text::emberke;   // "emberke"
constexpr u32 kText_explosion = game::exe::var::text::explosion;   // "explosion"
constexpr u32 kText_fakeexplosion = game::exe::var::text::fakeexplosion;   // "fakeexplosion"
inline s32& g_E08138 = global<s32>(game::exe::var::data::meshCategoryWords);
inline s32* const table_E08138 = &global<s32>(game::exe::var::data::meshCategoryWords);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, game::exe::fn::cString::compareInsensitive, self, edx_); }
inline u32 STL_UnsignedByteSequence_Compare(Word a1, Word a2, Word a3) { return callVia<u32>(k3_004B3FC0, game::exe::fn::other::STL_UnsignedByteSequence_Compare_004b3fc0, 0, {a1, a2, a3}); }
inline Object_7* GameResource_LookupNamedPointGroup(Word self, Word a1, Word a2) { return callVia<Object_7*>(k3_00718870, game::exe::fn::files::BSP_GameResource_LookupNamedPointGroup, self, {a1, a2}); }
inline s32 PointsArray_ReserveCapacity(Word self, Word a1) { return callVia<s32>(k3_0074D190, game::exe::fn::other::BSP_PointsArray_ReserveCapacity, self, {a1}); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return callVia<s32>(k3_0085DC80, game::exe::fn::math::makeSquare, self); }
inline Object_14* DamageableClass_FindFirstEffectRow(Word self, Word a1, Word a2) { return callVia<Object_14*>(k3_00876DA0, game::exe::fn::other::BSP_DamageableClass_FindFirstEffectRow, self, {a1, a2}); }
inline s32 STL_DamageableFrameTree_Advance(Word self) { return callVia<s32>(k3_008772B0, game::exe::fn::app::STL_DamageableFrameTree_Advance_008772b0, self); }
inline Object_12* PointGroup_CopyCategoryString(Word self, Word a1) { return callVia<Object_12*>(k3_00879A70, game::exe::fn::other::BSP_PointGroup_CopyCategoryString, self, {a1}); }
}
}
