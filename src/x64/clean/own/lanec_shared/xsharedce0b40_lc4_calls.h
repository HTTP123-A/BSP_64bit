// xsharedce0b40_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedce0b40_lc4_types.h"

namespace game::xsharedce0b40_lc4 {

namespace exe {
inline s32 GuiFrameBoxPool_Destroy(Word self) { return call<s32>(game::exe::fn::hud::BSP_GuiFrameBoxPool_Destroy, self); }
inline s32 GuiAnimIconPool_Destroy(Word self) { return call<s32>(game::exe::fn::models::BSP_GuiAnimIconPool_Destroy, self); }
}
}
