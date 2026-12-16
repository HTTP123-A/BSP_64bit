// xrender990e90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender990e90e_types.h"

namespace game::xrender990e90e {
constexpr u32 kTable_ShadowTargetExtents = 0xD5B558;   // table of functions
constexpr u32 kTable_StdCtypeChar = 0xD1D48C;   // table of functions
constexpr u32 kTable_facet_locale_std = 0xD692B8;   // table of functions
namespace exe {
inline s32 function_98DAF0(Word self) { return callVia<s32>(k3_0098DAF0, 0x98DAF0, self); }
inline s32 function_98DD80(Word self, Word a1) { return callVia<s32>(k3_0098DD80, 0x98DD80, self, {a1}); }
inline s32 function_98F3B0(Word self) { return callVia<s32>(k3_0098F3B0, 0x98F3B0, self); }
inline s32 std_ctype_char_ctor(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00990C90, 0x990C90, self, {a1, a2, a3}); }
inline s32 std_ios_base_clear(Word self, Word a1, Word a2) { return callVia<s32>(k3_00991000, 0x991000, self, {a1, a2}); }
inline Object_4* std_use_facet(Word a1) { return callVia<Object_4*>(k3_009911F0, 0x9911F0, 0, {a1}); }
inline s32 std_basic_ostream_flush(Word self) { return callVia<s32>(k3_00991A40, 0x991A40, self); }
inline s32 ShadowTargetSingleton_Construct(Word self) { return call<s32>(0xA8A820, self); }
inline s32 ShadowTargetSingleton_Destroy(Word self) { return call<s32>(0xA8A8C0, self); }
inline s32 ShadowJob_DeletingDestructor(Word self, Word a1) { return callVia<s32>(k3_00A8DDE0, 0xA8DDE0, self, {a1}); }
inline Scene* ShadowCommand_GetScene(Word self) { return call<Scene*>(0xB1BF20, self); }
inline s32 ShadowCommand_GetContext(Word self) { return call<s32>(0xB1BF30, self); }
inline s32 InstanceGroups_UploadAndQueue(Word self) { return call<s32>(0xB1E990, self); }
inline Object_12* Viewport_GetOrigin(Word self) { return call<Object_12*>(0xB1F730, self); }
inline Object_11* Viewport_GetSize(Word self) { return call<Object_11*>(0xB1F740, self); }
inline s32 Matrix_OrthoOffCenterLH(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xB62A10, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 Matrix_BuildLookAt(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xB63F10, self, edx_, {a1, a2, a3, a4}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 Camera_SetProjectionMatrix(Word self, Word a1) { return call<s32>(0xB6FD60, self, {a1}); }
inline s32 Camera_SetContextDepthScalePointer(Word self, Word a1) { return callVia<s32>(k3_00B6FEC0, 0xB6FEC0, self, {a1}); }
inline Object_22* Camera_GetViewProjectionMatrix(Word self) { return callVia<Object_22*>(k3_00B70490, 0xB70490, self); }
inline s32 Camera_SetViewMatrix(Word self, Word a1) { return call<s32>(0xB71490, self, {a1}); }
inline s32 Scene_TraverseVisibleNodes(Word self, Word a1) { return call<s32>(0xB72190, self, {a1}); }
inline s32 Render_GetOverrideContextWord() { return call<s32>(0xB7AAE0, 0); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF672C(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF672C, 0, {a1, a2, a3, a4}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline float Math_TangentX87Float(Word a1) { return callFloat(0x412E20, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Object_21* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Object_21*>(0x413920, self, {a1, a2}); }
inline Vec3* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<Vec3*>(0x4142E0, self, {a1, a2}); }
inline Vec3* Vector3f_Normalize(Word self, Word edx_) { return callRegisters<Vec3*>(0x419510, self, edx_); }
}
}
