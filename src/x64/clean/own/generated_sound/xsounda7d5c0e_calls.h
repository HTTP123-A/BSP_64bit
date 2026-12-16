// xsounda7d5c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda7d5c0e_types.h"

namespace game::xsounda7d5c0e {

namespace exe {
inline s32 SoundGroupEffectPointers_Assign(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::sound::BSP_SoundGroupEffectPointers_Assign, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 SoundEntryArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00A7C080, game::exe::fn::sound::BSP_SoundEntryArray_Reserve, self, {a1}); }
}
}
