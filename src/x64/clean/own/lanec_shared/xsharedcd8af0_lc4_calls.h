// xsharedcd8af0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd8af0_lc4_types.h"

namespace game::xsharedcd8af0_lc4 {
constexpr u32 kText_PERF_APP_UPDATE = 0xD686A8;   // "PERF_APP_UPDATE"
constexpr u32 kText_PERF_GAME_ONMOVE = 0xD686B8;   // "PERF_GAME_ONMOVE"
inline s32& g_E15118 = global<s32>(0xE15118);
inline s32& g_109D014 = global<s32>(0x109D014);
inline s32& g_109DB08 = global<s32>(0x109DB08);
namespace exe {
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
}
}
