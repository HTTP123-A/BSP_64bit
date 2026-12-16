#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h94e990_types.h"

namespace game::h94e990 {
constexpr u32 kTable_ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet = 0xD25084;   // table of functions
constexpr u32 kTable_ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_ = 0xD25064;   // table of functions
namespace exe {
inline s32 function_94D050(Word self) { return callVia<s32>(k3_0094D050, 0x94D050, self); }
inline s32 function_94DE50(Word self, Word a1) { return callVia<s32>(k3_0094DE50, 0x94DE50, self, {a1}); }
inline s32 function_94DF30(Word self, Word a1) { return callVia<s32>(k3_0094DF30, 0x94DF30, self, {a1}); }
inline s32 function_94DFE0(Word self, Word a1) { return callVia<s32>(k3_0094DFE0, 0x94DFE0, self, {a1}); }
inline s32 function_94E510(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<s32>(k3_0094E510, 0x94E510, self, edx_, {a1, a2, a3, a4, a5}); }
inline IIterator_V__TOrderedMapElement_PBDVZString_iostdnet* function_94E780(Word self, Word a1) { return callVia<IIterator_V__TOrderedMapElement_PBDVZString_iostdnet*>(k3_0094E780, 0x94E780, self, {a1}); }
}
}
