#pragma once
#include "h7998c0_types.h"

namespace game::h7998c0 {

namespace exe {
inline Matrix* Matrix_BuildRotationX(Word self, Word edx_) { return callRegisters<Matrix*>(0xB64640, self, edx_); }
inline Matrix* Matrix_BuildRotationY(Word self, Word edx_) { return callRegisters<Matrix*>(0xB646E0, self, edx_); }
inline void Matrix_Copy4x4X87(Word self, Word a1) { call(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline void CameraMover_SetShake(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { call(0x42C4C0, self, {a1, a2, a3, a4, a5, a6}); }
inline void SceneNode_InvalidateSubtreePose(Word self) { call(0x42ED50, self); }
inline void MovCam_ResetMotion(Word self) { call(0x794000, self); }
}
}
