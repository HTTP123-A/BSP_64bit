// xnetworka4aed0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka4aed0e_types.h"

namespace game::xnetworka4aed0e {
constexpr u32 kImport_xlive_1082 = 0xCE2678;   // import
constexpr u32 kText_Failed_to_start_QoS_listener_error_0x_08 = 0xD24ABC;   // "Failed to start QoS listener, error 0x%08x\n"
constexpr u32 kText_MatchMaking_Query_ID_s = 0xD24C3C;   // "MatchMaking Query ID %s"
constexpr u32 kText_ONLINE_Server_Remove_Local = 0xD24BE0;   // "  --  ONLINE  --  Server Remove Local"
constexpr u32 kText_ONLINE_Server_Remove_Remote_Player_llx = 0xD24C08;   // "  --  ONLINE  --  Server Remove Remote Player %llx"
inline s32& g_E0E3F0 = global<s32>(0xE0E3F0);
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
inline Ref<Object_7>& g_F8A2FC = global<Ref<Object_7>>(0xF8A2FC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
inline s32& g_F8AC08 = global<s32>(0xF8AC08);
inline s32& g_F8AC0C = global<s32>(0xF8AC0C);
inline s32& g_F8AC10 = global<s32>(0xF8AC10);
inline s32& g_F8AC14 = global<s32>(0xF8AC14);
inline s32& g_F8AC20 = global<s32>(0xF8AC20);
inline u8& g_F8AC28 = global<u8>(0xF8AC28);
inline s32& g_F8AC30 = global<s32>(0xF8AC30);
inline s32& g_F8AC34 = global<s32>(0xF8AC34);
inline s32& g_F8AEFC = global<s32>(0xF8AEFC);
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 function_4254B0_3(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, 0xA3EAC0, self); }
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, 0xA3EB00, self); return bothWords(); }
inline s32 XLiveSession_FlagRestart_Provisional(Word self) { return callVia<s32>(k3_00A49A00, 0xA49A00, self); }
inline s32 XLiveSession_StopQosListen(Word self) { return callVia<s32>(k3_00A49C80, 0xA49C80, self); }
inline s32 XLiveSession_TerminateXNet(Word self) { return callVia<s32>(k3_00A4A790, 0xA4A790, self); }
inline s32 XLiveSession_JoinLocalPlayer(Word self) { return call<s32>(0xA4AE70, self); }
inline s32 XLiveSession_LeaveLocalPlayer(Word self) { return call<s32>(0xA4AED0, self); }
inline s32 XLiveSession_CompleteDelete(Word self) { return callVia<s32>(k3_00A4AF20, 0xA4AF20, self); }
inline s32 XLiveMatchmaking_CancelSearch(Word self) { return callVia<s32>(k3_00A4AF70, 0xA4AF70, self); }
inline s32 XLiveSession_CompleteCreate(Word self) { return callVia<s32>(k3_00A4B030, 0xA4B030, self); }
inline s32 XLiveMatchmaking_Reset(Word self) { return callVia<s32>(k3_00A4B250, 0xA4B250, self); }
inline s32 function_A4D416(Word a1) { return call<s32>(0xA4D416, 0, {a1}); }
inline s32 function_A4D422(Word a1) { return call<s32>(0xA4D422, 0, {a1}); }
inline s32 function_A4D42E(Word a1, Word a2, Word a3) { return call<s32>(0xA4D42E, 0, {a1, a2, a3}); }
inline s32 function_A4D45E(Word a1) { return call<s32>(0xA4D45E, 0, {a1}); }
inline s32 function_A4D4A6(Word a1) { return call<s32>(0xA4D4A6, 0, {a1}); }
inline s32 XSessionLeaveLocal(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA4D530, 0, {a1, a2, a3, a4}); }
inline s32 XSessionLeaveRemote(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA4D536, 0, {a1, a2, a3, a4}); }
inline s32 XNetQosListen(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA4D5F6, 0, {a1, a2, a3, a4, a5}); }
inline s32 XSessionSearchEx(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return call<s32>(0xA4D608, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, 0x425E10, self, {a1}); }
inline bool NativeString_MatchesAtOffset(Word self, Word a1, Word a2) { return callVia<bool>(k3_0043E9A0, 0x43E9A0, self, {a1, a2}); }
}
}
