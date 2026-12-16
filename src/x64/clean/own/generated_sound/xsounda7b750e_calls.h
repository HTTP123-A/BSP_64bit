// xsounda7b750e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda7b750e_types.h"

namespace game::xsounda7b750e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
namespace exe {
inline s32 SoundGroupEffectPointers_Reserve(Word self, Word a1) { return callVia<s32>(k3_00A7A850, game::exe::fn::sound::BSP_SoundGroupEffectPointers_Reserve, self, {a1}); }
inline s32 SoundGroupEffectPointers_Resize(Word self, Word a1) { return callVia<s32>(k3_00A7A930, game::exe::fn::sound::BSP_SoundGroupEffectPointers_Resize, self, {a1}); }
}
}
