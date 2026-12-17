// xeffectsce0f90_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsce0f90_lc2_types.h"

namespace game::xeffectsce0f90_lc2 {

namespace exe {
inline s32 NativeTracerPool_Destroy(Word self) { return callVia<s32>(k3_00BABDD0, game::exe::fn::effects::BSP_NativeTracerPool_Destroy, self); }
}
}
