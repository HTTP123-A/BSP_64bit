// xscene455710_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene455710_types.h"

namespace game::xscene455710 {
constexpr u32 kTable_AmmoTypeSubscription = 0xD1B70C;   // table of functions
constexpr u32 kTable_KillSubscription = 0xD1B670;   // table of functions
constexpr u32 kTable_KillSubscription_ = 0xD1B674;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
namespace exe {
inline s32 STL_allocator_allocate(Word self) { return call<s32>(0xACEF10, self); }
inline s32 STL_xlen_throw() { return call<s32>(0xAD1810, 0); }
inline s32 STL_UninitCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xAD1910, self, edx_, {a1, a2, a3, a4}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 STL_StringDescriptorVectorTree_DestroySubtree_N28(Word self, Word a1) { return call<s32>(0x558E60, self, {a1}); }
inline s32 STL_StringSensitivityTree_DestroySubtree_N2C(Word self, Word a1) { return call<s32>(0x558ED0, self, {a1}); }
inline s32 MBombPlatform_RoundCount(Word self) { return callVia<s32>(k3_006E3500, 0x6E3500, self); }
inline s32 function_6E3520(Word self) { return callVia<s32>(k3_006E3520, 0x6E3520, self); }
inline s32 function_96B730(Word self, Word a1) { return call<s32>(0x96B730, self, {a1}); }
inline Object_22* function_96BA00() { return call<Object_22*>(0x96BA00, 0); }
inline Object_23* function_96BA50() { return call<Object_23*>(0x96BA50, 0); }
}
}
