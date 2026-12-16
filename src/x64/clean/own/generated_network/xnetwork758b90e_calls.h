// xnetwork758b90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork758b90e_types.h"

namespace game::xnetwork758b90e {
constexpr u32 kTable_SessionMessage = 0xD01870;   // table of functions
constexpr u32 kTable_SessionMessage75 = 0xD02C90;   // table of functions
constexpr u32 kTable_SessionMessage_ = 0xD0189C;   // table of functions
constexpr u32 kTable_SessionMessage__ = 0xCF8EB8;   // table of functions
constexpr u32 kTable_SessionMessage___ = 0xCFF8E8;   // table of functions
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_6>& g_F89A54 = global<Ref<Object_6>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_5>& g_F89AA8 = global<Ref<Object_5>>(0xF89AA8);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return call<s32>(0x428E30, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return call<s32>(0x429120, self, {a1, a2}); }
inline s32 AirOpsStockSnapshot_Capture(Word self, Word a1) { return callVia<s32>(k3_006CC800, 0x6CC800, self, {a1}); }
inline s32 AirOpsStockSnapshot_Write(Word self, Word a1) { return callVia<s32>(k3_006D44F0, 0x6D44F0, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, 0x75B480, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, 0x75B4C0, self, {a1}); }
inline s32 SessionMessage_SHIP_CREATE_ConstructForRead(Word self) { return callVia<s32>(k3_0080E2C0, 0x80E2C0, self); }
inline s32 SessionMessage_SHIP_CREATE_Destruct(Word self) { return callVia<s32>(k3_0080E380, 0x80E380, self); }
inline s32 SessionMessage_SHIP_CREATE_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00813A20, 0x813A20, self, {a1, a2, a3}); }
inline s32 SessionMessage_SHIP_CREATE_Write(Word self, Word a1) { return callVia<s32>(k3_00813B10, 0x813B10, self, {a1}); }
}
}
