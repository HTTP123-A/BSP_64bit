// xnetwork758b90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork758b90e_types.h"

namespace game::xnetwork758b90e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D01870;   // table of functions
constexpr u32 kTable_SessionMessage75 = game::exe::vtable::RoleMessage;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_D0189C;   // table of functions
constexpr u32 kTable_SessionMessage__ = game::exe::var::rdata::rdata_CF8EB8;   // table of functions
constexpr u32 kTable_SessionMessage___ = game::exe::var::rdata::rdata_CFF8E8;   // table of functions
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_6>& g_F89A54 = global<Ref<Object_6>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_5>& g_F89AA8 = global<Ref<Object_5>>(game::exe::var::data::secondUnitTable);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428E30, game::exe::fn::reader::bits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429120, game::exe::fn::other::BSP_BitCursor_WriteWordBits, self, {a1, a2}); }
inline s32 AirOpsStockSnapshot_Capture(Word self, Word a1) { return callVia<s32>(k3_006CC800, game::exe::fn::other::BSP_AirOpsStockSnapshot_Capture, self, {a1}); }
inline s32 AirOpsStockSnapshot_Write(Word self, Word a1) { return callVia<s32>(k3_006D44F0, game::exe::fn::other::BSP_AirOpsStockSnapshot_Write, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, game::exe::fn::message::readHeader, self, {a1}); }
inline s32 SessionMessage_SHIP_CREATE_ConstructForRead(Word self) { return callVia<s32>(k3_0080E2C0, game::exe::fn::ships::BSP_SessionMessage_SHIP_CREATE_ConstructForRead, self); }
inline s32 SessionMessage_SHIP_CREATE_Destruct(Word self) { return callVia<s32>(k3_0080E380, game::exe::fn::ships::BSP_SessionMessage_SHIP_CREATE_Destruct, self); }
inline s32 SessionMessage_SHIP_CREATE_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00813A20, game::exe::fn::ships::BSP_SessionMessage_SHIP_CREATE_Construct, self, {a1, a2, a3}); }
inline s32 SessionMessage_SHIP_CREATE_Write(Word self, Word a1) { return callVia<s32>(k3_00813B10, game::exe::fn::ships::BSP_SessionMessage_SHIP_CREATE_Write, self, {a1}); }
}
}
