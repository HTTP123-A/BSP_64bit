// xphysics401c20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xphysics401c20e_types.h"

namespace game::xphysics401c20e {
constexpr u32 kImport_DeleteCriticalSection = game::exe::var::scene::endLock;   // import
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_InitializeCriticalSection = game::exe::var::scene::startLock;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_allocator_list_elem_Mit = game::exe::var::scene::poolBase;   // table of functions
constexpr u32 kText__0 = game::exe::var::rdata::rdata_D7A1EC;   // "0~@"
inline s32& g_CE2210 = global<s32>(game::exe::var::imports::leaveCriticalSection);
inline Ref<Object_9>& g_E188B4 = global<Ref<Object_9>>(game::exe::var::scene::newestPool);
inline s32& g_109ECF0 = global<s32>(game::exe::var::data::data_109ECF0);
inline Ref<Object_10>& g_109ECF4 = global<Ref<Object_10>>(game::exe::var::data::data_109ECF4);
inline Ref<Object_9>& g_109ECF8 = global<Ref<Object_9>>(game::exe::var::data::data_109ECF8);
inline s32& g_109ED14 = global<s32>(game::exe::var::data::data_109ED14);
inline Ref<Ref<Object_11>>& g_109ED18 = global<Ref<Ref<Object_11>>>(game::exe::var::data::data_109ED18);
inline s32& g_109ED1C = global<s32>(game::exe::var::data::data_109ED1C);
inline s32& g_109ED20 = global<s32>(game::exe::var::data::data_109ED20);
inline s32& g_109ED24 = global<s32>(game::exe::var::data::data_109ED24);
namespace exe {
inline Ref<Object_11>* operator_new(Word a1) { return call<Ref<Object_11>*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 DYN_TaskManager_Destroy(Word a1) { return callVia<s32>(k3_00C40FF0, game::exe::fn::ai::DYN_TaskManager_Destroy_00C40FF0, 0, {a1}); }
inline s32 Dyn_CollisionSystem_IntersectPairRange(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::other::Dyn_CollisionSystem_IntersectPairRange, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 Mit_PoolAllocator_532_128_PageConstruct(Word eax_, Word edi_) { return callWith<s32>(game::exe::fn::other::Mit_PoolAllocator_532_128_PageConstruct_004085F0, {{&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {}); }
}
}
