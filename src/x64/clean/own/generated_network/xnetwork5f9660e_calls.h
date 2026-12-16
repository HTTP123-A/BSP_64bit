// xnetwork5f9660e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5f9660e_types.h"

namespace game::xnetwork5f9660e {
constexpr u32 kTable_SessionMessage148 = 0xCF5C4C;   // table of functions
constexpr u32 kTable_SessionMessage160 = 0xCF5C38;   // table of functions
constexpr u32 kTable_SessionMessage161 = 0xCF61FC;   // table of functions
constexpr u32 kTable_SessionMessage81 = 0xCF3BA4;   // table of functions
namespace exe {
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return call<s32>(0x428D30, self, {a1, a2}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429090, self, {a1, a2}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, 0x75B480, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, 0x75B4C0, self, {a1}); }
}
}
