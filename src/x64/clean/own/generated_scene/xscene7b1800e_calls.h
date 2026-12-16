// xscene7b1800e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene7b1800e_types.h"

namespace game::xscene7b1800e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_EntityPathSource = 0xD05318;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_Point3PtrArray = 0xD053A4;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_forward = 0xD05380;   // "forward"
constexpr u32 kText_index = 0xD05390;   // "index"
constexpr u32 kText_mode = 0xD05388;   // "mode"
constexpr u32 kText_pathIntf = 0xD05398;   // "pathIntf"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_15>& g_E188A8 = global<Ref<Object_15>>(0xE188A8);
namespace exe {
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 STL_CheckedVector12_Size(Word self) { return call<s32>(0x415290, self); }
inline s32 function_71F3E0(Word self, Word a1) { return callVia<s32>(k3_0071F3E0, 0x71F3E0, self, {a1}); }
inline s32 EntityCommand_PathCursorStart(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_007B1C50, 0x7B1C50, self, {a1, a2, a3, a4, a5}); }
}
}
