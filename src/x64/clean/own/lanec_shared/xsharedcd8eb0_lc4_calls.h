// xsharedcd8eb0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd8eb0_lc4_types.h"

namespace game::xsharedcd8eb0_lc4 {
constexpr u32 kText_PERF_RENDERPIPE_FLUSH = game::exe::var::text::PERF_RENDERPIPE_FLUSH;   // "PERF_RENDERPIPE_FLUSH"
constexpr u32 kText_PERF_SHADERACTIVATE = game::exe::var::text::PERF_SHADERACTIVATE;   // "PERF_SHADERACTIVATE"
inline s32& g_E15118 = global<s32>(game::exe::var::data::data_E15118);
inline s32& g_109DB40 = global<s32>(game::exe::var::data::data_109DB40);
inline s32& g_109DB44 = global<s32>(game::exe::var::data::data_109DB44);
namespace exe {
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
}
}
