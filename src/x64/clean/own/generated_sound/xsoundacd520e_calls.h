// xsoundacd520e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsoundacd520e_types.h"

namespace game::xsoundacd520e {
constexpr u32 kText_Category = 0xCFD924;   // "Category"
constexpr u32 kText_SoundEfx = 0xD1AC14;   // "SoundEfx"
namespace exe {
inline s32 GuiWidget_DescribeProperties(Word self, Word a1) { return call<s32>(0xAAAED0, self, {a1}); }
inline s32 GuiSoundPool_Free(Word self, Word a1) { return call<s32>(0xACD3B0, self, {a1}); }
inline s32 GuiSoundPool_Allocate(Word self) { return call<s32>(0xACD6B0, self); }
}
}
