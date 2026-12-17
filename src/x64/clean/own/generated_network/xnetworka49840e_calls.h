// xnetworka49840e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka49840e_types.h"

namespace game::xnetworka49840e {
constexpr u32 kText_FALSE = game::exe::var::text::FALSE_;   // "FALSE"
constexpr u32 kText_Failed_to_start_QoS_listener_error_0x_08 = game::exe::var::rdata::rdata_D24ABC;   // "Failed to start QoS listener, error 0x%08x\n"
constexpr u32 kText_ONLINE_Server_Join_Remote_Player_llx_Inv = game::exe::var::text::ONLINE_Server_Join_Remote_Player_llx_Inv;   // "  --  ONLINE  --  Server Join Remote Player %llx     Invite %s"
constexpr u32 kText_TRUE = game::exe::var::text::TRUE_;   // "TRUE"
constexpr u32 kText_Warning_Failed_to_stop_QoS_listener_erro = game::exe::var::rdata::rdata_D24AE8;   // "Warning: Failed to stop QoS listener, error 0x%08x\n"
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 XLiveVoice_FindRemoteTalker(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A49340, game::exe::fn::sound::BSP_XLiveVoice_FindRemoteTalker, self, {a1, a2, a3}); }
inline s32 function_A4D422(Word a1) { return callVia<s32>(k3_00A4D422, game::exe::fn::network::fn_A4D422, 0, {a1}); }
inline s32 function_A4D45E(Word a1) { return callVia<s32>(k3_00A4D45E, game::exe::fn::network::fn_A4D45E, 0, {a1}); }
inline s32 XSessionStart(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D50C, game::exe::fn::network::XSessionStart, 0, {a1, a2, a3}); }
inline s32 XSessionEnd(Word a1, Word a2) { return callVia<s32>(k3_00A4D512, game::exe::fn::network::XSessionEnd, 0, {a1, a2}); }
inline s32 XSessionJoinRemote(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A4D518, game::exe::fn::network::XSessionJoinRemote, 0, {a1, a2, a3, a4, a5}); }
inline s32 XNetQosListen(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A4D5F6, game::exe::fn::other::XNetQosListen, 0, {a1, a2, a3, a4, a5}); }
inline s32 XNetQosLookup(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12) { return callVia<s32>(k3_00A4D5FC, game::exe::fn::other::XNetQosLookup, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4}); }
}
}
