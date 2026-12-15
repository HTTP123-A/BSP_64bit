// xsharedcd8cb0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedcd8cb0_lc4_types.h"

namespace game::xsharedcd8cb0_lc4 {
constexpr u32 kText_PERF_3D_GROUP_RENDER = 0xD68738;   // "PERF_3D_GROUP_RENDER"
inline s32& g_E15118 = global<s32>(0xE15118);
inline s32& g_109DB20 = global<s32>(0x109DB20);
namespace exe {
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return call<s32>(0x408720, self, {a1, a2}); }
}
}
