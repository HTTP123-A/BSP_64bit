// xsharedce0b20_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedce0b20_lc4_types.h"

namespace game::xsharedce0b20_lc4 {

namespace exe {
inline s32 GuiSoundPool_Destroy(Word self) { return callVia<s32>(k3_00ACD2F0, game::exe::fn::hud::BSP_GuiSoundPool_Destroy, self); }
inline s32 GuiClipBoxPool_Destroy(Word self) { return callVia<s32>(k3_00ACE3E0, game::exe::fn::hud::BSP_GuiClipBoxPool_Destroy, self); }
}
}
