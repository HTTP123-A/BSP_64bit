// xnetwork8d2f50f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork8d2f50f_types.h"

namespace game::xnetwork8d2f50f {
constexpr u32 kText_BandwithLevels = 0xD15A30;   // "BandwithLevels"
constexpr u32 kText_CaptureSettings = 0xD159B8;   // "CaptureSettings"
constexpr u32 kText_Default = 0xCE3C5C;   // "Default"
constexpr u32 kText_DropRatePlayedMinimum = 0xD159DC;   // "DropRatePlayedMinimum"
constexpr u32 kText_DropRateSettings = 0xD159F4;   // "DropRateSettings"
constexpr u32 kText_FallbackCapturePower = 0xD159A0;   // "FallbackCapturePower"
constexpr u32 kText_HighDropRatePercent = 0xD159C8;   // "HighDropRatePercent"
constexpr u32 kText_LatencyLevel = 0xD15A78;   // "LatencyLevel"
constexpr u32 kText_Latency_Max = 0xD15A60;   // "Latency_Max"
constexpr u32 kText_Latency_Min = 0xD15A6C;   // "Latency_Min"
constexpr u32 kText_MenuDIS = 0xCF15E0;   // "MenuDIS"
constexpr u32 kText_MultiLobbySettings = 0xD15A08;   // "MultiLobbySettings"
constexpr u32 kText_Packet_Drop = 0xD15A54;   // "Packet_Drop"
constexpr u32 kText_PingLevelsForLobby = 0xD15A1C;   // "PingLevelsForLobby"
constexpr u32 kText_Scripts_datatables_MultiGlobals_lua = 0xD15A88;   // "Scripts\datatables\MultiGlobals.lua"
constexpr u32 kText_Sync_Send_Weight = 0xD15A40;   // "Sync_Send_Weight"
inline Ref<Object_10>& g_E198AC = global<Ref<Object_10>>(0xE198AC);
inline u8& g_F88950 = global<u8>(0xF88950);
inline Ref<NetworkConsoleSend>& g_F8ABDC = global<Ref<NetworkConsoleSend>>(0xF8ABDC);
namespace exe {
inline s32 NetworkConsoleSend_SetLatencyProfile(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA3A890, self, {a1, a2, a3, a4, a5}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline bool LuaObject_IsBoolean(Word self) { return call<bool>(0xB66000, self); }
inline bool LuaObject_IsString(Word self) { return call<bool>(0xB660A0, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline Object_6* LuaObject_GetString(Word self) { return call<Object_6*>(0xB662B0, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline s32 LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<s32>(k3_00B66380, 0xB66380, self, {a1}); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline bool LuaObject_IsInteger(Word self) { return call<bool>(0xB66A60, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return call<s32>(0xB67690, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaReference*>(0xB67800, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return call<s32>(0xB67980, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline Object_7* operator_new(Word a1) { return call<Object_7*>(0xBF55BE, 0, {a1}); }
inline s32 function_BF8417(Word a1) { return call<s32>(0xBF8417, 0, {a1}); }
inline Ref<Object_7>* function_5732C0(Word self, Word a1) { return callVia<Ref<Object_7>*>(k3_005732C0, 0x5732C0, self, {a1}); }
inline s32* function_573410(Word self, Word a1) { return callVia<s32*>(k3_00573410, 0x573410, self, {a1}); }
inline s32 function_575E80(Word self, Word a1) { return callVia<s32>(k3_00575E80, 0x575E80, self, {a1}); }
inline s32 function_575FD0(Word self, Word a1) { return callVia<s32>(k3_00575FD0, 0x575FD0, self, {a1}); }
inline u8* function_5C49C0(Word self, Word a1) { return call<u8*>(0x5C49C0, self, {a1}); }
inline s32 function_5C6850(Word self, Word a1) { return call<s32>(0x5C6850, self, {a1}); }
}
}
