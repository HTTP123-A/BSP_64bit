// xshared92bea0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared92bea0e_types.h"

namespace game::xshared92bea0e {
constexpr u32 kTable_ZMemoryPooledObject_iostdnet = 0xD24F84;   // table of functions
constexpr u32 kTable___IIterator_VZString_iostdnet = 0xD24FCC;   // table of functions
constexpr u32 kTable___IIterator_V__TOrderedMapElement_PBDVZString_iostdnet = 0xD24FEC;   // table of functions
constexpr u32 kTable___TOrderedMapElement_PBDVZString_iostdnet = 0xD25198;   // table of functions
constexpr u32 kTable___TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet = 0xD2508C;   // table of functions
inline Ref<Object_13>& g_F8AF18 = global<Ref<Object_13>>(0xF8AF18);
namespace exe {
inline s32 function_A51E70(Word a1) { return call<s32>(0xA51E70, 0, {a1}); }
inline s32 function_A529D0(Word self, Word a1) { return call<s32>(0xA529D0, self, {a1}); }
inline bool function_A53210(Word self) { return call<bool>(0xA53210, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline float members_resource_usage_for_player(Word self, Word a1) { return callFloatVia(k3_00946870, 0x946870, self, {a1}); }
inline s32 function_94CC50(Word self) { return callVia<s32>(k3_0094CC50, 0x94CC50, self); }
}
}
