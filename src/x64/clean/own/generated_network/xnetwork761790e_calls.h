// xnetwork761790e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork761790e_types.h"

namespace game::xnetwork761790e {
constexpr u32 kTable_SessionMessage = 0xD02C68;   // table of functions
constexpr u32 kTable_SessionMessage109 = 0xD03450;   // table of functions
constexpr u32 kTable_SessionMessage110 = 0xD03464;   // table of functions
constexpr u32 kTable_ShipUnit = 0xD03428;   // table of functions
constexpr u32 kTable_UnitMessage = 0xD03478;   // table of functions
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(0xE188A8);
namespace exe {
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return call<s32>(0x428D30, self, {a1, a2}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429090, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4293F0, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4295C0, self, {a1, a2, a3, a4, a5}); }
inline s32 SessionScalar98_Read(Word self, Word a1) { return callVia<s32>(k3_006D1550, 0x6D1550, self, {a1}); }
inline s32 SessionScalar98_Write(Word self, Word a1) { return callVia<s32>(k3_006D2F20, 0x6D2F20, self, {a1}); }
}
}
