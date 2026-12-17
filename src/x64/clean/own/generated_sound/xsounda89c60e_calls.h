// xsounda89c60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda89c60e_types.h"

namespace game::xsounda89c60e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_SoundEvent = game::exe::var::rdata::soundEventVtable;   // table of functions
constexpr u32 kTable_SpatialSoundEvent = game::exe::var::rdata::rdata_D5B4C8;   // table of functions
namespace exe {
inline s32 SoundInstance_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A7C480, game::exe::fn::sound::BSP_SoundInstance_Construct, self, {a1, a2, a3, a4}); }
inline float SoundEvent_MaxGroupAudibility(Word self, Word a1) { return callFloatVia(k3_00A89250, game::exe::fn::sound::BSP_SoundEvent_MaxGroupAudibility, self, {a1}); }
inline Object_3* SoundEventQueryLock_Get(Word self) { return callVia<Object_3*>(k3_00A89A40, game::exe::fn::sound::BSP_SoundEventQueryLock_Get, self); }
inline s32 function_C2DFC2(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DFC2, 0, {a1, a2}); }
}
}
