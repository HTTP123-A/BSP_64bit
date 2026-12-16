#pragma once
#include "h4077f0_types.h"

namespace game::h4077f0 {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
inline Lock& g_109EA18 = global<Lock>(game::exe::var::data::data_109EA18);
inline PageList& g_109EA34 = global<PageList>(game::exe::var::data::data_109EA34);
namespace exe {
inline Ref<Object_1>* operator_new(Word a1) { return call<Ref<Object_1>*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline Object_1* Mit_PoolAllocator_36_128_PageConstruct(Word eax_, Word edi_) { return callWith<Object_1*>(game::exe::fn::other::Mit_PoolAllocator_36_128_PageConstruct_004084D0, {{&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {}); }
}
}
