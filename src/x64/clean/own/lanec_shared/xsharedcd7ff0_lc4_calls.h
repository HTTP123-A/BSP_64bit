// xsharedcd7ff0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd7ff0_lc4_types.h"

namespace game::xsharedcd7ff0_lc4 {

namespace exe {
inline s32 TypeInfo_InitializeCameraAnimator(Word self) { return callVia<s32>(k3_00B78170, game::exe::fn::models::BSP_TypeInfo_InitializeCameraAnimator, self); }
inline s32 Optimized3dNodeAnimator_InitializeTypeInfo(Word self) { return callVia<s32>(k3_00B781F0, game::exe::fn::render::BSP_Optimized3dNodeAnimator_InitializeTypeInfo, self); }
}
}
