// xshared6bb4f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared6bb4f0e_types.h"

namespace game::xshared6bb4f0e {
constexpr u32 kTable_FollowObserverMember = 0xCF8900;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, 0x428D10, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, 0x6CDD70, self); }
inline s32 AirField_Destruct(Word self) { return callVia<s32>(k3_006D3B10, 0x6D3B10, self); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, 0x75B480, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, 0x75B4C0, self, {a1}); }
}
}
