// xshared4010e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared4010e0e_types.h"

namespace game::xshared4010e0e {
constexpr u32 kImport_DeleteCriticalSection = game::exe::var::scene::endLock;   // import
constexpr u32 kImport_InitializeCriticalSection = game::exe::var::scene::startLock;   // import
constexpr u32 kTable_Shape_Dyn = game::exe::vtable::HullBase;   // table of functions
constexpr u32 kTable_allocator_list_elem_Mit = game::exe::var::scene::poolBase;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kText_Pw = game::exe::var::text::Pw;   // "Pw@"
inline s32& g_CE2210 = global<s32>(game::exe::var::imports::leaveCriticalSection);
inline Ref<Object_6>& g_E188B4 = global<Ref<Object_6>>(game::exe::var::scene::newestPool);
inline s32& g_109EA0C = global<s32>(game::exe::var::data::data_109EA0C);
inline Ref<Object_5>& g_109EA10 = global<Ref<Object_5>>(game::exe::var::data::data_109EA10);
inline Ref<Object_6>& g_109EA14 = global<Ref<Object_6>>(game::exe::var::data::data_109EA14);
inline s32& g_109EA30 = global<s32>(game::exe::var::data::data_109EA30);
inline Ref<s32>& g_109EA34 = global<Ref<s32>>(game::exe::var::data::data_109EA34);
inline u32& g_109EA38 = global<u32>(game::exe::var::data::data_109EA38);
inline s32& g_109EA3C = global<s32>(game::exe::var::data::data_109EA3C);
inline s32& g_109EA40 = global<s32>(game::exe::var::data::data_109EA40);
namespace exe {
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 function_BF5695(Word ebp_) { return callWith<s32>(game::exe::fn::crt::stringTooLong, {{&Cpu::ebp, ebp_}}, {}); }
inline s32 function_BF56D4(Word ebp_) { return callWith<s32>(game::exe::fn::crt::invalidStringPosition, {{&Cpu::ebp, ebp_}}, {}); }
inline s32 AllocatorExceptionBase_Cleanup(Word self) { return callVia<s32>(k3_00BF6454, game::exe::fn::other::BSP_AllocatorExceptionBase_Cleanup, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF672C(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF672C, game::exe::fn::other::fn_BF672C, 0, {a1, a2, a3, a4}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 LegacySboString_Erase(Word self, Word a1, Word a2) { return callVia<s32>(k3_004087F0, game::exe::fn::other::BSP_LegacySboString_Erase, self, {a1, a2}); }
inline s32 LegacySboString_GrowAllocation(Word self, Word a1, Word a2) { return callVia<s32>(k3_004089E0, game::exe::fn::other::BSP_LegacySboString_GrowAllocation, self, {a1, a2}); }
}
}
