#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7884d0_types.h"

namespace game::h7884d0 {
constexpr u32 kText_Time = game::exe::var::text::Time;   // "Time;"
inline Ref<Object_10>& g_1090AB0 = global<Ref<Object_10>>(game::exe::var::timer);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline String* NativeString_ConstructFromFloat(Word self, Word a1) { return callVia<String*>(k3_0043BDF0, game::exe::fn::other::BSP_NativeString_ConstructFromFloat, self, {a1}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 NetworkPacketStatistics_FormatTypeColumn(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::network::BSP_NetworkPacketStatistics_FormatTypeColumn, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline String* NetworkPacketStatistics_FormatField(Word self, Word a1, Word a2) { return callVia<String*>(k3_00788380, game::exe::fn::network::BSP_NetworkPacketStatistics_FormatField, self, {a1, a2}); }
}
}
