// xsceneb879d0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneb879d0_types.h"

namespace game::xsceneb879d0 {
constexpr u32 kTable_ResourceInterface = game::exe::var::rdata::rdata_D63208;   // table of functions
inline s32& g_1090268 = global<s32>(game::exe::var::data::data_1090268);
inline s32& g_1090278 = global<s32>(game::exe::var::data::data_1090278);
inline s32& g_1090288 = global<s32>(game::exe::var::data::data_1090288);
inline s32& g_109032C = global<s32>(game::exe::var::scene::applyRatioValue);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 NativeDwordVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_0086A280, game::exe::fn::other::BSP_NativeDwordVector_Reserve_0086A280, self, {a1}); }
inline s32 NativeDwordVector_ResizeZeroFill(Word self, Word a1) { return callVia<s32>(k3_0086AA10, game::exe::fn::other::BSP_NativeDwordVector_ResizeZeroFill_0086AA10, self, {a1}); }
}
}
