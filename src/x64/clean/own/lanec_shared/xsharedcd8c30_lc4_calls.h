// xsharedcd8c30_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd8c30_lc4_types.h"

namespace game::xsharedcd8c30_lc4 {
constexpr u32 kText_PERF_3D_SCENE_RENDER = 0xD68704;   // "PERF_3D_SCENE_RENDER"
constexpr u32 kText_PERF_QUAD_TREE_NODE_RENDER = 0xD6871C;   // "PERF_QUAD_TREE_NODE_RENDER"
inline s32& g_E15118 = global<s32>(0xE15118);
inline s32& g_109DB18 = global<s32>(0x109DB18);
inline s32& g_109DB1C = global<s32>(0x109DB1C);
namespace exe {
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
}
}
