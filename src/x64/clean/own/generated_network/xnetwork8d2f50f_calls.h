// xnetwork8d2f50f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork8d2f50f_types.h"

namespace game::xnetwork8d2f50f {
constexpr u32 kText_BandwithLevels = game::exe::var::text::BandwithLevels;   // "BandwithLevels"
constexpr u32 kText_CaptureSettings = game::exe::var::text::CaptureSettings;   // "CaptureSettings"
constexpr u32 kText_Default = game::exe::var::text::Default;   // "Default"
constexpr u32 kText_DropRatePlayedMinimum = game::exe::var::text::DropRatePlayedMinimum;   // "DropRatePlayedMinimum"
constexpr u32 kText_DropRateSettings = game::exe::var::text::DropRateSettings;   // "DropRateSettings"
constexpr u32 kText_FallbackCapturePower = game::exe::var::text::FallbackCapturePower;   // "FallbackCapturePower"
constexpr u32 kText_HighDropRatePercent = game::exe::var::text::HighDropRatePercent;   // "HighDropRatePercent"
constexpr u32 kText_LatencyLevel = game::exe::var::text::LatencyLevel;   // "LatencyLevel"
constexpr u32 kText_Latency_Max = game::exe::var::text::Latency_Max;   // "Latency_Max"
constexpr u32 kText_Latency_Min = game::exe::var::text::Latency_Min;   // "Latency_Min"
constexpr u32 kText_MenuDIS = game::exe::var::text::MenuDIS;   // "MenuDIS"
constexpr u32 kText_MultiLobbySettings = game::exe::var::text::MultiLobbySettings;   // "MultiLobbySettings"
constexpr u32 kText_Packet_Drop = game::exe::var::text::Packet_Drop;   // "Packet_Drop"
constexpr u32 kText_PingLevelsForLobby = game::exe::var::text::PingLevelsForLobby;   // "PingLevelsForLobby"
constexpr u32 kText_Scripts_datatables_MultiGlobals_lua = game::exe::var::text::Scripts_datatables_MultiGlobals_lua;   // "Scripts\datatables\MultiGlobals.lua"
constexpr u32 kText_Sync_Send_Weight = game::exe::var::text::Sync_Send_Weight;   // "Sync_Send_Weight"
inline Ref<Object_10>& g_E198AC = global<Ref<Object_10>>(game::exe::var::menus::main);
inline u8& g_F88950 = global<u8>(game::exe::var::data::data_F88950);
inline Ref<NetworkConsoleSend>& g_F8ABDC = global<Ref<NetworkConsoleSend>>(game::exe::var::data::data_F8ABDC);
namespace exe {
inline s32 NetworkConsoleSend_SetLatencyProfile(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A3A890, game::exe::fn::network::BSP_NetworkConsoleSend_SetLatencyProfile, self, {a1, a2, a3, a4, a5}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline bool LuaObject_IsBoolean(Word self) { return callVia<bool>(k3_00B66000, game::exe::fn::luaObject::isBoolean, self); }
inline bool LuaObject_IsString(Word self) { return callVia<bool>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline Object_6* LuaObject_GetString(Word self) { return callVia<Object_6*>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline s32 LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<s32>(k3_00B66380, game::exe::fn::luaReference::getIntegerOrDefault, self, {a1}); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline bool LuaObject_IsInteger(Word self) { return callVia<bool>(k3_00B66A60, game::exe::fn::mission::isWhole, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return callVia<s32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaReference*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<s32>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline Object_7* operator_new(Word a1) { return call<Object_7*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 function_BF8417(Word a1) { return callVia<s32>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline Ref<Object_7>* function_5732C0(Word self, Word a1) { return callVia<Ref<Object_7>*>(k3_005732C0, game::exe::fn::network::fn_5732C0, self, {a1}); }
inline s32* function_573410(Word self, Word a1) { return callVia<s32*>(k3_00573410, game::exe::fn::network::fn_573410, self, {a1}); }
inline s32 function_575E80(Word self, Word a1) { return callVia<s32>(k3_00575E80, game::exe::fn::network::fn_575E80, self, {a1}); }
inline s32 function_575FD0(Word self, Word a1) { return callVia<s32>(k3_00575FD0, game::exe::fn::network::fn_575FD0, self, {a1}); }
inline u8* function_5C49C0(Word self, Word a1) { return callVia<u8*>(k3_005C49C0, game::exe::fn::network::fn_5C49C0, self, {a1}); }
inline s32 function_5C6850(Word self, Word a1) { return callVia<s32>(k3_005C6850, game::exe::fn::network::fn_5C6850, self, {a1}); }
}
}
