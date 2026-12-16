// xsceneaedd00_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneaedd00_types.h"

namespace game::xsceneaedd00 {
constexpr u32 kTable_TerrainBlock = 0xD5D75C;   // table of functions
constexpr u32 kTable_TerrainBlock_ = 0xD5D6B0;   // table of functions
namespace exe {
inline float RandomThreads_DrawUnsignedFraction(Word self) { return callFloatVia(k3_00BD2F40, 0xBD2F40, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline float* operator_new(Word a1) { return call<float*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
}
}
