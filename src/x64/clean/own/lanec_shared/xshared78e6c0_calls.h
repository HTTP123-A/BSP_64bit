// xshared78e6c0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared78e6c0_types.h"

namespace game::xshared78e6c0 {
constexpr u32 kTable_CameraModifier = 0xD04414;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
inline float& g_F87598 = global<float>(0xF87598);
inline float& g_F8759C = global<float>(0xF8759C);
inline float& g_F875A0 = global<float>(0xF875A0);
namespace exe {
inline s32 Matrix_BuildRotationX(Word self, Word edx_) { return callRegisters<s32>(0xB64640, self, edx_); }
inline s32 Matrix_BuildRotationY(Word self, Word edx_) { return callRegisters<s32>(0xB646E0, self, edx_); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Camera* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Camera*>(0x413920, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4295C0, self, {a1, a2, a3, a4, a5}); }
inline Camera* Camera_OrbitPointFromAngles(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Camera*>(0x7905B0, self, edx_, {a1, a2, a3, a4}); }
inline s32 ShipyardCamera_ScalarDeletingDtor(Word self, Word a1) { return call<s32>(0x7926F0, self, {a1}); }
inline s32 DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegistersVia<s32>(k3_0085F990, 0x85F990, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 DebugDraw_TextAtWorldPoint(Word self, Word edx_) { return callRegisters<s32>(0x861260, self, edx_); }
}
}
