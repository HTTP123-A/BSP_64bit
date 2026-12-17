// xships932840e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships932840e_types.h"

namespace game::xships932840e {
constexpr u32 kFunction_two_vector_element_destroy = game::exe::fn::other::two_vector_element_destroy_0092fd50;
constexpr u32 kFunction_two_vectors_clear = game::exe::fn::other::two_vectors_clear_009318d0;
constexpr u32 kTable_UnitController = game::exe::var::rdata::rdata_D19630;   // table of functions
constexpr u32 kTable_UnitController_ = game::exe::var::rdata::rdata_D1961C;   // table of functions
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_9316F0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_009316F0, game::exe::fn::ships::fn_9316F0, self, edx_, {a1, a2}); }
inline s32 function_931760(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00931760, game::exe::fn::ships::fn_931760, self, edx_, {a1, a2}); }
inline s32 UnitController_BuildSubObjectsAndHullBody(Word self) { return callVia<s32>(k3_00937C90, game::exe::fn::ships::BSP_UnitController_BuildSubObjectsAndHullBody, self); }
}
}
