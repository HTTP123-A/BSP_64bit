// xmenuce0ad0_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuce0ad0_lc3_types.h"

namespace game::xmenuce0ad0_lc3 {

namespace exe {
inline s32 GuiObjectPool_Destroy(Word self) { return callVia<s32>(k3_00AC4670, game::exe::fn::hud::BSP_GuiObjectPool_Destroy, self); }
inline s32 GuiGroupPool_Destroy(Word self) { return callVia<s32>(k3_00AC71A0, game::exe::fn::hud::BSP_GuiGroupPool_Destroy, self); }
}
}
