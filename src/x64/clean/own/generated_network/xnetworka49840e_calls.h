// xnetworka49840e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka49840e_types.h"

namespace game::xnetworka49840e {
constexpr u32 kText_FALSE = 0xD24AAC;   // "FALSE"
constexpr u32 kText_Failed_to_start_QoS_listener_error_0x_08 = 0xD24ABC;   // "Failed to start QoS listener, error 0x%08x\n"
constexpr u32 kText_ONLINE_Server_Join_Remote_Player_llx_Inv = 0xD24A6C;   // "  --  ONLINE  --  Server Join Remote Player %llx     Invite %s"
constexpr u32 kText_TRUE = 0xD24AB4;   // "TRUE"
constexpr u32 kText_Warning_Failed_to_stop_QoS_listener_erro = 0xD24AE8;   // "Warning: Failed to stop QoS listener, error 0x%08x\n"
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 XLiveVoice_FindRemoteTalker(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A49340, 0xA49340, self, {a1, a2, a3}); }
inline s32 function_A4D422(Word a1) { return call<s32>(0xA4D422, 0, {a1}); }
inline s32 function_A4D45E(Word a1) { return call<s32>(0xA4D45E, 0, {a1}); }
inline s32 XSessionStart(Word a1, Word a2, Word a3) { return call<s32>(0xA4D50C, 0, {a1, a2, a3}); }
inline s32 XSessionEnd(Word a1, Word a2) { return call<s32>(0xA4D512, 0, {a1, a2}); }
inline s32 XSessionJoinRemote(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA4D518, 0, {a1, a2, a3, a4, a5}); }
inline s32 XNetQosListen(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA4D5F6, 0, {a1, a2, a3, a4, a5}); }
inline s32 XNetQosLookup(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12) { return call<s32>(0xA4D5FC, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4}); }
}
}
