// xscene7b1800e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene7b1800e_types.h"

namespace game::xscene7b1800e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_EntityPathSource = game::exe::var::rdata::rdata_D05318;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_Point3PtrArray = game::exe::var::rdata::rdata_D053A4;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_forward = game::exe::var::text::forward;   // "forward"
constexpr u32 kText_index = game::exe::var::text::index_D05390;   // "index"
constexpr u32 kText_mode = game::exe::var::text::mode;   // "mode"
constexpr u32 kText_pathIntf = game::exe::var::text::pathIntf;   // "pathIntf"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_15>& g_E188A8 = global<Ref<Object_15>>(game::exe::var::theGame);
namespace exe {
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 STL_CheckedVector12_Size(Word self) { return callVia<s32>(k3_00415290, game::exe::fn::other::STL_CheckedVector12_Size_00415290, self); }
inline s32 function_71F3E0(Word self, Word a1) { return callVia<s32>(k3_0071F3E0, game::exe::fn::scene::fn_71F3E0, self, {a1}); }
inline s32 EntityCommand_PathCursorStart(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_007B1C50, game::exe::fn::other::BSP_EntityCommand_PathCursorStart, self, {a1, a2, a3, a4, a5}); }
}
}
