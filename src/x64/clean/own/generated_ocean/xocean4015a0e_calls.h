// xocean4015a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xocean4015a0e_types.h"

namespace game::xocean4015a0e {
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_WaterSprayResource = game::exe::vtable::WaterSprayResource;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_REFL = game::exe::var::text::REFL;   // "REFL"
constexpr u32 kText_REFR = game::exe::var::text::REFR;   // "REFR"
constexpr u32 kText_p_bubbles_0002_dds = game::exe::var::text::p_bubbles_0002_dds;   // "p_bubbles_0002.dds"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
constexpr u32 kText_waterspray_mshd = game::exe::var::text::waterspray_mshd;   // "waterspray.mshd"
constexpr u32 kText_waterspray_mvfm = game::exe::var::text::waterspray_mvfm;   // "waterspray.mvfm"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline s32& g_E130BC = global<s32>(game::exe::var::ocean::quality);
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(game::exe::var::mission::renderer);
inline s32& g_F8D39C = global<s32>(game::exe::var::ship::updateSubmarine);
namespace exe {
inline s32 function_B0D0F0(Word self) { return callVia<s32>(k3_00B0D0F0, game::exe::fn::ocean::fn_B0D0F0, self); }
inline FrameTargets* function_B0D1C0(Word self) { return callVia<FrameTargets*>(k3_00B0D1C0, game::exe::fn::ocean::fn_B0D1C0, self); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 RenderCommandQueue_SetLastCommandMetadata(Word self, Word a1) { return callVia<s32>(k3_00B1CB50, game::exe::fn::render::BSP_RenderCommandQueue_SetLastCommandMetadata, self, {a1}); }
inline s32 RenderCommandQueue_SubmitScene(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B1F4D0, game::exe::fn::render::submitScene, self, {a1, a2, a3, a4, a5}); }
inline D3D9Surface* FrameTargets_GetColorSurface(Word self, Word a1) { return callVia<D3D9Surface*>(k3_00B1F6D0, game::exe::fn::render::colourOf, self, {a1}); }
inline s32 Viewport_SetDimensions(Word self, Word a1) { return callVia<s32>(k3_00B1F940, game::exe::fn::render::viewportSize, self, {a1}); }
inline Object_28* D3D9Renderer_GetDevice(Word self) { return callVia<Object_28*>(k3_00B1FEF0, game::exe::fn::render::BSP_D3D9Renderer_GetDevice, self); }
inline s32 D3D9Surface_StretchFrom(Word self, Word a1) { return callVia<s32>(k3_00B3CDA0, game::exe::fn::d3D9Surface::stretchFrom, self, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 Camera_SetFieldOfView(Word self, Word a1) { return callVia<s32>(k3_00B6FBB0, game::exe::fn::camera::setValue1C4, self, {a1}); }
inline s32 Camera_SetAspectRatio(Word self, Word a1) { return callVia<s32>(k3_00B6FBD0, game::exe::fn::camera::BSP_Camera_SetAspectRatio, self, {a1}); }
inline s32 Camera_SetNearPlane(Word self, Word a1) { return callVia<s32>(k3_00B6FBF0, game::exe::fn::camera::setValue1D4, self, {a1}); }
inline s32 Camera_SetFarPlane(Word self, Word a1) { return callVia<s32>(k3_00B6FC10, game::exe::fn::planes::BSP_Camera_SetFarPlane, self, {a1}); }
inline Matrix* Camera_GetViewMatrix(Word self) { return callVia<Matrix*>(k3_00B6FCB0, game::exe::fn::cameraInput::viewOfCamera, self); }
inline u32 Camera_GetProjectionMatrix(Word self) { return callVia<u32>(k3_00B6FCF0, game::exe::fn::render::projection, self); }
inline s32 Camera_SetProjectionMatrix(Word self, Word a1) { return callVia<s32>(k3_00B6FD60, game::exe::fn::render::setProjection, self, {a1}); }
inline Viewport* Camera_GetViewport(Word self) { return callVia<Viewport*>(k3_00B6FDE0, game::exe::fn::render::viewport, self); }
inline s32 Camera_SetRenderModeAndMask(Word self, Word a1) { return callVia<s32>(k3_00B6FDF0, game::exe::fn::render::BSP_Camera_SetRenderModeAndMask, self, {a1}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, game::exe::fn::render::clearFlags, self, {a1}); }
inline s32 Camera_SetClearColorWord(Word self, Word a1) { return callVia<s32>(k3_00B6FE50, game::exe::fn::render::clearColour, self, {a1}); }
inline s32 Camera_GetField190(Word self, Word a1) { return callVia<s32>(k3_00B6FE60, game::exe::fn::camera::BSP_Camera_GetField190, self, {a1}); }
inline s32 Camera_SetExtraClipPlane(Word self, Word a1) { return callVia<s32>(k3_00B70410, game::exe::fn::planes::BSP_Camera_SetExtraClipPlane, self, {a1}); }
inline s32 Camera_SetViewMatrix(Word self, Word a1) { return callVia<s32>(k3_00B71490, game::exe::fn::render::setView, self, {a1}); }
inline s32 Camera_SetSystemFogOwner(Word self, Word a1) { return callVia<s32>(k3_00B71940, game::exe::fn::render::BSP_Camera_SetSystemFogOwner, self, {a1}); }
inline DrawSection* MeshObject_GetElement(Word self, Word a1) { return callVia<DrawSection*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return callVia<MeshObject*>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return callVia<s32>(k3_00B73B70, game::exe::fn::menu::setNumbers, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B73BB0, game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline Geometry* MeshObject_Construct(Word self) { return callVia<Geometry*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<MeshObject*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline s32 SystemFogOwner_SetColor08(Word self, Word a1) { return callVia<s32>(k3_00B84C40, game::exe::fn::ocean::fogColour, self, {a1}); }
inline s32 AmbientLight_GetColor(Word self) { return callVia<s32>(k3_00B84C60, game::exe::fn::render::BSP_AmbientLight_GetColor, self); }
inline s32 SystemFogOwner_SetScalar68(Word self, Word a1) { return callVia<s32>(k3_00B84D00, game::exe::fn::ocean::fog68, self, {a1}); }
inline s32 SystemFogOwner_SetScalar6C(Word self, Word a1) { return callVia<s32>(k3_00B84D10, game::exe::fn::ocean::fog6C, self, {a1}); }
inline s32 SystemFogOwner_SetScalar70(Word self, Word a1) { return callVia<s32>(k3_00B84D20, game::exe::fn::ocean::fog70, self, {a1}); }
inline s32 SystemFogOwner_SetScalar78(Word self, Word a1) { return callVia<s32>(k3_00B84D40, game::exe::fn::ocean::fog78, self, {a1}); }
inline s32 SystemFogOwner_SetDirectionalColor28(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B84FA0, game::exe::fn::ocean::fogDirection, self, {a1, a2}); }
inline s32 FogOwner_GetDirectionalColor(Word self, Word a1) { return callVia<s32>(k3_00B84FD0, game::exe::fn::render::BSP_FogOwner_GetDirectionalColor, self, {a1}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return callVia<s32>(k3_00B864C0, game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 OceanHeightGenerator_GetTarget(Word self, Word a1) { return callVia<s32>(k3_00BA7090, game::exe::fn::ai::BSP_OceanHeightGenerator_GetTarget, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton(Word self) { return callVia<RenderCommandQueue*>(k3_004C11F0, game::exe::fn::render::commandQueue, self); }
inline s32 Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_004F9B30, game::exe::fn::other::BSP_Vector3f_Cross, self, edx_, {a1}); }
inline float OceanWaveField_SampleHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0078C890, game::exe::fn::ocean::BSP_OceanWaveField_SampleHeight, self, {a1, a2}); }
}
}
