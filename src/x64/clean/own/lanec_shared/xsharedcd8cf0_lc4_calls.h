// xsharedcd8cf0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd8cf0_lc4_types.h"

namespace game::xsharedcd8cf0_lc4 {
constexpr u32 kText_PERF_3D_NODE_RENDER = 0xD68750;   // "PERF_3D_NODE_RENDER"
constexpr u32 kText_PERF_3D_OBJECT_RENDER = 0xD68764;   // "PERF_3D_OBJECT_RENDER"
inline s32& g_E15118 = global<s32>(0xE15118);
inline s32& g_109DB24 = global<s32>(0x109DB24);
inline s32& g_109DB28 = global<s32>(0x109DB28);
namespace exe {
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
}
}
