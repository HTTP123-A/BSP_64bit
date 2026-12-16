// xeffects7eb0e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects7eb0e0e_types.h"

namespace game::xeffects7eb0e0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_RainModel = 0xD08D58;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline float& g_F87470 = global<float>(0xF87470);
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 NativeGeneratedModel_Render(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB748E0, self, {a1, a2, a3, a4}); }
inline s32 Model_Destroy(Word self) { return call<s32>(0xB750C0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 Mit_PoolAllocator_532_2_Free(Word self, Word a1) { return call<s32>(0x8007A0, self, {a1}); }
inline s32 STL_Copy20(Word a1, Word a2, Word a3) { return call<s32>(0x800A60, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackward20(Word a1, Word a2, Word a3) { return call<s32>(0x800AD0, 0, {a1, a2, a3}); }
inline s32 function_8012A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008012A0, 0x8012A0, 0, {a1, a2, a3}); }
inline s32 STL_UninitializedFillN20(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x801340, self, edx_, {a1, a2, a3, a4}); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
}
}
