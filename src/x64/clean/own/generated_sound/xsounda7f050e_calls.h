// xsounda7f050e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda7f050e_types.h"

namespace game::xsounda7f050e {

namespace exe {
inline s32 SoundConfiguredGroup_DestroyStorage(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::sound::BSP_SoundConfiguredGroup_DestroyStorage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 SoundClassTable_Resize(Word self, Word a1) { return callVia<s32>(k3_00A7C2C0, game::exe::fn::sound::BSP_SoundClassTable_Resize, self, {a1}); }
inline s32 SoundListenerTable_Reserve(Word self, Word a1) { return callVia<s32>(k3_00A7D750, game::exe::fn::sound::BSP_SoundListenerTable_Reserve, self, {a1}); }
inline s32 SoundConfiguredGroup_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00A7D880, game::exe::fn::sound::BSP_SoundConfiguredGroup_CopyConstruct, self, {a1}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
}
}
