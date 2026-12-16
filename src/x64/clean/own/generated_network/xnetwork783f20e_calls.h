// xnetwork783f20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork783f20e_types.h"

namespace game::xnetwork783f20e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_SessionMessage20 = 0xD03174;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kText__0Ox = 0xD042EC;   // "0Ox"
inline Ref<NetworkConsoleSend>& g_F8ABDC = global<Ref<NetworkConsoleSend>>(0xF8ABDC);
namespace exe {
inline float NetworkConsoleSend_SecondsSinceChannelTimeByIpv4(Word self, Word a1) { return callFloat(0xA3BF50, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionTransport_FlushTargetBuffers(Word self, Word a1) { return callVia<s32>(k3_00783490, 0x783490, self, {a1}); }
inline s32 SessionTransport_SerializeMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_00783C80, 0x783C80, self, {a1, a2}); }
inline s32 SessionTransport_KickPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784B10, 0x784B10, self, {a1, a2}); }
}
}
