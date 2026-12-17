// xscenead5730e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenead5730e_types.h"

namespace game::xscenead5730e {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline u8& g_F8C20C = global<u8>(game::exe::var::data::data_F8C20C);
namespace exe {
inline s32 PointerArray_SetCapacity(Word self, Word a1) { return callVia<s32>(k3_00AD62A0, game::exe::fn::other::BSP_PointerArray_SetCapacity_00ad62a0, self, {a1}); }
inline s32 FoliageTypeRecord_Destroy(Word self) { return callVia<s32>(k3_00AD77E0, game::exe::fn::ocean::BSP_FoliageTypeRecord_Destroy, self); }
inline s32 STL_TreeGroupVector_InsertAt(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00AD8A90, game::exe::fn::other::STL_TreeGroupVector_InsertAt, self, {a1, a2, a3, a4}); }
inline s32 TerrainRenderObject_SetFlag40(Word self, Word a1) { return callVia<s32>(k3_00AE0710, game::exe::fn::render::BSP_TerrainRenderObject_SetFlag40, self, {a1}); }
inline s32 TerrainRenderObject_SetFlag38(Word self, Word a1) { return callVia<s32>(k3_00AE2C80, game::exe::fn::render::BSP_TerrainRenderObject_SetFlag38, self, {a1}); }
inline TreeGroupInstance* TreeGroupInstance_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<TreeGroupInstance*>(k3_00AE5070, game::exe::fn::other::BSP_TreeGroupInstance_Construct, self, {a1, a2, a3, a4}); }
inline Object_8* TreeGroupType_Construct(Word self, Word a1) { return callVia<Object_8*>(k3_00AE5160, game::exe::fn::other::BSP_TreeGroupType_Construct, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
}
}
