// xsounda7fd40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda7fd40e_types.h"

namespace game::xsounda7fd40e {
constexpr u32 kFunction_FourVectorRecord_Construct = game::exe::fn::other::BSP_FourVectorRecord_Construct_00432380;
constexpr u32 kFunction_PointerSlot_ConstructNull = game::exe::fn::other::BSP_PointerSlot_ConstructNull_0054d440;
constexpr u32 kFunction_PointerSlot_ConstructNull_ = game::exe::fn::other::BSP_PointerSlot_ConstructNull_004ba0d0;
constexpr u32 kFunction_RefCountedPointerSlot_Destroy = game::exe::fn::other::BSP_RefCountedPointerSlot_Destroy_00524180;
constexpr u32 kFunction_RefCountedPointerSlot_Destroy_ = game::exe::fn::other::BSP_RefCountedPointerSlot_Destroy_004c3810;
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_SoundListenerOwner = game::exe::var::rdata::rdata_D5AEC4;   // table of functions
constexpr u32 kTable_SoundSystem = game::exe::var::rdata::rdata_D5B000;   // table of functions
namespace exe {
inline s32 SoundSystem_RegisterSingletonBase_Provisional(Word self) { return callVia<s32>(k3_00A7B190, game::exe::fn::sound::BSP_SoundSystem_RegisterSingletonBase_Provisiona, self); }
inline s32 SoundListenerTable_Resize(Word self, Word a1) { return callVia<s32>(k3_00A7D910, game::exe::fn::sound::BSP_SoundListenerTable_Resize, self, {a1}); }
inline SoundListenerOwner* SoundListenerOwner_Construct_Provisional(Word self) { return callVia<SoundListenerOwner*>(k3_00A7FD40, game::exe::fn::sound::BSP_SoundListenerOwner_Construct_Provisional, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
}
}
