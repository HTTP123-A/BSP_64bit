// xshared94e780e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared94e780e_types.h"

namespace game::xshared94e780e {
constexpr u32 kImport_WriteFile = game::exe::var::imports::writeFile;   // import
constexpr u32 kTable_SceneTextChunkList = game::exe::var::text::textChunkTable;   // table of functions
constexpr u32 kTable_ZIterator___TOrderedMap_PBDVZString_iostdnet = game::exe::var::rdata::rdata_D250E0;   // table of functions
constexpr u32 kTable_ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet = game::exe::var::rdata::rdata_D25084;   // table of functions
constexpr u32 kTable_ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_ = game::exe::var::rdata::rdata_D25064;   // table of functions
constexpr u32 kTable___IIterator_V__TOrderedMapElement_PBDVZString_iostdnet = game::exe::var::rdata::rdata_D24FEC;   // table of functions
constexpr u32 kTable___TOrderedMapElement_PBDVZString_iostdnet = game::exe::var::rdata::rdata_D25198;   // table of functions
namespace exe {
inline s32 function_A53170(Word self) { return call<s32>(game::exe::fn::other::fn_A53170, self); }
inline bool function_A53210(Word self) { return call<bool>(game::exe::fn::other::fn_A53210, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_94D050(Word self) { return callVia<s32>(k3_0094D050, game::exe::fn::shared::fn_94D050, self); }
inline bool function_94D190(Word self, Word a1, Word a2) { return callVia<bool>(k3_0094D190, game::exe::fn::shared::fn_94D190, self, {a1, a2}); }
inline s32 function_94DC10(Word self, Word a1) { return callVia<s32>(k3_0094DC10, game::exe::fn::shared::fn_94DC10, self, {a1}); }
inline s32 function_94DDE0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0094DDE0, game::exe::fn::shared::fn_94DDE0, self, {a1, a2}); }
inline s32 function_94DF30(Word self, Word a1) { return callVia<s32>(k3_0094DF30, game::exe::fn::shared::fn_94DF30, self, {a1}); }
inline s32 function_94E0C0(Word self) { return callVia<s32>(k3_0094E0C0, game::exe::fn::shared::fn_94E0C0, self); }
inline s32 function_94E510(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<s32>(k3_0094E510, game::exe::fn::shared::fn_94E510, self, edx_, {a1, a2, a3, a4, a5}); }
inline IIterator_V__TOrderedMapElement_PBDVZString_iostdnet* function_94E780(Word self, Word a1) { return callVia<IIterator_V__TOrderedMapElement_PBDVZString_iostdnet*>(k3_0094E780, game::exe::fn::shared::fn_94E780, self, {a1}); }
inline bool function_94EA50(Word self, Word a1) { return callVia<bool>(k3_0094EA50, game::exe::fn::shared::fn_94EA50, self, {a1}); }
inline s32 UnitGameObject_ScalarDeletingDtor(Word self, Word a1) { return callVia<s32>(k3_0095A860, game::exe::fn::other::BSP_UnitGameObject_ScalarDeletingDtor, self, {a1}); }
}
}
