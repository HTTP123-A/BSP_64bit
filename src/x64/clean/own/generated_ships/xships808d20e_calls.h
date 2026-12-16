// xships808d20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships808d20e_types.h"

namespace game::xships808d20e {
constexpr u32 kFunction_SensorTableRow_Destruct = 0x808230;
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline s32& g_F874E4 = global<s32>(0xF874E4);
namespace exe {
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 TMPL_RefPtrArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00808C20, 0x808C20, self, {a1}); }
}
}
