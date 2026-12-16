// xcamera_and_input428e30_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input428e30_types.h"

namespace game::xcamera_and_input428e30 {
inline s32* const table_E0A528 = &global<s32>(0xE0A528);
namespace exe {
inline s32 Matrix_BuildRotationX(Word self, Word edx_) { return callRegisters<s32>(0xB64640, self, edx_); }
inline s32 Matrix_BuildRotationY(Word self, Word edx_) { return callRegisters<s32>(0xB646E0, self, edx_); }
inline Matrix* Matrix_BuildRotationZ(Word self, Word edx_) { return callRegisters<Matrix*>(0xB64780, self, edx_); }
inline s32 ResourceInstanceMap_ClearNodes(Word self, Word a1) { return call<s32>(0xB89150, self, {a1}); }
inline Object_27* operator_new(Word a1) { return call<Object_27*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 Dyn_Body_AddTorque(Word self, Word a1) { return callVia<s32>(k3_00C35330, 0xC35330, self, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline bool BitCursor_ReadBits(Word self, Word a1, Word a2) { return callVia<bool>(k3_00428BB0, 0x428BB0, self, {a1, a2}); }
inline s32 BitCursor_WriteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428F50, 0x428F50, self, {a1, a2}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline s32 STL_NativeStringRange_Assign(Word a1, Word a2, Word a3) { return call<s32>(0x48DA50, 0, {a1, a2, a3}); }
inline s32 BulletClass_GetOrCreate(Word self, Word edx_) { return callRegistersVia<s32>(k3_006EA910, 0x6EA910, self, edx_); }
}
}
