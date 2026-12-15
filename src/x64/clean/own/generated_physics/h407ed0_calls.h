#pragma once
#include "h407ed0_types.h"

namespace game::h407ed0 {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
inline s32& g_109ED14 = global<s32>(0x109ED14);
inline Ref<Ref<Object_1>>& g_109ED18 = global<Ref<Ref<Object_1>>>(0x109ED18);
inline s32& g_109ED1C = global<s32>(0x109ED1C);
inline s32& g_109ED20 = global<s32>(0x109ED20);
inline s32& g_109ED24 = global<s32>(0x109ED24);
namespace exe {
inline Ref<Object_1>* operator_new(Word a1) { return call<Ref<Object_1>*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 Mit_PoolAllocator_532_128_PageConstruct(Word eax_, Word edi_) { return callWith<s32>(0x4085F0, {{&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {}); }
}
}
