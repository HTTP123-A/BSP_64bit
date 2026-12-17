// xrenderb25830_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb25830_types.h"

namespace game::xrenderb25830 {

namespace exe {
inline s32 RendererCapabilityRecords_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B22B30, game::exe::fn::render::BSP_RendererCapabilityRecords_Reserve, self, {a1}); }
inline s32 RendererIndexPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00B259D0, game::exe::fn::render::BSP_RendererIndexPointerArray_Resize, self, {a1}); }
}
}
