// xocean4015a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xocean4015a0e_types.h"

namespace game::xocean4015a0e {
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_WaterSprayResource = 0xD64094;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_REFL = 0xD639A4;   // "REFL"
constexpr u32 kText_REFR = 0xD639AC;   // "REFR"
constexpr u32 kText_p_bubbles_0002_dds = 0xD640A4;   // "p_bubbles_0002.dds"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
constexpr u32 kText_waterspray_mshd = 0xD640B8;   // "waterspray.mshd"
constexpr u32 kText_waterspray_mvfm = 0xD5E9D8;   // "waterspray.mvfm"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline s32& g_E130BC = global<s32>(0xE130BC);
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(0xF8D394);
inline s32& g_F8D39C = global<s32>(0xF8D39C);
namespace exe {
inline s32 function_B0D0F0(Word self) { return callVia<s32>(k3_00B0D0F0, 0xB0D0F0, self); }
inline FrameTargets* function_B0D1C0(Word self) { return callVia<FrameTargets*>(k3_00B0D1C0, 0xB0D1C0, self); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 RenderCommandQueue_SetLastCommandMetadata(Word self, Word a1) { return callVia<s32>(k3_00B1CB50, 0xB1CB50, self, {a1}); }
inline s32 RenderCommandQueue_SubmitScene(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xB1F4D0, self, {a1, a2, a3, a4, a5}); }
inline D3D9Surface* FrameTargets_GetColorSurface(Word self, Word a1) { return call<D3D9Surface*>(0xB1F6D0, self, {a1}); }
inline s32 Viewport_SetDimensions(Word self, Word a1) { return callVia<s32>(k3_00B1F940, 0xB1F940, self, {a1}); }
inline Object_28* D3D9Renderer_GetDevice(Word self) { return call<Object_28*>(0xB1FEF0, self); }
inline s32 D3D9Surface_StretchFrom(Word self, Word a1) { return call<s32>(0xB3CDA0, self, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 Camera_SetFieldOfView(Word self, Word a1) { return call<s32>(0xB6FBB0, self, {a1}); }
inline s32 Camera_SetAspectRatio(Word self, Word a1) { return callVia<s32>(k3_00B6FBD0, 0xB6FBD0, self, {a1}); }
inline s32 Camera_SetNearPlane(Word self, Word a1) { return call<s32>(0xB6FBF0, self, {a1}); }
inline s32 Camera_SetFarPlane(Word self, Word a1) { return call<s32>(0xB6FC10, self, {a1}); }
inline Matrix* Camera_GetViewMatrix(Word self) { return call<Matrix*>(0xB6FCB0, self); }
inline u32 Camera_GetProjectionMatrix(Word self) { return callVia<u32>(k3_00B6FCF0, 0xB6FCF0, self); }
inline s32 Camera_SetProjectionMatrix(Word self, Word a1) { return call<s32>(0xB6FD60, self, {a1}); }
inline Viewport* Camera_GetViewport(Word self) { return call<Viewport*>(0xB6FDE0, self); }
inline s32 Camera_SetRenderModeAndMask(Word self, Word a1) { return call<s32>(0xB6FDF0, self, {a1}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, 0xB6FE10, self, {a1}); }
inline s32 Camera_SetClearColorWord(Word self, Word a1) { return callVia<s32>(k3_00B6FE50, 0xB6FE50, self, {a1}); }
inline s32 Camera_GetField190(Word self, Word a1) { return callVia<s32>(k3_00B6FE60, 0xB6FE60, self, {a1}); }
inline s32 Camera_SetExtraClipPlane(Word self, Word a1) { return call<s32>(0xB70410, self, {a1}); }
inline s32 Camera_SetViewMatrix(Word self, Word a1) { return call<s32>(0xB71490, self, {a1}); }
inline s32 Camera_SetSystemFogOwner(Word self, Word a1) { return call<s32>(0xB71940, self, {a1}); }
inline DrawSection* MeshObject_GetElement(Word self, Word a1) { return call<DrawSection*>(0xB732C0, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return call<MeshObject*>(0xB73B60, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return call<s32>(0xB73B70, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline s32 SystemFogOwner_SetColor08(Word self, Word a1) { return call<s32>(0xB84C40, self, {a1}); }
inline s32 AmbientLight_GetColor(Word self) { return call<s32>(0xB84C60, self); }
inline s32 SystemFogOwner_SetScalar68(Word self, Word a1) { return callVia<s32>(k3_00B84D00, 0xB84D00, self, {a1}); }
inline s32 SystemFogOwner_SetScalar6C(Word self, Word a1) { return callVia<s32>(k3_00B84D10, 0xB84D10, self, {a1}); }
inline s32 SystemFogOwner_SetScalar70(Word self, Word a1) { return callVia<s32>(k3_00B84D20, 0xB84D20, self, {a1}); }
inline s32 SystemFogOwner_SetScalar78(Word self, Word a1) { return callVia<s32>(k3_00B84D40, 0xB84D40, self, {a1}); }
inline s32 SystemFogOwner_SetDirectionalColor28(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B84FA0, 0xB84FA0, self, {a1, a2}); }
inline s32 FogOwner_GetDirectionalColor(Word self, Word a1) { return call<s32>(0xB84FD0, self, {a1}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 OceanHeightGenerator_GetTarget(Word self, Word a1) { return callVia<s32>(k3_00BA7090, 0xBA7090, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<s32>(0x413920, self, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton(Word self) { return call<RenderCommandQueue*>(0x4C11F0, self); }
inline s32 Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x4F9B30, self, edx_, {a1}); }
inline float OceanWaveField_SampleHeight(Word self, Word a1, Word a2) { return callFloat(0x78C890, self, {a1, a2}); }
}
}
