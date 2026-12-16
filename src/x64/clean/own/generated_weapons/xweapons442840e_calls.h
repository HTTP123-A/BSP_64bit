// xweapons442840e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons442840e_types.h"

namespace game::xweapons442840e {
constexpr u32 kText_D = game::exe::var::rdata::rdata_CE4530;   // " (D"
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
namespace exe {
inline Object_4* operator_new(Word a1) { return call<Object_4*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_442310(Word self, Word a1) { return callVia<s32>(k3_00442310, game::exe::fn::other::fn_442310, self, {a1}); }
inline s32 GunRecord_Construct(Word self) { return callVia<s32>(k3_004427A0, game::exe::fn::weapons::BSP_GunRecord_Construct, self); }
inline GunRecord* GunRecord_CopyConstruct(Word self, Word a1) { return callVia<GunRecord*>(k3_00442840, game::exe::fn::weapons::BSP_GunRecord_CopyConstruct, self, {a1}); }
inline s32 GunRecordArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00442940, game::exe::fn::weapons::BSP_GunRecordArray_Reserve, self, {a1}); }
}
}
