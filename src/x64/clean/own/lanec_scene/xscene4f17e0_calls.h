// xscene4f17e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscene4f17e0_types.h"

namespace game::xscene4f17e0 {
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(game::exe::var::theGame);
namespace exe {
inline bool SzurkeNyil_ContainsUnit(Word self, Word a1) { return call<bool>(game::exe::fn::hud::isTarget, self, {a1}); }
}
}
