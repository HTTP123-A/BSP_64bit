// xaia03b00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xaia03b00e_types.h"

namespace game::xaia03b00e {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 function_9FF420(Word self) { return callVia<s32>(k3_009FF420, game::exe::fn::AI::fn_9FF420, self); }
inline Object_6* function_A00370(Word self, Word a1) { return callVia<Object_6*>(k3_00A00370, game::exe::fn::AI::fn_A00370, self, {a1}); }
inline s32 function_A00810(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A00810, game::exe::fn::AI::fn_A00810, 0, {a1, a2, a3}); }
inline s32 function_A00BF0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A00BF0, game::exe::fn::AI::fn_A00BF0, 0, {a1, a2, a3}); }
inline s32 function_A00F60(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00A00F60, game::exe::fn::AI::fn_A00F60, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A01770(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A01770, game::exe::fn::AI::fn_A01770, 0, {a1, a2, a3}); }
inline s32 function_A01870(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00A01870, game::exe::fn::AI::fn_A01870, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A025A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A025A0, game::exe::fn::AI::fn_A025A0, 0, {a1, a2, a3}); }
inline s32 function_A03CF0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A03CF0, game::exe::fn::AI::fn_A03CF0, self, {a1, a2, a3}); }
inline s32 function_A03EA0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A03EA0, game::exe::fn::AI::fn_A03EA0, 0, {a1, a2, a3}); }
inline s32 function_A04450(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A04450, game::exe::fn::other::fn_A04450, self, {a1, a2, a3}); }
inline s32 function_A04F60() { return callVia<s32>(k3_00A04F60, game::exe::fn::AI::fn_A04F60, 0); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 VehicleClassRegistry_ResizeCache(Word self, Word a1) { return callVia<s32>(k3_00437BD0, game::exe::fn::vehicleClassRegistry::resizeCache, self, {a1}); }
}
}
