// xsceneb80c70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneb80c70e_types.h"

namespace game::xsceneb80c70e {
constexpr u32 kTable_SceneResource = game::exe::var::rdata::rdata_D63168;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 StringTableRows_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B80C70, game::exe::fn::other::BSP_StringTableRows_Reserve, self, {a1}); }
inline SceneRegistry* SceneRegistry_AllocateIteratorPairs(Word self) { return callVia<SceneRegistry*>(k3_00B81B90, game::exe::fn::other::BSP_SceneRegistry_AllocateIteratorPairs, self); }
inline SceneRegistry* SceneRegistry_AllocateSentinel() { return callVia<SceneRegistry*>(k3_00B82390, game::exe::fn::other::BSP_SceneRegistry_AllocateSentinel, 0); }
inline SceneRegistry* SceneRegistry_AllocateListNode(Word a1, Word a2, Word a3) { return callVia<SceneRegistry*>(k3_00B823B0, game::exe::fn::other::BSP_SceneRegistry_AllocateListNode, 0, {a1, a2, a3}); }
inline s32 SceneRegistry_FillIteratorPairs(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00B82570, game::exe::fn::other::BSP_SceneRegistry_FillIteratorPairs, self, edx_, {a1, a2, a3, a4}); }
inline s32 SceneRegistry_DestroyList(Word self) { return callVia<s32>(k3_00B829D0, game::exe::fn::other::BSP_SceneRegistry_DestroyList, self); }
inline s32 SceneRegistryVector_ErasePairRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B82BF0, game::exe::fn::other::BSP_SceneRegistryVector_ErasePairRange, self, {a1, a2, a3, a4, a5}); }
inline s32 SceneRegistry_GrowListSizeChecked(Word self, Word a1) { return callVia<s32>(k3_00B82D30, game::exe::fn::other::BSP_SceneRegistry_GrowListSizeChecked, self, {a1}); }
inline s32 function_B82DD0() { return callVia<s32>(k3_00B82DD0, game::exe::fn::scene::fn_B82DD0, 0); }
inline s32 SceneRegistryVector_InsertRepeatedPair(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B82FD0, game::exe::fn::other::BSP_SceneRegistryVector_InsertRepeatedPair, self, {a1, a2, a3, a4}); }
inline s32 SceneRegistry_ConstructIteratorVector(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B83220, game::exe::fn::other::BSP_SceneRegistry_ConstructIteratorVector, self, {a1, a2}); }
inline s32 SceneRegistry_ResizeBucketBoundaries(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B83490, game::exe::fn::other::BSP_SceneRegistry_ResizeBucketBoundaries, self, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline s32 NativeStringVector_CopyContents(Word self, Word a1) { return callVia<s32>(k3_00543E50, game::exe::fn::other::BSP_NativeStringVector_CopyContents, self, {a1}); }
}
}
