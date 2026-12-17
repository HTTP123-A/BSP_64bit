// xsounda894e0y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda894e0y_types.h"

namespace game::xsounda894e0y {
constexpr u32 kText_Out_of_sounjd_memory = game::exe::var::text::Out_of_sounjd_memory;   // "Out of sounjd memory:"
inline Ref<SoundSystem>& g_F8BBD8 = global<Ref<SoundSystem>>(game::exe::var::mission::sounds);
namespace exe {
inline s32 SoundSystem_SelectDistanceBand(Word self, Word a1) { return callVia<s32>(k3_00A79A40, game::exe::fn::sound::BSP_SoundSystem_SelectDistanceBand, self, {a1}); }
inline s32 SoundInstance_AdvanceFade(Word self, Word a1) { return callVia<s32>(k3_00A7A2E0, game::exe::fn::sound::BSP_SoundInstance_AdvanceFade, self, {a1}); }
inline s32 SoundSystem_SampleFmodMemoryStats(Word a1) { return callVia<s32>(k3_00A7A460, game::exe::fn::sound::BSP_SoundSystem_SampleFmodMemoryStats, 0, {a1}); }
inline s32 SoundChannel_CreatePaused(Word self) { return callVia<s32>(k3_00A7A4C0, game::exe::fn::sound::BSP_SoundChannel_CreatePaused, self); }
inline float SoundInstance_GetMixedVolume(Word self) { return callFloatVia(k3_00A7AAA0, game::exe::fn::sound::BSP_SoundInstance_GetMixedVolume, self); }
inline s32 SoundSystem_GetTypeListenerGroup(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::sound::BSP_SoundSystem_GetTypeListenerGroup, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 SoundSystem_FindDistanceType(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A7EC60, game::exe::fn::sound::BSP_SoundSystem_FindDistanceType, self, {a1, a2}); }
inline s32* SoundSample_GetOptions(Word self) { return callVia<s32*>(k3_00A81860, game::exe::fn::sound::BSP_SoundSample_GetOptions, self); }
inline s32 function_C2DDF4(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return call<s32>(game::exe::fn::other::fn_C2DDF4, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline s32 function_C2DE36(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DE36, 0, {a1, a2}); }
inline s32 function_C2DE3C(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DE3C, 0, {a1, a2}); }
inline s32 function_C2DE42(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DE42, 0, {a1, a2}); }
inline s32 function_C2DE48(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DE48, 0, {a1, a2}); }
inline s32 function_C2DF44(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::fn_C2DF44, 0, {a1, a2, a3}); }
inline s32 function_C2DF4A(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DF4A, 0, {a1, a2}); }
inline s32 function_C2DFA4(Word a1) { return call<s32>(game::exe::fn::other::fn_C2DFA4, 0, {a1}); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
}
}
