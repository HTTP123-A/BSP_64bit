// xnetwork778590e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork778590e_types.h"

namespace game::xnetwork778590e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_CED548;   // table of functions
constexpr u32 kTable_SessionMessage75 = game::exe::vtable::RoleMessage;   // table of functions
constexpr u32 kTable_SessionMessage79 = game::exe::var::rdata::rdata_D02CCC;   // table of functions
constexpr u32 kTable_SessionMessage97 = game::exe::var::rdata::rdata_D02D1C;   // table of functions
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(game::exe::var::theGame);
inline s32& g_F876B0 = global<s32>(game::exe::var::stepNumber);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_9>& g_F89A54 = global<Ref<Object_9>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_9>& g_F89AA8 = global<Ref<Object_9>>(game::exe::var::data::secondUnitTable);
namespace exe {
inline Object_4* operator_new(Word a1) { return call<Object_4*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_ReadNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_004294F0, game::exe::fn::other::BSP_BitCursor_ReadNumericFloatArray, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_16* UnitGroup_MemberRecordAt(Word self, Word a1) { return callVia<Object_16*>(k3_0070D070, game::exe::fn::unitGroup::memberRecordAt, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, game::exe::fn::message::readHeader, self, {a1}); }
inline s32 Transform_SetIdentity(Word self, Word a1) { return callVia<s32>(k3_0075B500, game::exe::fn::other::BSP_Transform_SetIdentity_0075b500, self, {a1}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, game::exe::fn::planes::sendBySecondWay, self, {a1}); }
inline s32 GamePeerPairs_Reset(Word self) { return callVia<s32>(k3_00778590, game::exe::fn::network::BSP_GamePeerPairs_Reset_00778590, self); }
}
}
