// xeffectsce0b70_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsce0b70_lc3_types.h"

namespace game::xeffectsce0b70_lc3 {

namespace exe {
inline s32 NativeTracelinePool_Destroy(Word self) { return callVia<s32>(k3_00AF1C70, game::exe::fn::other::BSP_NativeTracelinePool_Destroy, self); }
inline s32 NativeParticleModelPool_Destroy(Word self) { return callVia<s32>(k3_00AF5FF0, game::exe::fn::models::BSP_NativeParticleModelPool_Destroy, self); }
}
}
