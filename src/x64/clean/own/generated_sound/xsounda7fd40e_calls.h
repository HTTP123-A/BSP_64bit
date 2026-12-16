// xsounda7fd40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda7fd40e_types.h"

namespace game::xsounda7fd40e {
constexpr u32 kFunction_FourVectorRecord_Construct = 0x432380;
constexpr u32 kFunction_PointerSlot_ConstructNull = 0x54D440;
constexpr u32 kFunction_PointerSlot_ConstructNull_ = 0x4BA0D0;
constexpr u32 kFunction_RefCountedPointerSlot_Destroy = 0x524180;
constexpr u32 kFunction_RefCountedPointerSlot_Destroy_ = 0x4C3810;
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_SoundListenerOwner = 0xD5AEC4;   // table of functions
constexpr u32 kTable_SoundSystem = 0xD5B000;   // table of functions
namespace exe {
inline s32 SoundSystem_RegisterSingletonBase_Provisional(Word self) { return call<s32>(0xA7B190, self); }
inline s32 SoundListenerTable_Resize(Word self, Word a1) { return callVia<s32>(k3_00A7D910, 0xA7D910, self, {a1}); }
inline SoundListenerOwner* SoundListenerOwner_Construct_Provisional(Word self) { return callVia<SoundListenerOwner*>(k3_00A7FD40, 0xA7FD40, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
}
}
