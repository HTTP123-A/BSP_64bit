// xsharedc1b9f5_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedc1b9f5_lc4_types.h"

namespace game::xsharedc1b9f5_lc4 {
constexpr u32 kFunction_CD91E0 = game::exe::fn::shared::fn_CD91E0;
constexpr u32 kFunction_CD9220 = game::exe::fn::shared::fn_CD9220;
constexpr u32 kFunction_CD9230 = game::exe::fn::shared::fn_CD9230;
constexpr u32 kImport_InitializeCriticalSectionAndSpinCount = game::exe::var::imports::initializeCriticalSectionAndSpinCount;   // import
namespace exe {
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline s32 unlock(Word a1) { return call<s32>(game::exe::fn::other::unlock, 0, {a1}); }
inline s32 DYN_ProfileTimer_CalibrateFrequency() { return callVia<s32>(k3_00407000, game::exe::fn::app::DYN_ProfileTimer_CalibrateFrequency_00407000, 0); }
inline s32 Mit_PoolAllocator_36_128_Construct() { return callVia<s32>(k3_00407590, game::exe::fn::other::Mit_PoolAllocator_36_128_Construct_00407590, 0); }
}
}
