// xsharedcd8df0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedcd8df0_lc4_types.h"

namespace game::xsharedcd8df0_lc4 {
constexpr u32 kText_PERF_GAME_ENDRENDER = 0xD687A4;   // "PERF_GAME_ENDRENDER"
inline s32& g_E15118 = global<s32>(0xE15118);
inline s32& g_109DB34 = global<s32>(0x109DB34);
namespace exe {
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return call<s32>(0x408720, self, {a1, a2}); }
}
}
