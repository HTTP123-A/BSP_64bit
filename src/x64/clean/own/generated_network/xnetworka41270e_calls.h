// xnetworka41270e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka41270e_types.h"

namespace game::xnetworka41270e {
constexpr u32 kTable_MNetworkClientXLive = 0xD24448;   // table of functions
constexpr u32 kTable_MNetworkClientXLive_ = 0xD2441C;   // table of functions
constexpr u32 kTable_MNetworkServerXLive = 0xD24390;   // table of functions
constexpr u32 kTable_MNetworkServerXLive_ = 0xD243EC;   // table of functions
constexpr u32 kTable_MNetworkServerXLive__ = 0xD243C0;   // table of functions
constexpr u32 kTable_Session = 0xD03860;   // table of functions
constexpr u32 kTable_SessionSearchResult = 0xCEED04;   // table of functions
inline Ref<NetworkConsoleSend>& g_F8ABDC = global<Ref<NetworkConsoleSend>>(0xF8ABDC);
namespace exe {
inline s32 cNetworkClient_Construct(Word self) { return callVia<s32>(k3_00A39570, 0xA39570, self); }
inline s32 cNetworkClient_Update(Word self, Word a1) { return callVia<s32>(k3_00A39D10, 0xA39D10, self, {a1}); }
inline s32 NetworkConsoleSend_RequestDisconnectByIpv4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A3BBB0, 0xA3BBB0, self, {a1, a2}); }
inline float NetworkConsoleSend_EstimateLatencyByIpv4(Word self, Word a1, Word a2) { return callFloatVia(k3_00A3BDA0, 0xA3BDA0, self, {a1, a2}); }
inline float NetworkConsoleSend_GetProfileValueByIpv4(Word self, Word a1) { return callFloatVia(k3_00A3BE60, 0xA3BE60, self, {a1}); }
inline s32 NetworkConsoleSend_GetPendingCountByIpv4(Word self, Word a1) { return callVia<s32>(k3_00A3BEE0, 0xA3BEE0, self, {a1}); }
inline s32 cNetworkServer_Destruct(Word self) { return callVia<s32>(k3_00A3DCF0, 0xA3DCF0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 SessionTarget_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_007839D0, 0x7839D0, self, {a1, a2}); }
inline s32 MNetwork_Destruct(Word self) { return call<s32>(0x7844E0, self); }
inline s32 MNetworkClient_Construct(Word self, Word a1) { return callVia<s32>(k3_00785B80, 0x785B80, self, {a1}); }
inline s32 MNetwork_AppendPeer(Word self, Word a1) { return callVia<s32>(k3_00785C10, 0x785C10, self, {a1}); }
}
}
