// xscene419990_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene419990_types.h"

namespace game::xscene419990 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
inline s32& g_CE2220 = global<s32>(0xCE2220);
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline Object_7* function_42BFA0(Word self) { return call<Object_7*>(0x42BFA0, self); }
inline s32 function_431FE0() { return callVia<s32>(k3_00431FE0, 0x431FE0, 0); }
inline s32 HudWeaponGroupScreen_SetUnitGroupRoles(Word self, Word a1, Word a2) { return call<s32>(0x545410, self, {a1, a2}); }
inline s32 function_573340(Word self, Word a1) { return call<s32>(0x573340, self, {a1}); }
inline s32 function_7B23C0(Word self, Word a1) { return callVia<s32>(k3_007B23C0, 0x7B23C0, self, {a1}); }
inline s32 function_828750(Word self) { return call<s32>(0x828750, self); }
inline s32 function_82B820() { return callVia<s32>(k3_0082B820, 0x82B820, 0); }
inline s32 function_82C790(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082C790, 0x82C790, 0, {a1, a2, a3}); }
inline s32 function_82C830(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x82C830, self, edx_, {a1, a2}); }
inline s32 STL_UninitializedCopyVector(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x82CF10, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_82CFF0(Word a1, Word a2, Word a3) { return call<s32>(0x82CFF0, 0, {a1, a2, a3}); }
inline s32 function_82DDE0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082DDE0, 0x82DDE0, self, {a1, a2, a3}); }
inline s32 function_82DE20(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x82DE20, self, {a1, a2, a3}); }
inline s32 STL_UncheckedCopyBackward10(Word a1, Word a2, Word a3) { return call<s32>(0x82DE50, 0, {a1, a2, a3}); }
}
}
