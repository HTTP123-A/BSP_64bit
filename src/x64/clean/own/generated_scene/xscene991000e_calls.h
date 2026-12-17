// xscene991000e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene991000e_types.h"

namespace game::xscene991000e {
constexpr u32 kTable_MoveToTarget = game::exe::var::rdata::rdata_D209C4;   // table of functions
constexpr u32 kTable_StdCodecvt = game::exe::var::rdata::rdata_D1D510;   // table of functions
constexpr u32 kTable_vtable_D1D474 = game::exe::var::rdata::rdata_D1D474;   // table of functions
constexpr u32 kText_ios_base_badbit_set = game::exe::var::text::ios_base_badbit_set;   // "ios_base::badbit set"
constexpr u32 kText_ios_base_eofbit_set = game::exe::var::text::ios_base_eofbit_set;   // "ios_base::eofbit set"
constexpr u32 kText_ios_base_failbit_set = game::exe::var::text::ios_base_failbit_set;   // "ios_base::failbit set"
inline s32& g_F8A2E8 = global<s32>(game::exe::var::data::data_F8A2E8);
namespace exe {
inline s32 function_98DAF0(Word self) { return callVia<s32>(k3_0098DAF0, game::exe::fn::render::fn_98DAF0, self); }
inline s32 function_98E210(Word self, Word a1) { return callVia<s32>(k3_0098E210, game::exe::fn::scene::fn_98E210, self, {a1}); }
inline s32 function_98E250(Word self) { return callVia<s32>(k3_0098E250, game::exe::fn::scene::fn_98E250, self); }
inline s32 function_98FB50(Word self) { return callVia<s32>(k3_0098FB50, game::exe::fn::render::fn_98FB50, self); }
inline s32 std_runtime_error_ctor(Word self, Word a1) { return callVia<s32>(k3_00990910, game::exe::fn::other::std_runtime_error_ctor_00990910, self, {a1}); }
inline s32 std_Locinfo_ctor(Word self, Word a1) { return callVia<s32>(k3_00990B60, game::exe::fn::other::std_Locinfo_ctor_00990b60, self, {a1}); }
inline s32 std_runtime_error_copy_ctor(Word self, Word a1) { return callVia<s32>(k3_00990C20, game::exe::fn::other::std_runtime_error_copy_ctor_00990c20, self, {a1}); }
inline s32 std_ios_base_clear(Word self, Word a1, Word a2) { return callVia<s32>(k3_00991000, game::exe::fn::other::std_ios_base_clear_00991000, self, {a1, a2}); }
inline StdCodecvt* std_facet_ctor(Word self, Word a1) { return callVia<StdCodecvt*>(k3_009916C0, game::exe::fn::other::std_facet_ctor_009916c0, self, {a1}); }
inline Object_8* std_use_facet(Word a1) { return callVia<Object_8*>(k3_00991D60, game::exe::fn::other::std_use_facet_00991d60, 0, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 function_BF5993(Word self, Word a1) { return call<s32>(game::exe::fn::other::fn_BF5993, self, {a1}); }
inline s32 function_BF59B4(Word self) { return call<s32>(game::exe::fn::other::fn_BF59B4, self); }
inline Object_4* function_BF5ACC() { return call<Object_4*>(game::exe::fn::other::fn_BF5ACC, 0); }
inline s32 function_BF5CC2() { return call<s32>(game::exe::fn::other::fn_BF5CC2, 0); }
inline s32 function_BF622C(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::fn_BF622C, 0, {a1, a2, a3}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 LegacySboString_ConstructFromCString(Word self, Word a1) { return callVia<s32>(k3_00407290, game::exe::fn::other::BSP_LegacySboString_ConstructFromCString, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
}
}
