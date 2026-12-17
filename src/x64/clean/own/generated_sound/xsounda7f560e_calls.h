// xsounda7f560e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda7f560e_types.h"

namespace game::xsounda7f560e {
constexpr u32 kTable_SoundChannel = game::exe::var::rdata::rdata_D5ABF8;   // table of functions
namespace exe {
inline s32 SoundConfiguredGroup_ReleaseEffects(Word self) { return callVia<s32>(k3_00A7AAF0, game::exe::fn::sound::BSP_SoundConfiguredGroup_ReleaseEffects, self); }
inline s32 SoundConfiguredGroup_DestroyStorage(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::sound::BSP_SoundConfiguredGroup_DestroyStorage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 SoundClassTable_Resize(Word self, Word a1) { return callVia<s32>(k3_00A7C2C0, game::exe::fn::sound::BSP_SoundClassTable_Resize, self, {a1}); }
inline s32 SoundInstance_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A7C480, game::exe::fn::sound::BSP_SoundInstance_Construct, self, {a1, a2, a3, a4}); }
inline bool SoundSample_HasFmodSound(Word self) { return callVia<bool>(k3_00A818C0, game::exe::fn::sound::BSP_SoundSample_HasFmodSound, self); }
inline s32 function_C2DE24(Word a1) { return call<s32>(game::exe::fn::other::fn_C2DE24, 0, {a1}); }
inline s32 function_C2DE2A(Word a1) { return call<s32>(game::exe::fn::other::fn_C2DE2A, 0, {a1}); }
inline s32 function_C2DE30(Word a1) { return call<s32>(game::exe::fn::other::fn_C2DE30, 0, {a1}); }
}
}
