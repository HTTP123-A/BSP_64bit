#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h789560_types.h"

namespace game::h789560 {
constexpr u32 kImport_GetSystemTime = 0xCE226C;   // import
constexpr u32 kText_client = 0xD0434C;   // "_client"
constexpr u32 kText_csv = 0xD04344;   // ".csv"
constexpr u32 kText_ns = 0xD04338;   // "ns_"
constexpr u32 kText_recv = 0xD04330;   // "_recv_"
constexpr u32 kText_send = 0xD0433C;   // "_send_"
constexpr u32 kText_server = 0xD04354;   // "_server"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
inline Ref<Object_11>& g_1090AB0 = global<Ref<Object_11>>(0x1090AB0);
inline Ref<Object_7>& g_109CEEC = global<Ref<Object_7>>(0x109CEEC);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
inline s32 NetworkPacketStatistics_WriteCsvRow(Word self) { return call<s32>(0x7884D0, self); }
}
}
