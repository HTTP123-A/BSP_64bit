// xships82b970e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships82b970e_types.h"

namespace game::xships82b970e {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 MSVC_Vector12_PushBack(Word self, Word a1) { return call<s32>(0x4215D0, self, {a1}); }
inline s32 GameResource_Type54List_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x71B2C0, self, {a1, a2, a3, a4}); }
inline s32 Vec3Vector_Assign(Word self, Word a1) { return callVia<s32>(k3_0071F9F0, 0x71F9F0, self, {a1}); }
inline s32 GameResource_Type44Token() { return call<s32>(0x721C90, 0); }
inline s32 PartShape_CopyLocalBounds(Word self, Word a1, Word a2) { return callVia<s32>(k3_00723170, 0x723170, self, {a1, a2}); }
inline float ShipClass_SampleHullProfileY(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x82A920, 0, {a1, a2, a3, a4, a5}); }
inline u32 function_82B220(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<u32>(k3_0082B220, 0x82B220, self, {a1, a2, a3, a4, a5}); }
inline u32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return call<u32>(0x82BFF0, self, {a1, a2, a3, a4}); }
inline s32 MSVC_VectorBuoyancyElement_PushBack(Word self, Word a1) { return call<s32>(0x82C960, self, {a1}); }
}
}
