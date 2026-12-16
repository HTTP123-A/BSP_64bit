#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7884d0_types.h"

namespace game::h7884d0 {
constexpr u32 kText_Time = 0xD04328;   // "Time;"
inline Ref<Object_10>& g_1090AB0 = global<Ref<Object_10>>(0x1090AB0);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
inline String* NativeString_ConstructFromFloat(Word self, Word a1) { return call<String*>(0x43BDF0, self, {a1}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 NetworkPacketStatistics_FormatTypeColumn(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0x788250, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline String* NetworkPacketStatistics_FormatField(Word self, Word a1, Word a2) { return call<String*>(0x788380, self, {a1, a2}); }
}
}
