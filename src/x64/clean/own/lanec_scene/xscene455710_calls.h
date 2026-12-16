// xscene455710_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene455710_types.h"

namespace game::xscene455710 {
constexpr u32 kTable_AmmoTypeSubscription = game::exe::var::rdata::rdata_D1B70C;   // table of functions
constexpr u32 kTable_KillSubscription = game::exe::var::rdata::rdata_D1B670;   // table of functions
constexpr u32 kTable_KillSubscription_ = game::exe::var::rdata::rdata_D1B674;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
namespace exe {
inline s32 STL_allocator_allocate(Word self) { return callVia<s32>(k3_00ACEF10, game::exe::fn::other::STL_allocator_allocate_00acef10, self); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_00AD1810, game::exe::fn::other::STL_xlen_throw_00ad1810, 0); }
inline s32 STL_UninitCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00AD1910, game::exe::fn::app::STL_UninitCopy_00ad1910, self, edx_, {a1, a2, a3, a4}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 STL_StringDescriptorVectorTree_DestroySubtree_N28(Word self, Word a1) { return callVia<s32>(k3_00558E60, game::exe::fn::script::STL_StringDescriptorVectorTree_DestroySubtree_N2, self, {a1}); }
inline s32 STL_StringSensitivityTree_DestroySubtree_N2C(Word self, Word a1) { return callVia<s32>(k3_00558ED0, game::exe::fn::other::STL_StringSensitivityTree_DestroySubtree_N2C_005, self, {a1}); }
inline s32 MBombPlatform_RoundCount(Word self) { return callVia<s32>(k3_006E3500, game::exe::fn::planes::roundsIn, self); }
inline s32 function_6E3520(Word self) { return callVia<s32>(k3_006E3520, game::exe::fn::planes::fn_6E3520, self); }
inline s32 function_96B730(Word self, Word a1) { return callVia<s32>(k3_0096B730, game::exe::fn::other::fn_96B730, self, {a1}); }
inline Object_22* function_96BA00() { return callVia<Object_22*>(k3_0096BA00, game::exe::fn::other::fn_96BA00, 0); }
inline Object_23* function_96BA50() { return callVia<Object_23*>(k3_0096BA50, game::exe::fn::other::fn_96BA50, 0); }
}
}
