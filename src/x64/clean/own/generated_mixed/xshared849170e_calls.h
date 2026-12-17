// xshared849170e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared849170e_types.h"

namespace game::xshared849170e {
constexpr u32 kTable_CG = game::exe::var::rdata::rdata_D0D31C;   // table of functions
constexpr u32 kTable_StationaryClass = game::exe::var::rdata::rdata_D0BE38;   // table of functions
constexpr u32 kTable_Vt00D0D314 = game::exe::var::rdata::rdata_D0D314;   // table of functions
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_14>& g_E188A8 = global<Ref<Object_14>>(game::exe::var::theGame);
namespace exe {
inline Object_23* operator_new(Word a1) { return call<Object_23*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D30, game::exe::fn::reader::word, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429090, game::exe::fn::other::BSP_BitCursor_WriteSignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, game::exe::fn::message::readHeader, self, {a1}); }
inline s32 STL_UninitializedFillNShipyardNames(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00847210, game::exe::fn::ships::STL_UninitializedFillNShipyardNames_00847210, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_848DE0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00848DE0, game::exe::fn::ships::fn_848DE0, self, {a1, a2, a3, a4}); }
inline Object_10* function_84FA30(Word self, Word a1, Word a2, Word a3) { return callVia<Object_10*>(k3_0084FA30, game::exe::fn::shared::fn_84FA30, self, {a1, a2, a3}); }
inline s32 AlternatingForceEvent_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00873750, game::exe::fn::other::BSP_AlternatingForceEvent_Construct, self, {a1, a2}); }
}
}
