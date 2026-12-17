// xsounda7d910e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda7d910e_types.h"

namespace game::xsounda7d910e {
constexpr u32 kTable_RetainedSoundChannel = game::exe::var::rdata::rdata_D5AD58;   // table of functions
constexpr u32 kTable_RetainedSoundChannel_ = game::exe::var::rdata::rdata_D5ADA0;   // table of functions
constexpr u32 kTable_RetainedSoundChannel__ = game::exe::var::rdata::rdata_D5ADE8;   // table of functions
constexpr u32 kText_Air = game::exe::var::text::Air;   // "Air"
constexpr u32 kText_Underwater = game::exe::var::text::Underwater;   // "Underwater"
inline s32& g_F8BBD8 = global<s32>(game::exe::var::mission::sounds);
namespace exe {
inline s32 SoundListenerTable_FindIndexOrZero(Word self, Word a1) { return callVia<s32>(k3_00A7AE00, game::exe::fn::sound::BSP_SoundListenerTable_FindIndexOrZero, self, {a1}); }
inline s32 SoundChannel_Destruct(Word self) { return callVia<s32>(k3_00A7BF40, game::exe::fn::sound::BSP_SoundChannel_Destruct, self); }
inline s32 SoundInstance_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A7C480, game::exe::fn::sound::BSP_SoundInstance_Construct, self, {a1, a2, a3, a4}); }
inline s32 SoundRetainedSourceRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00A7C5F0, game::exe::fn::sound::BSP_SoundRetainedSourceRecord_CopyConstruct, self, {a1}); }
inline s32 SoundListenerTable_Reserve(Word self, Word a1) { return callVia<s32>(k3_00A7D750, game::exe::fn::sound::BSP_SoundListenerTable_Reserve, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 SoundRetainedSourceRecord_Destruct(Word self) { return callVia<s32>(k3_004C7FA0, game::exe::fn::sound::BSP_SoundRetainedSourceRecord_Destruct, self); }
}
}
