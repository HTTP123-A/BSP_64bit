// xsounda894e0y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda894e0y_types.h"

namespace game::xsounda894e0y {
constexpr u32 kText_Out_of_sounjd_memory = game::exe::var::text::Out_of_sounjd_memory;   // "Out of sounjd memory:"
inline Ref<SoundSystem>& g_F8BBD8 = global<Ref<SoundSystem>>(game::exe::var::mission::sounds);
namespace exe {
inline s32 SoundSystem_SampleFmodMemoryStats(Word a1) { return callVia<s32>(k3_00A7A460, game::exe::fn::sound::BSP_SoundSystem_SampleFmodMemoryStats, 0, {a1}); }
inline s32 function_C2DFA4(Word a1) { return call<s32>(game::exe::fn::other::fn_C2DFA4, 0, {a1}); }
}
}
