// xnetwork761790e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork761790e_types.h"

namespace game::xnetwork761790e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D02C68;   // table of functions
constexpr u32 kTable_SessionMessage109 = game::exe::vtable::SteeringFreeNote;   // table of functions
constexpr u32 kTable_SessionMessage110 = game::exe::vtable::EngineFreeNote;   // table of functions
constexpr u32 kTable_ShipUnit = game::exe::vtable::SteeringJamNote;   // table of functions
constexpr u32 kTable_UnitMessage = game::exe::vtable::RepairPointsMessage;   // table of functions
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(game::exe::var::theGame);
namespace exe {
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D30, game::exe::fn::reader::word, self, {a1, a2}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429090, game::exe::fn::other::BSP_BitCursor_WriteSignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004293F0, game::exe::fn::reader::float32, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004295C0, game::exe::fn::other::BSP_BitCursor_WriteNumericFloat, self, {a1, a2, a3, a4, a5}); }
inline s32 SessionScalar98_Read(Word self, Word a1) { return callVia<s32>(k3_006D1550, game::exe::fn::network::BSP_SessionScalar98_Read, self, {a1}); }
inline s32 SessionScalar98_Write(Word self, Word a1) { return callVia<s32>(k3_006D2F20, game::exe::fn::network::BSP_SessionScalar98_Write, self, {a1}); }
}
}
