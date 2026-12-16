// xsounda816b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda816b0e_types.h"

namespace game::xsounda816b0e {
constexpr u32 kFunction_RefCountedPointerSlot_Destroy = 0x4C3810;
constexpr u32 kFunction_RefCountedPointerSlot_Destroy_ = 0x524180;
constexpr u32 kTable_SoundSystem = 0xD5B000;   // table of functions
namespace exe {
inline s32 SoundSystemDsps_Resize_Provisional(Word self, Word a1) { return call<s32>(0xA7A980, self, {a1}); }
inline s32 SoundManager_UnregisterSingletonDestructor(Word self) { return call<s32>(0xA7B230, self); }
inline s32 SoundEntryArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00A7C1C0, 0xA7C1C0, self, {a1}); }
inline s32 SoundClassTable_Resize(Word self, Word a1) { return callVia<s32>(k3_00A7C2C0, 0xA7C2C0, self, {a1}); }
inline s32 SoundConfiguredGroups_Resize_Provisional(Word self, Word a1) { return callVia<s32>(k3_00A7F240, 0xA7F240, self, {a1}); }
inline s32 SoundConfiguredTypes_Resize_Provisional(Word self, Word a1) { return callVia<s32>(k3_00A7FCC0, 0xA7FCC0, self, {a1}); }
inline s32 SoundListenerOwner_Destroy(Word self, Word ebx_) { return callWith<s32>(0xA7FE00, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
}
}
