// xsounda7f240e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda7f240e_types.h"

namespace game::xsounda7f240e {

namespace exe {
inline s32 SoundConfiguredGroup_DestroyStorage(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::sound::BSP_SoundConfiguredGroup_DestroyStorage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 SoundConfiguredGroups_Reserve(Word self, Word a1) { return callVia<s32>(k3_00A7F160, game::exe::fn::sound::BSP_SoundConfiguredGroups_Reserve, self, {a1}); }
}
}
