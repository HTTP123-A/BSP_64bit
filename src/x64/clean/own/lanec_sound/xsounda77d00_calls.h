// xsounda77d00_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda77d00_types.h"

namespace game::xsounda77d00 {
constexpr u32 kText_SHBU = 0xD5B5D0;   // "SHBU"
namespace exe {
inline s32 ShadowMath_ProjectPoint(Word self, Word edx_) { return callRegisters<s32>(0xA8AC90, self, edx_); }
inline s32 NativeInputModifierVector_Assign(Word self, Word a1) { return callVia<s32>(k3_00A92EE0, 0xA92EE0, self, {a1}); }
inline s32 RenderCommandQueue_SetLastCommandMetadata(Word self, Word a1) { return callVia<s32>(k3_00B1CB50, 0xB1CB50, self, {a1}); }
inline s32 RenderCommandQueue_SubmitScene(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xB1F4D0, self, {a1, a2, a3, a4, a5}); }
inline s32 Matrix_OrthoOffCenterLH(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xB62A10, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_9* Vector4f_Transform(Word self, Word a1, Word a2) { return call<Object_9*>(0xB62D10, self, {a1, a2}); }
inline s32 Matrix_BuildLookAt(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xB63F10, self, edx_, {a1, a2, a3, a4}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline float Camera_GetFovAspectProduct(Word self) { return callFloat(0xB6FC30, self); }
inline Matrix* Camera_GetViewMatrix(Word self) { return call<Matrix*>(0xB6FCB0, self); }
inline s32 Camera_SetProjectionMatrix(Word self, Word a1) { return call<s32>(0xB6FD60, self, {a1}); }
inline s32 Camera_SetViewMatrix(Word self, Word a1) { return call<s32>(0xB71490, self, {a1}); }
inline float Math_TangentX87Float(Word a1) { return callFloat(0x412E20, 0, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton(Word self) { return call<RenderCommandQueue*>(0x4C11F0, self); }
}
}
