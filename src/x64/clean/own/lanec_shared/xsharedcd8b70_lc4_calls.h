// xsharedcd8b70_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd8b70_lc4_types.h"

namespace game::xsharedcd8b70_lc4 {
constexpr u32 kText_PERF_VALIDATEBOXES = 0xD686CC;   // "PERF_VALIDATEBOXES"
inline s32& g_E15118 = global<s32>(0xE15118);
inline s32& g_109DB0C = global<s32>(0x109DB0C);
namespace exe {
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
}
}
