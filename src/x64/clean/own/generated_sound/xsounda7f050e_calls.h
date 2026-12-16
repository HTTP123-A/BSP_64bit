// xsounda7f050e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda7f050e_types.h"

namespace game::xsounda7f050e {

namespace exe {
inline s32 SoundConfiguredGroup_DestroyStorage(Word self, Word ebx_) { return callWith<s32>(0xA7BFE0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 SoundClassTable_Resize(Word self, Word a1) { return callVia<s32>(k3_00A7C2C0, 0xA7C2C0, self, {a1}); }
inline s32 SoundListenerTable_Reserve(Word self, Word a1) { return call<s32>(0xA7D750, self, {a1}); }
inline s32 SoundConfiguredGroup_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00A7D880, 0xA7D880, self, {a1}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
}
}
