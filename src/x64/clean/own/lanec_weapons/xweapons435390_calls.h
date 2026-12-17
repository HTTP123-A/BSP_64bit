// xweapons435390_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons435390_types.h"

namespace game::xweapons435390 {
constexpr u32 kTable_DialogCommandHidePanel = game::exe::var::rdata::rdata_CE4940;   // table of functions
constexpr u32 kTable_PlayerProfile = game::exe::var::rdata::rdata_CE3784;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kTable_logic_error_std = game::exe::var::rdata::rdata_D69248;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 AllocatorExceptionBase_Cleanup(Word self) { return callVia<s32>(k3_00BF6454, game::exe::fn::other::BSP_AllocatorExceptionBase_Cleanup, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 function_446080(Word self) { return callVia<s32>(k3_00446080, game::exe::fn::physics::fn_446080, self); }
inline s32 STL_Pod32Range_UninitializedCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00446860, game::exe::fn::app::STL_Pod32Range_UninitializedCopy_00446860, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Pod32Range_Fill(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00446A90, game::exe::fn::other::STL_Pod32Range_Fill_00446A90, 0, {a1, a2, a3}); }
inline s32 STL_Pod32Range_UninitializedFillN(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00446AE0, game::exe::fn::app::STL_Pod32Range_UninitializedFillN_00446AE0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Pod32Range_CopyBackward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00446D10, game::exe::fn::other::STL_Pod32Range_CopyBackward_00446D10, 0, {a1, a2, a3}); }
inline s32 function_446E40(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00446E40, game::exe::fn::physics::fn_446E40, self, {a1, a2, a3}); }
inline s32 function_446FB0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00446FB0, game::exe::fn::other::fn_446FB0, self, {a1, a2, a3}); }
inline s32 function_447140() { return callVia<s32>(k3_00447140, game::exe::fn::physics::fn_447140, 0); }
inline s32 PanelSequenceSlot_Assign(Word self, Word a1) { return callVia<s32>(k3_0044C7C0, game::exe::fn::other::BSP_PanelSequenceSlot_Assign, self, {a1}); }
}
}
