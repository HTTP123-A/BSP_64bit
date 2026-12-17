// xcamera_and_input428e30_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input428e30_types.h"

namespace game::xcamera_and_input428e30 {
inline s32* const table_E0A528 = &global<s32>(game::exe::var::categories::depthCharges);
namespace exe {
inline s32 Matrix_BuildRotationX(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B64640, game::exe::fn::ship::moveRamps, self, edx_); }
inline s32 Matrix_BuildRotationY(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B646E0, game::exe::fn::matrix::buildRotationY, self, edx_); }
inline Matrix* Matrix_BuildRotationZ(Word self, Word edx_) { return callRegistersVia<Matrix*>(k3_00B64780, game::exe::fn::matrix::buildRotationZ, self, edx_); }
inline s32 ResourceInstanceMap_ClearNodes(Word self, Word a1) { return callVia<s32>(k3_00B89150, game::exe::fn::files::BSP_ResourceInstanceMap_ClearNodes, self, {a1}); }
inline Object_27* operator_new(Word a1) { return call<Object_27*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Dyn_Body_AddTorque(Word self, Word a1) { return callVia<s32>(k3_00C35330, game::exe::fn::physics::addTorque, self, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline bool BitCursor_ReadBits(Word self, Word a1, Word a2) { return callVia<bool>(k3_00428BB0, game::exe::fn::other::BSP_BitCursor_ReadBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428F50, game::exe::fn::other::BSP_BitCursor_WriteBits, self, {a1, a2}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline s32 STL_NativeStringRange_Assign(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0048DA50, game::exe::fn::other::STL_NativeStringRange_Assign_0048da50, 0, {a1, a2, a3}); }
inline s32 BulletClass_GetOrCreate(Word self, Word edx_) { return callRegistersVia<s32>(k3_006EA910, game::exe::fn::weapons::BSP_BulletClass_GetOrCreate, self, edx_); }
}
}
