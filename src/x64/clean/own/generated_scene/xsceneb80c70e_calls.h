// xsceneb80c70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneb80c70e_types.h"

namespace game::xsceneb80c70e {
constexpr u32 kTable_SceneResource = 0xD63168;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 StringTableRows_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B80C70, 0xB80C70, self, {a1}); }
inline SceneRegistry* SceneRegistry_AllocateIteratorPairs(Word self) { return call<SceneRegistry*>(0xB81B90, self); }
inline SceneRegistry* SceneRegistry_AllocateSentinel() { return call<SceneRegistry*>(0xB82390, 0); }
inline SceneRegistry* SceneRegistry_AllocateListNode(Word a1, Word a2, Word a3) { return call<SceneRegistry*>(0xB823B0, 0, {a1, a2, a3}); }
inline s32 SceneRegistry_FillIteratorPairs(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xB82570, self, edx_, {a1, a2, a3, a4}); }
inline s32 SceneRegistry_DestroyList(Word self) { return call<s32>(0xB829D0, self); }
inline s32 SceneRegistryVector_ErasePairRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xB82BF0, self, {a1, a2, a3, a4, a5}); }
inline s32 SceneRegistry_GrowListSizeChecked(Word self, Word a1) { return call<s32>(0xB82D30, self, {a1}); }
inline s32 function_B82DD0() { return callVia<s32>(k3_00B82DD0, 0xB82DD0, 0); }
inline s32 SceneRegistryVector_InsertRepeatedPair(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB82FD0, self, {a1, a2, a3, a4}); }
inline s32 SceneRegistry_ConstructIteratorVector(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B83220, 0xB83220, self, {a1, a2}); }
inline s32 SceneRegistry_ResizeBucketBoundaries(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B83490, 0xB83490, self, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline s32 NativeStringVector_CopyContents(Word self, Word a1) { return callVia<s32>(k3_00543E50, 0x543E50, self, {a1}); }
}
}
