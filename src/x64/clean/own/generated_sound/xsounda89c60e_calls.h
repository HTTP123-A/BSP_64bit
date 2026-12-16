// xsounda89c60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda89c60e_types.h"

namespace game::xsounda89c60e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_SoundEvent = 0xD5B480;   // table of functions
constexpr u32 kTable_SpatialSoundEvent = 0xD5B4C8;   // table of functions
namespace exe {
inline s32 SoundInstance_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA7C480, self, {a1, a2, a3, a4}); }
inline float SoundEvent_MaxGroupAudibility(Word self, Word a1) { return callFloatVia(k3_00A89250, 0xA89250, self, {a1}); }
inline Object_3* SoundEventQueryLock_Get(Word self) { return call<Object_3*>(0xA89A40, self); }
inline s32 function_C2DFC2(Word a1, Word a2) { return call<s32>(0xC2DFC2, 0, {a1, a2}); }
}
}
