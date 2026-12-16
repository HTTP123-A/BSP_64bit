// xships804300e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships804300e_types.h"

namespace game::xships804300e {
constexpr u32 kTable_ReconDetectionRecord = 0xD08E74;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline s32& g_F874C8 = global<s32>(0xF874C8);
inline s32& g_F874E4 = global<s32>(0xF874E4);
namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 ObserverLink_DestroyBase(Word self) { return callVia<s32>(k3_004B7EF0, 0x4B7EF0, self); }
inline s32 TMPL_IntArray_Resize(Word self, Word a1) { return call<s32>(0x804090, self, {a1}); }
inline s32 Recon_DestroySlot(Word self) { return call<s32>(0x805240, self); }
}
}
