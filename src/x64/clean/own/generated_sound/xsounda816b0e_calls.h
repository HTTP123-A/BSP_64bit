// xsounda816b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda816b0e_types.h"

namespace game::xsounda816b0e {
constexpr u32 kFunction_RefCountedPointerSlot_Destroy = game::exe::fn::other::BSP_RefCountedPointerSlot_Destroy_004c3810;
constexpr u32 kFunction_RefCountedPointerSlot_Destroy_ = game::exe::fn::other::BSP_RefCountedPointerSlot_Destroy_00524180;
constexpr u32 kTable_SoundSystem = game::exe::var::rdata::rdata_D5B000;   // table of functions
namespace exe {
inline s32 SoundSystemDsps_Resize_Provisional(Word self, Word a1) { return callVia<s32>(k3_00A7A980, game::exe::fn::sound::BSP_SoundSystemDsps_Resize_Provisional, self, {a1}); }
inline s32 SoundManager_UnregisterSingletonDestructor(Word self) { return callVia<s32>(k3_00A7B230, game::exe::fn::sound::BSP_SoundManager_UnregisterSingletonDestructor, self); }
inline s32 SoundEntryArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00A7C1C0, game::exe::fn::sound::BSP_SoundEntryArray_Resize, self, {a1}); }
inline s32 SoundClassTable_Resize(Word self, Word a1) { return callVia<s32>(k3_00A7C2C0, game::exe::fn::sound::BSP_SoundClassTable_Resize, self, {a1}); }
inline s32 SoundConfiguredGroups_Resize_Provisional(Word self, Word a1) { return callVia<s32>(k3_00A7F240, game::exe::fn::sound::BSP_SoundConfiguredGroups_Resize_Provisional, self, {a1}); }
inline s32 SoundConfiguredTypes_Resize_Provisional(Word self, Word a1) { return callVia<s32>(k3_00A7FCC0, game::exe::fn::sound::BSP_SoundConfiguredTypes_Resize_Provisional, self, {a1}); }
inline s32 SoundListenerOwner_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::sound::BSP_SoundListenerOwner_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
}
}
