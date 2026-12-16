// xsounda7d910e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda7d910e_types.h"

namespace game::xsounda7d910e {
constexpr u32 kTable_RetainedSoundChannel = 0xD5AD58;   // table of functions
constexpr u32 kTable_RetainedSoundChannel_ = 0xD5ADA0;   // table of functions
constexpr u32 kTable_RetainedSoundChannel__ = 0xD5ADE8;   // table of functions
constexpr u32 kText_Air = 0xCE9B1C;   // "Air"
constexpr u32 kText_Underwater = 0xCE5484;   // "Underwater"
inline s32& g_F8BBD8 = global<s32>(0xF8BBD8);
namespace exe {
inline s32 SoundListenerTable_FindIndexOrZero(Word self, Word a1) { return call<s32>(0xA7AE00, self, {a1}); }
inline s32 SoundChannel_Destruct(Word self) { return callVia<s32>(k3_00A7BF40, 0xA7BF40, self); }
inline s32 SoundInstance_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA7C480, self, {a1, a2, a3, a4}); }
inline s32 SoundRetainedSourceRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00A7C5F0, 0xA7C5F0, self, {a1}); }
inline s32 SoundListenerTable_Reserve(Word self, Word a1) { return call<s32>(0xA7D750, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 SoundRetainedSourceRecord_Destruct(Word self) { return call<s32>(0x4C7FA0, self); }
}
}
