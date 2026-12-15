#pragma once
#include "h4077f0_types.h"

namespace game::h4077f0 {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
inline Lock& g_109EA18 = global<Lock>(0x109EA18);
inline PageList& g_109EA34 = global<PageList>(0x109EA34);
namespace exe {
inline Ref<Object_1>* operator_new(Word a1) { return call<Ref<Object_1>*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline Object_1* Mit_PoolAllocator_36_128_PageConstruct(Word eax_, Word edi_) { return callWith<Object_1*>(0x4084D0, {{&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {}); }
}
}
