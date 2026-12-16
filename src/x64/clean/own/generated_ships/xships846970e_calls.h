// xships846970e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships846970e_types.h"

namespace game::xships846970e {
constexpr u32 kTable_FrontEndManager = game::exe::vtable::EntityWatcherC;   // table of functions
constexpr u32 kTable_HudSupportManagerScreen = game::exe::var::rdata::rdata_CF6544;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 EntityObserver_CopyConstructBase(Word self, Word a1) { return callVia<s32>(k3_00796BD0, game::exe::fn::other::BSP_EntityObserver_CopyConstructBase, self, {a1}); }
inline s32 STL_UninitializedFillNShipyardSlots(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00847A50, game::exe::fn::ships::STL_UninitializedFillNShipyardSlots_00847A50, self, edx_, {a1, a2, a3, a4}); }
inline Object_12* STL_UncheckedCopyShipyardSlots(Word a1, Word a2, Word a3) { return callVia<Object_12*>(k3_00847E20, game::exe::fn::ships::STL_UncheckedCopyShipyardSlots_00847E20, 0, {a1, a2, a3}); }
}
}
