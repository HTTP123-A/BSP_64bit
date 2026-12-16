// xweapons864880e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons864880e_types.h"

namespace game::xweapons864880e {
constexpr u32 kTable_DamageableClass = game::exe::var::rdata::rdata_D0E13C;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeString_Duplicate(Word self) { return callVia<s32>(k3_00438E40, game::exe::fn::other::BSP_NativeString_Duplicate, self); }
inline Object_3* std_Tree_Buynode() { return callVia<Object_3*>(k3_00877FA0, game::exe::fn::other::std_Tree_Buynode, 0); }
}
}
