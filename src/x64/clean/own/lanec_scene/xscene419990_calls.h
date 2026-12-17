// xscene419990_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene419990_types.h"

namespace game::xscene419990 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline Object_7* function_42BFA0(Word self) { return callVia<Object_7*>(k3_0042BFA0, game::exe::fn::other::fn_42BFA0, self); }
inline s32 function_431FE0() { return callVia<s32>(k3_00431FE0, game::exe::fn::AI::fn_431FE0, 0); }
inline s32 HudWeaponGroupScreen_SetUnitGroupRoles(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::weaponGroups::setUnitGroupRoles, self, {a1, a2}); }
inline s32 function_573340(Word self, Word a1) { return callVia<s32>(k3_00573340, game::exe::fn::other::fn_573340, self, {a1}); }
inline s32 function_7B23C0(Word self, Word a1) { return callVia<s32>(k3_007B23C0, game::exe::fn::scene::fn_7B23C0, self, {a1}); }
inline s32 function_828750(Word self) { return callVia<s32>(k3_00828750, game::exe::fn::ships::fn_828750, self); }
inline s32 function_82B820() { return callVia<s32>(k3_0082B820, game::exe::fn::ships::fn_82B820, 0); }
inline s32 function_82C790(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082C790, game::exe::fn::ships::fn_82C790, 0, {a1, a2, a3}); }
inline s32 function_82C830(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0082C830, game::exe::fn::ships::fn_82C830, self, edx_, {a1, a2}); }
inline s32 STL_UninitializedCopyVector(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0082CF10, game::exe::fn::app::STL_UninitializedCopyVector_0082CF10, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_82CFF0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082CFF0, game::exe::fn::ships::fn_82CFF0, 0, {a1, a2, a3}); }
inline s32 function_82DDE0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082DDE0, game::exe::fn::ships::fn_82DDE0, self, {a1, a2, a3}); }
inline s32 function_82DE20(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082DE20, game::exe::fn::other::fn_82DE20, self, {a1, a2, a3}); }
inline s32 STL_UncheckedCopyBackward10(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082DE50, game::exe::fn::other::STL_UncheckedCopyBackward10_0082DE50, 0, {a1, a2, a3}); }
}
}
