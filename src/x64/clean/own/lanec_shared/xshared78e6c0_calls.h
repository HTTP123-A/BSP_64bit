// xshared78e6c0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared78e6c0_types.h"

namespace game::xshared78e6c0 {
constexpr u32 kTable_CameraModifier = game::exe::var::rdata::rdata_D04414;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
inline float& g_F87598 = global<float>(game::exe::var::data::data_F87598);
inline float& g_F8759C = global<float>(game::exe::var::data::data_F8759C);
inline float& g_F875A0 = global<float>(game::exe::var::data::data_F875A0);
namespace exe {
inline s32 Matrix_BuildRotationX(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B64640, game::exe::fn::ship::moveRamps, self, edx_); }
inline s32 Matrix_BuildRotationY(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B646E0, game::exe::fn::matrix::buildRotationY, self, edx_); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Camera* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Camera*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004295C0, game::exe::fn::other::BSP_BitCursor_WriteNumericFloat, self, {a1, a2, a3, a4, a5}); }
inline Camera* Camera_OrbitPointFromAngles(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Camera*>(k3_007905B0, game::exe::fn::camera::BSP_Camera_OrbitPointFromAngles, self, edx_, {a1, a2, a3, a4}); }
inline s32 ShipyardCamera_ScalarDeletingDtor(Word self, Word a1) { return callVia<s32>(k3_007926F0, game::exe::fn::ships::BSP_ShipyardCamera_ScalarDeletingDtor, self, {a1}); }
inline s32 DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegistersVia<s32>(k3_0085F990, game::exe::fn::render::BSP_DebugDraw_LineRgbaFloats, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 DebugDraw_TextAtWorldPoint(Word self, Word edx_) { return callRegistersVia<s32>(k3_00861260, game::exe::fn::render::BSP_DebugDraw_TextAtWorldPoint, self, edx_); }
}
}
