// xsoundacd520e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsoundacd520e_types.h"

namespace game::xsoundacd520e {
constexpr u32 kText_Category = game::exe::var::text::Category;   // "Category"
constexpr u32 kText_SoundEfx = game::exe::var::text::SoundEfx;   // "SoundEfx"
namespace exe {
inline s32 GuiWidget_DescribeProperties(Word self, Word a1) { return callVia<s32>(k3_00AAAED0, game::exe::fn::menu::writeWidget, self, {a1}); }
inline s32 GuiSoundPool_Free(Word self, Word a1) { return callVia<s32>(k3_00ACD3B0, game::exe::fn::hud::BSP_GuiSoundPool_Free, self, {a1}); }
inline s32 GuiSoundPool_Allocate(Word self) { return callVia<s32>(k3_00ACD6B0, game::exe::fn::hud::BSP_GuiSoundPool_Allocate, self); }
}
}
