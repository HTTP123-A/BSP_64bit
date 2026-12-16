// xsharedce0af0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedce0af0_lc4_types.h"

namespace game::xsharedce0af0_lc4 {

namespace exe {
inline s32 GuiScrollbarPool_Destroy(Word self) { return call<s32>(game::exe::fn::hud::BSP_GuiScrollbarPool_Destroy, self); }
inline s32 GuiGridPool_Destroy(Word self) { return call<s32>(game::exe::fn::hud::BSP_GuiGridPool_Destroy, self); }
}
}
