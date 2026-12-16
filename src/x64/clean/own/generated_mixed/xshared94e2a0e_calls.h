// xshared94e2a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared94e2a0e_types.h"

namespace game::xshared94e2a0e {
constexpr u32 kFunction_IostdnetOrderedMap_Destruct = 0x94CAD0;
constexpr u32 kTable___IIterator_VZString_iostdnet = 0xD24FCC;   // table of functions
constexpr u32 kTable___TOrderedMap_PBDVZString_iostdnet = 0xD25170;   // table of functions
inline Ref<Object_13>& g_F8AF18 = global<Ref<Object_13>>(0xF8AF18);
namespace exe {
inline TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* function_A51E50(Word a1) { return call<TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet*>(0xA51E50, 0, {a1}); }
inline s32 function_A51E70(Word a1) { return call<s32>(0xA51E70, 0, {a1}); }
inline s32 function_A51EB0(Word a1) { return call<s32>(0xA51EB0, 0, {a1}); }
inline s32 function_A53330(Word self, Word a1) { return call<s32>(0xA53330, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 ordered_map_destruct(Word self) { return callVia<s32>(k3_0094CA40, 0x94CA40, self); }
inline Object_3* function_94CE00(Word self, Word a1) { return callVia<Object_3*>(k3_0094CE00, 0x94CE00, self, {a1}); }
inline s32 function_94D050(Word self) { return callVia<s32>(k3_0094D050, 0x94D050, self); }
inline s32 function_94D140(Word self, Word a1) { return callVia<s32>(k3_0094D140, 0x94D140, self, {a1}); }
inline s32 function_94D280(Word self, Word a1, Word a2) { return callVia<s32>(k3_0094D280, 0x94D280, self, {a1, a2}); }
inline s32 function_94DF30(Word self, Word a1) { return callVia<s32>(k3_0094DF30, 0x94DF30, self, {a1}); }
inline s32 function_94E370(Word self) { return callVia<s32>(k3_0094E370, 0x94E370, self); }
}
}
