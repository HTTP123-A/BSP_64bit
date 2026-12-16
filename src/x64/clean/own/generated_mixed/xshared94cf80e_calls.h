// xshared94cf80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared94cf80e_types.h"

namespace game::xshared94cf80e {
constexpr u32 kTable_ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet = 0xD25084;   // table of functions
constexpr u32 kTable_ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_ = 0xD25064;   // table of functions
constexpr u32 kTable_ZMemoryPooledObject_iostdnet = 0xD24F84;   // table of functions
constexpr u32 kTable___IIterator_V__TOrderedMapElement_PBDVZString_iostdnet = 0xD24FEC;   // table of functions
constexpr u32 kTable___TOrderedMapElement_PBDVZString_iostdnet = 0xD25198;   // table of functions
constexpr u32 kTable___TPair_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet = 0xD251A0;   // table of functions
constexpr u32 kTable___TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet = 0xD2508C;   // table of functions
inline Ref<Object_21>& g_F8AF18 = global<Ref<Object_21>>(0xF8AF18);
namespace exe {
inline TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* function_A51E50(Word a1) { return call<TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet*>(0xA51E50, 0, {a1}); }
inline s32 function_A51E70(Word a1) { return call<s32>(0xA51E70, 0, {a1}); }
inline s32 function_A529D0(Word self, Word a1) { return call<s32>(0xA529D0, self, {a1}); }
inline Object_12* function_94CE00(Word self, Word a1) { return callVia<Object_12*>(k3_0094CE00, 0x94CE00, self, {a1}); }
inline s32 function_94D050(Word self) { return callVia<s32>(k3_0094D050, 0x94D050, self); }
}
}
