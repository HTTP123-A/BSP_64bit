// xsounda8a3d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda8a3d0e_types.h"

namespace game::xsounda8a3d0e {
constexpr u32 kTable_SpatialSoundChannel = 0xD5B510;   // table of functions
constexpr u32 kText_Out_of_sounjd_memory = 0xD5AB94;   // "Out of sounjd memory:"
inline s32& g_F8C124 = global<s32>(0xF8C124);
inline s32& g_F8C130 = global<s32>(0xF8C130);
namespace exe {
inline s32 SoundSystem_SampleFmodMemoryStats(Word a1) { return callVia<s32>(k3_00A7A460, 0xA7A460, 0, {a1}); }
inline s32 SoundChannel_Destruct(Word self) { return callVia<s32>(k3_00A7BF40, 0xA7BF40, self); }
inline s32 SoundSample_GetOptions(Word self) { return call<s32>(0xA81860, self); }
inline GuiSound* GuiSound_AllocatePoolBlock() { return callVia<GuiSound*>(k3_00ACD7F0, 0xACD7F0, 0); }
inline s32 GuiSound_ConstructDefault(Word self) { return callVia<s32>(k3_00ACDB30, 0xACDB30, self); }
inline s32 GuiSound_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00ACDBA0, 0xACDBA0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_C2DE0C(Word a1) { return call<s32>(0xC2DE0C, 0, {a1}); }
inline s32 function_C2DE2A(Word a1) { return call<s32>(0xC2DE2A, 0, {a1}); }
inline s32 function_C2DE30(Word a1) { return call<s32>(0xC2DE30, 0, {a1}); }
inline s32 function_C2DF50(Word a1, Word a2) { return call<s32>(0xC2DF50, 0, {a1, a2}); }
inline s32 function_C2DF56(Word a1, Word a2) { return call<s32>(0xC2DF56, 0, {a1, a2}); }
inline s32 function_C2DF5C(Word a1, Word a2, Word a3) { return call<s32>(0xC2DF5C, 0, {a1, a2, a3}); }
inline s32 SoundSampleParameters_Resize(Word self, Word a1) { return call<s32>(0x93F950, self, {a1}); }
inline s32 SoundSampleOptions_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0093FDF0, 0x93FDF0, self, {a1}); }
}
}
