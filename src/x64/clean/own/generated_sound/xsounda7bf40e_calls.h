// xsounda7bf40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda7bf40e_types.h"

namespace game::xsounda7bf40e {
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_SoundChannel = game::exe::var::rdata::rdata_D5ABF8;   // table of functions
constexpr u32 kTable_SoundClass = game::exe::var::rdata::rdata_D5AC3C;   // table of functions
namespace exe {
inline s32 SoundClassTable_Reserve(Word self, Word a1) { return callVia<s32>(k3_00A7BBE0, game::exe::fn::sound::BSP_SoundClassTable_Reserve, self, {a1}); }
inline s32 SoundInstance_Destruct(Word self) { return callVia<s32>(k3_00A7BD90, game::exe::fn::sound::BSP_SoundInstance_Destruct, self); }
inline s32 SoundEntryArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00A7C080, game::exe::fn::sound::BSP_SoundEntryArray_Reserve, self, {a1}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 function_C2DE0C(Word a1) { return call<s32>(game::exe::fn::other::fn_C2DE0C, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
}
}
