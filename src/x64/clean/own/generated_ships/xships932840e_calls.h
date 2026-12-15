// xships932840e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships932840e_types.h"

namespace game::xships932840e {
constexpr u32 kFunction_two_vector_element_destroy = 0x92FD50;
constexpr u32 kFunction_two_vectors_clear = 0x9318D0;
constexpr u32 kTable_UnitController = 0xD19630;   // table of functions
constexpr u32 kTable_UnitController_ = 0xD1961C;   // table of functions
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_9316F0(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x9316F0, self, edx_, {a1, a2}); }
inline s32 function_931760(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x931760, self, edx_, {a1, a2}); }
inline s32 UnitController_BuildSubObjectsAndHullBody(Word self) { return call<s32>(0x937C90, self); }
}
}
