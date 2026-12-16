// xsounda894e0y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda894e0y_types.h"

namespace game::xsounda894e0y {
constexpr u32 kText_Out_of_sounjd_memory = 0xD5AB94;   // "Out of sounjd memory:"
inline Ref<SoundSystem>& g_F8BBD8 = global<Ref<SoundSystem>>(0xF8BBD8);
namespace exe {
inline s32 SoundSystem_SelectDistanceBand(Word self, Word a1) { return call<s32>(0xA79A40, self, {a1}); }
inline s32 SoundInstance_AdvanceFade(Word self, Word a1) { return call<s32>(0xA7A2E0, self, {a1}); }
inline s32 SoundSystem_SampleFmodMemoryStats(Word a1) { return callVia<s32>(k3_00A7A460, 0xA7A460, 0, {a1}); }
inline s32 SoundChannel_CreatePaused(Word self) { return call<s32>(0xA7A4C0, self); }
inline float SoundInstance_GetMixedVolume(Word self) { return callFloat(0xA7AAA0, self); }
inline s32 SoundSystem_GetTypeListenerGroup(Word self, Word ebx_, Word a1) { return callWith<s32>(0xA7BA40, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 SoundSystem_FindDistanceType(Word self, Word a1, Word a2) { return call<s32>(0xA7EC60, self, {a1, a2}); }
inline s32* SoundSample_GetOptions(Word self) { return call<s32*>(0xA81860, self); }
inline s32 function_C2DDF4(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return call<s32>(0xC2DDF4, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline s32 function_C2DE36(Word a1, Word a2) { return call<s32>(0xC2DE36, 0, {a1, a2}); }
inline s32 function_C2DE3C(Word a1, Word a2) { return call<s32>(0xC2DE3C, 0, {a1, a2}); }
inline s32 function_C2DE42(Word a1, Word a2) { return call<s32>(0xC2DE42, 0, {a1, a2}); }
inline s32 function_C2DE48(Word a1, Word a2) { return call<s32>(0xC2DE48, 0, {a1, a2}); }
inline s32 function_C2DF44(Word a1, Word a2, Word a3) { return call<s32>(0xC2DF44, 0, {a1, a2, a3}); }
inline s32 function_C2DF4A(Word a1, Word a2) { return call<s32>(0xC2DF4A, 0, {a1, a2}); }
inline s32 function_C2DFA4(Word a1) { return call<s32>(0xC2DFA4, 0, {a1}); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
}
}
