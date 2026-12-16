// xscene6d48a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene6d48a0e_types.h"

namespace game::xscene6d48a0e {
constexpr u32 kTable_MarkerManager = 0xCF8FF8;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return call<s32>(0x42ED50, self); }
inline s32 Matrix_SetRotationFromEuler(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x467050, self, {a1, a2, a3}); }
inline s32 UnitList_PushBack(Word self, Word a1) { return call<s32>(0x484540, self, {a1}); }
inline s32 RefCountedPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_005471B0, 0x5471B0, self, {a1}); }
inline s32 function_6D3A50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6D3A50, self, {a1, a2, a3, a4, a5}); }
inline s32 function_6D4E40(Word self, Word a1) { return call<s32>(0x6D4E40, self, {a1}); }
inline Object_17* function_6D8590() { return call<Object_17*>(0x6D8590, 0); }
inline Object_18* function_6D85E0() { return call<Object_18*>(0x6D85E0, 0); }
inline Object_19* function_6D8660() { return call<Object_19*>(0x6D8660, 0); }
inline s32 DamageableClass_BindModelPoints(Word self) { return call<s32>(0x879AD0, self); }
inline s32 GameEntity_RegisterInParentEntityList(Word self) { return call<s32>(0x928560, self); }
inline s32 GameEntity_PlaceInWorld(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00928860, 0x928860, self, {a1, a2, a3}); }
}
}
