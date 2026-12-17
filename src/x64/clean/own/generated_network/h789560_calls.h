#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h789560_types.h"

namespace game::h789560 {
constexpr u32 kImport_GetSystemTime = game::exe::var::imports::systemTime;   // import
constexpr u32 kText_client = game::exe::var::text::client;   // "_client"
constexpr u32 kText_csv = game::exe::var::text::csv;   // ".csv"
constexpr u32 kText_ns = game::exe::var::text::ns;   // "ns_"
constexpr u32 kText_recv = game::exe::var::text::recv;   // "_recv_"
constexpr u32 kText_send = game::exe::var::text::send;   // "_send_"
constexpr u32 kText_server = game::exe::var::text::server;   // "_server"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
inline Ref<Object_11>& g_1090AB0 = global<Ref<Object_11>>(game::exe::var::timer);
inline Ref<Object_7>& g_109CEEC = global<Ref<Object_7>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline s32 NetworkPacketStatistics_WriteCsvRow(Word self) { return callVia<s32>(k3_007884D0, game::exe::fn::network::BSP_NetworkPacketStatistics_WriteCsvRow, self); }
}
}
