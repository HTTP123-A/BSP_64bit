#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7884d0_types.h"

namespace game::h7884d0 {
constexpr u32 kText_Time = game::exe::var::text::Time;   // "Time;"
inline Ref<Object_10>& g_1090AB0 = global<Ref<Object_10>>(game::exe::var::timer);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline String* NativeString_ConstructFromFloat(Word self, Word a1) { return call<String*>(game::exe::fn::other::BSP_NativeString_ConstructFromFloat, self, {a1}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 NetworkPacketStatistics_FormatTypeColumn(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::network::BSP_NetworkPacketStatistics_FormatTypeColumn, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline String* NetworkPacketStatistics_FormatField(Word self, Word a1, Word a2) { return call<String*>(game::exe::fn::network::BSP_NetworkPacketStatistics_FormatField, self, {a1, a2}); }
}
}
