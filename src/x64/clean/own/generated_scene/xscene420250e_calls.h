// xscene420250e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene420250e_types.h"

namespace game::xscene420250e {
constexpr u32 kFunction_EntityRegistry_DestroyIdPair = game::exe::fn::other::BSP_EntityRegistry_DestroyIdPair;
constexpr u32 kFunction_EntityRegistry_DestroyPendingInitOwner = game::exe::fn::app::BSP_EntityRegistry_DestroyPendingInitOwner;
constexpr u32 kImport_WriteFile = game::exe::var::imports::writeFile;   // import
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_PhysicalStream = game::exe::var::rdata::rdata_D691B0;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_F899D0 = global<s32>(game::exe::var::data::data_F899D0);
inline s32& g_F899D4 = global<s32>(game::exe::var::data::data_F899D4);
inline Ref<s32>& g_108D534 = global<Ref<s32>>(game::exe::var::data::data_108D534);
inline s32& g_108D538 = global<s32>(game::exe::var::data::data_108D538);
namespace exe {
inline s32 HardwareLayoutTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B2F3A0, game::exe::fn::other::BSP_HardwareLayoutTree_EraseRange, self, {a1, a2, a3, a4, a5}); }
inline s32 PhysicalStream_Open(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BF52A0, game::exe::fn::files::BSP_PhysicalStream_Open, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 STL_list_BuySentinelNode() { return callVia<s32>(k3_00924A50, game::exe::fn::other::STL_list_BuySentinelNode_00924a50, 0); }
inline s32 EntityIdTable_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00951660, game::exe::fn::other::BSP_EntityIdTable_Construct, self, {a1, a2}); }
}
}
