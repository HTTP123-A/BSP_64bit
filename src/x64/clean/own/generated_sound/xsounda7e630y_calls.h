// xsounda7e630y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda7e630y_types.h"

namespace game::xsounda7e630y {
constexpr u32 kText_Out_of_sounjd_memory = game::exe::var::text::Out_of_sounjd_memory;   // "Out of sounjd memory:"
inline Ref<Object_11>& g_F8BBCC = global<Ref<Object_11>>(game::exe::var::mission::dialogs);
inline Ref<Object_17>& g_F8BBD8 = global<Ref<Object_17>>(game::exe::var::mission::sounds);
inline Ref<Object_20>& g_1090AB0 = global<Ref<Object_20>>(game::exe::var::timer);
namespace exe {
inline s32 function_A4C296(Word a1, Word a2) { return callVia<s32>(k3_00A4C296, game::exe::fn::sound::fn_A4C296, 0, {a1, a2}); }
inline s32 SoundSystem_SampleFmodMemoryStats(Word a1) { return callVia<s32>(k3_00A7A460, game::exe::fn::sound::BSP_SoundSystem_SampleFmodMemoryStats, 0, {a1}); }
inline s32 SoundEntryArray_EraseSwapLast(Word self, Word a1) { return callVia<s32>(k3_00A7D680, game::exe::fn::sound::BSP_SoundEntryArray_EraseSwapLast, self, {a1}); }
inline s32 function_C2DF68(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::fn_C2DF68, 0, {a1, a2, a3}); }
inline s32 function_C2DF6E(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::fn_C2DF6E, 0, {a1, a2, a3}); }
inline s32 function_C2DF74(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::fn_C2DF74, 0, {a1, a2, a3}); }
inline s32 function_C2DF7A(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DF7A, 0, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Object_10* Timestamp_Subtract(Word self, Word a1, Word a2) { return callVia<Object_10*>(k3_00530890, game::exe::fn::other::BSP_Timestamp_Subtract, self, {a1, a2}); }
inline s32 SoundSampleParameters_Reserve(Word self, Word a1) { return callVia<s32>(k3_0093F6E0, game::exe::fn::sound::BSP_SoundSampleParameters_Reserve, self, {a1}); }
inline s32 SoundSampleParameters_Resize(Word self, Word a1) { return callVia<s32>(k3_0093F950, game::exe::fn::sound::BSP_SoundSampleParameters_Resize, self, {a1}); }
}
}
