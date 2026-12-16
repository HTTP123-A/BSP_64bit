// xships82f8e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships82f8e0e_types.h"

namespace game::xships82f8e0e {
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 TrafficRecord_Destruct(Word self) { return callVia<s32>(k3_0049F910, 0x49F910, self); }
inline s32 ShipIdleRecord_Destruct(Word self) { return callVia<s32>(k3_0082E280, 0x82E280, self); }
inline s32 function_82F3C0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0082F3C0, 0x82F3C0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_82F4E0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0082F4E0, 0x82F4E0, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x82F560, self, {a1, a2, a3, a4}); }
inline s32 STL_Vector_InsertN_82FA00(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x82FA00, self, {a1, a2, a3, a4}); }
}
}
