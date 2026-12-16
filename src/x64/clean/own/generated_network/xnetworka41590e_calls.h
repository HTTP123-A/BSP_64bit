// xnetworka41590e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka41590e_types.h"

namespace game::xnetworka41590e {
constexpr u32 kTable_CG = 0xCEED00;   // table of functions
constexpr u32 kTable_MNetworkClientXLive = 0xD24448;   // table of functions
constexpr u32 kTable_MNetworkClientXLive_ = 0xD2441C;   // table of functions
constexpr u32 kTable_MNetworkServerXLive = 0xD24390;   // table of functions
constexpr u32 kTable_MNetworkServerXLive_ = 0xD243C0;   // table of functions
constexpr u32 kTable_MNetworkServerXLive__ = 0xD243EC;   // table of functions
constexpr u32 kTable_Session = 0xD03860;   // table of functions
constexpr u32 kText_x_x_x_x_x_x_x_x_Unregister_Key_by_MNetwo = 0xD24580;   // "%x%x%x%x%x%x%x%x Unregister Key by MNetworkClientXLive::DisconnectFromServerInner()"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
inline u32& g_F88A34 = global<u32>(0xF88A34);
inline s32& g_F88A38 = global<s32>(0xF88A38);
inline Ref<Object_4>& g_F8A2FC = global<Ref<Object_4>>(0xF8A2FC);
inline Ref<Object_21>& g_F8ABE8 = global<Ref<Object_21>>(0xF8ABE8);
namespace exe {
inline s32 function_4254B0_9(Word eax_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline s32 SessionTransport_EnqueueDirect(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A39120, 0xA39120, self, {a1, a2, a3, a4}); }
inline s32 SessionTransport_EnqueueNormal(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A39160, 0xA39160, self, {a1, a2, a3, a4}); }
inline s32 cNetworkClient_DisconnectFromServer(Word self) { return call<s32>(0xA39DC0, self); }
inline s32 cNetworkClient_Destruct(Word self) { return callVia<s32>(k3_00A39E30, 0xA39E30, self); }
inline bool cNetworkClient_Open(Word self, Word a1) { return call<bool>(0xA39F70, self, {a1}); }
inline bool cNetworkServer_Open(Word self, Word a1, Word a2) { return callVia<bool>(k3_00A3D480, 0xA3D480, self, {a1, a2}); }
inline s32 cNetworkServer_Construct(Word self) { return callVia<s32>(k3_00A3DC80, 0xA3DC80, self); }
inline Object_17* MNetworkClientXLive_Construct(Word self, Word a1) { return callVia<Object_17*>(k3_00A414D0, 0xA414D0, self, {a1}); }
inline s32 function_A4D488(Word a1) { return call<s32>(0xA4D488, 0, {a1}); }
inline s32 function_A4D48E(Word a1, Word a2, Word a3) { return call<s32>(0xA4D48E, 0, {a1, a2, a3}); }
inline s32 function_A4D494(Word a1) { return call<s32>(0xA4D494, 0, {a1}); }
inline s32 strncpy(Word a1, Word a2, Word a3) { return call<s32>(0xBF9280, 0, {a1, a2, a3}); }
inline s32 function_4254B0(Word eax_) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {}); }
inline s32 SessionTarget_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_007839D0, 0x7839D0, self, {a1, a2}); }
inline s32 MNetworkClient_Destruct(Word self) { return callVia<s32>(k3_00784D60, 0x784D60, self); }
inline s32 MNetwork_Construct(Word self, Word a1) { return call<s32>(0x784F90, self, {a1}); }
inline s32 MNetworkClient_ClearHostLists(Word self) { return callVia<s32>(k3_00785170, 0x785170, self); }
inline s32 MNetwork_QueueIncomingPeer(Word self, Word a1) { return callVia<s32>(k3_00785790, 0x785790, self, {a1}); }
inline s32 GameSettings_GetLanguageName(Word self) { return callVia<s32>(k3_008D4870, 0x8D4870, self); }
}
}
