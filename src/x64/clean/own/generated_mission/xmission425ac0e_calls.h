// xmission425ac0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission425ac0e_types.h"

namespace game::xmission425ac0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_NUMBER_OF_PROCESSORS = 0xD68894;   // "NUMBER_OF_PROCESSORS"
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(0xE188A8);
inline s32& g_F8BC08 = global<s32>(0xF8BC08);
inline s32& g_F8BC0C = global<s32>(0xF8BC0C);
namespace exe {
inline s32 LogicalDialogRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00A78230, 0xA78230, self, {a1}); }
inline Object_10* operator_new(Word a1) { return call<Object_10*>(0xBF55BE, 0, {a1}); }
inline s32 function_BF8417(Word a1) { return call<s32>(0xBF8417, 0, {a1}); }
inline s32 function_C00653(Word a1, Word a2, Word a3) { return call<s32>(0xC00653, 0, {a1, a2, a3}); }
inline bool BitCursor_ReadBits(Word self, Word a1, Word a2) { return callVia<bool>(k3_00428BB0, 0x428BB0, self, {a1, a2}); }
}
}
