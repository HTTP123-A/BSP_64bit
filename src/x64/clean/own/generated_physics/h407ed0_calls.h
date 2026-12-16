#pragma once
#include "h407ed0_types.h"

namespace game::h407ed0 {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
inline s32& g_109ED14 = global<s32>(game::exe::var::data::data_109ED14);
inline Ref<Ref<Object_1>>& g_109ED18 = global<Ref<Ref<Object_1>>>(game::exe::var::data::data_109ED18);
inline s32& g_109ED1C = global<s32>(game::exe::var::data::data_109ED1C);
inline s32& g_109ED20 = global<s32>(game::exe::var::data::data_109ED20);
inline s32& g_109ED24 = global<s32>(game::exe::var::data::data_109ED24);
namespace exe {
inline Ref<Object_1>* operator_new(Word a1) { return call<Ref<Object_1>*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Mit_PoolAllocator_532_128_PageConstruct(Word eax_, Word edi_) { return callWith<s32>(game::exe::fn::other::Mit_PoolAllocator_532_128_PageConstruct_004085F0, {{&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {}); }
}
}
