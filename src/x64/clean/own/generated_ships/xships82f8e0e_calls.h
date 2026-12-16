// xships82f8e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships82f8e0e_types.h"

namespace game::xships82f8e0e {
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 TrafficRecord_Destruct(Word self) { return callVia<s32>(k3_0049F910, game::exe::fn::other::BSP_TrafficRecord_Destruct, self); }
inline s32 ShipIdleRecord_Destruct(Word self) { return callVia<s32>(k3_0082E280, game::exe::fn::ships::BSP_ShipIdleRecord_Destruct, self); }
inline s32 function_82F3C0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0082F3C0, game::exe::fn::ships::fn_82F3C0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_82F4E0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0082F4E0, game::exe::fn::ships::fn_82F4E0, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0082F560, game::exe::fn::other::STL_Vector_InsertN_0082F560, self, {a1, a2, a3, a4}); }
inline s32 STL_Vector_InsertN_82FA00(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0082FA00, game::exe::fn::other::STL_Vector_InsertN_0082FA00, self, {a1, a2, a3, a4}); }
}
}
