// xsounda7e630y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda7e630y_types.h"

namespace game::xsounda7e630y {
constexpr u32 kText_Out_of_sounjd_memory = 0xD5AB94;   // "Out of sounjd memory:"
inline Ref<Object_11>& g_F8BBCC = global<Ref<Object_11>>(0xF8BBCC);
inline Ref<Object_17>& g_F8BBD8 = global<Ref<Object_17>>(0xF8BBD8);
inline Ref<Object_20>& g_1090AB0 = global<Ref<Object_20>>(0x1090AB0);
namespace exe {
inline s32 function_A4C296(Word a1, Word a2) { return call<s32>(0xA4C296, 0, {a1, a2}); }
inline s32 SoundSystem_SampleFmodMemoryStats(Word a1) { return callVia<s32>(k3_00A7A460, 0xA7A460, 0, {a1}); }
inline s32 SoundEntryArray_EraseSwapLast(Word self, Word a1) { return call<s32>(0xA7D680, self, {a1}); }
inline s32 function_C2DF68(Word a1, Word a2, Word a3) { return call<s32>(0xC2DF68, 0, {a1, a2, a3}); }
inline s32 function_C2DF6E(Word a1, Word a2, Word a3) { return call<s32>(0xC2DF6E, 0, {a1, a2, a3}); }
inline s32 function_C2DF74(Word a1, Word a2, Word a3) { return call<s32>(0xC2DF74, 0, {a1, a2, a3}); }
inline s32 function_C2DF7A(Word a1, Word a2) { return call<s32>(0xC2DF7A, 0, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Object_10* Timestamp_Subtract(Word self, Word a1, Word a2) { return call<Object_10*>(0x530890, self, {a1, a2}); }
inline s32 SoundSampleParameters_Reserve(Word self, Word a1) { return callVia<s32>(k3_0093F6E0, 0x93F6E0, self, {a1}); }
inline s32 SoundSampleParameters_Resize(Word self, Word a1) { return call<s32>(0x93F950, self, {a1}); }
}
}
