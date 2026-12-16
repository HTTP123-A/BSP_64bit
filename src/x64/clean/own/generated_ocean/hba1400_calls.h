#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hba1400_types.h"

namespace game::hba1400 {
constexpr u32 kTable_OceanWaveFieldBase = 0xD63928;   // table of functions
constexpr u32 kTable_OceanWaveFieldBase_ = 0xD63B5C;   // table of functions
constexpr u32 kTable_OceanWaveFieldBase__ = 0xD63B54;   // table of functions
constexpr u32 kText_AllLights = 0xCE76AC;   // "AllLights"
constexpr u32 kText_EmptyReflection = 0xD63A50;   // "EmptyReflection"
constexpr u32 kText_FloatingObjectScene = 0xD63B40;   // "FloatingObjectScene"
constexpr u32 kText_OceanFoam = 0xD63A94;   // "OceanFoam"
constexpr u32 kText_OceanSurface = 0xD63B0C;   // "OceanSurface"
constexpr u32 kText_OceanVelAndDepth = 0xD63A20;   // "OceanVelAndDepth"
constexpr u32 kText_ShadowRender = 0xD63AE0;   // "ShadowRender"
constexpr u32 kText_Splashes = 0xD63A60;   // "Splashes"
constexpr u32 kText_TheSun = 0xD63AB0;   // "TheSun"
constexpr u32 kText_WaterReflection = 0xD63B30;   // "WaterReflection"
constexpr u32 kText_WaterRefraction = 0xD63B20;   // "WaterRefraction"
constexpr u32 kText_cCameraViewMat = 0xD63ABC;   // "cCameraViewMat"
constexpr u32 kText_cStaticShot_Size_OffsetX_OffsetY = 0xD0E634;   // "cStaticShot_Size_OffsetX_OffsetY"
constexpr u32 kText_ocean_vel_and_depth_mshd = 0xD63A34;   // "ocean_vel_and_depth.mshd"
constexpr u32 kText_oceanfoam_mshd = 0xD63AA0;   // "oceanfoam.mshd"
constexpr u32 kText_oceanshadow_mshd = 0xD63ACC;   // "oceanshadow.mshd"
constexpr u32 kText_oceanshadow_vsampler_mshd = 0xD63AF0;   // "oceanshadow_vsampler.mshd"
constexpr u32 kText_oceansplash_mshd = 0xD63A80;   // "oceansplash.mshd"
constexpr u32 kText_pf43nf43uf44_mvfm = 0xD63A6C;   // "pf43nf43uf44.mvfm"
constexpr u32 kText_position_mvfm = 0xD5EF60;   // "position.mvfm"
inline Ref<FoliageGroupManager>& g_foliage = global<Ref<FoliageGroupManager>>(0xF8C274);
inline Ref<Device>& g_device = global<Ref<Device>>(0xF8D394);
namespace exe {
inline void FoliageGroupManager_CreateFloatingParticles(Word self) { call(0xAF0F20, self); }
inline void Material_RegisterFloat4ArrayParameter(Word self, Word name, Word values, Word count) { call(0xB18AC0, self, {name, values, count}); }
inline void Material_RegisterMatrixParameter(Word self, Word name, Word matrix) { call(0xB18B40, self, {name, matrix}); }
inline Viewport* Viewport_Construct(Word self) { return callVia<Viewport*>(k3_00B1F850, 0xB1F850, self); }
inline void Viewport_SetDimensions(Word self, Word size) { callVia<u32>(k3_00B1F940, 0xB1F940, self, {size}); }
inline FrameTargets* FrameTargets_Construct(Word self) { return callVia<FrameTargets*>(k3_00B1FBB0, 0xB1FBB0, self); }
inline bool D3D9Renderer_CheckVertexTextureRenderTargetFormat(Word self, Word format) { return call<bool>(0xB20190, self, {format}); }
inline Model* D3D9Renderer_CreateGeneratedModel(Word name, Word vertexFormat, Word shader, Word primitive, Word vertices, Word primitives, Word indices) { return callRegisters<Model*>(0xB4C700, name, vertexFormat, {shader, primitive, vertices, primitives, indices}); }
inline void Node_PropagateRootRegistration(Word self, Word scene) { call(0xB6D890, self, {scene}); }
inline void Camera_SetClearFlags(Word self, Word flags) { callVia<u32>(k3_00B6FE10, 0xB6FE10, self, {flags}); }
inline void* CameraPool_AllocateStaticRawSlot() { return call<void*>(0xB71930, 0); }
inline void Camera_SetSystemFogOwner(Word self, Word fog) { call(0xB71940, self, {fog}); }
inline void Camera_SetViewport(Word self, Word viewport) { call(0xB71990, self, {viewport}); }
inline Camera* Camera_Construct(Word self, Word name) { return call<Camera*>(0xB71A80, self, {name}); }
inline LightingOwner* Scene_GetLightingOwner(Word self) { return call<LightingOwner*>(0xB72110, self); }
inline void Scene_SetSceneResource(Word self, Word resource) { call(0xB723F0, self, {resource}); }
inline Scene* NativeScene_Construct(Word self, Word name) { return call<Scene*>(0xB724E0, self, {name}); }
inline VertexBuffer* Geometry_GetVertexStream(Word self, Word stream) { return call<VertexBuffer*>(0xB73260, self, {stream}); }
inline DrawSection* MeshObject_GetElement(Word self, Word index) { return call<DrawSection*>(0xB732C0, self, {index}); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word index) { return call<Geometry*>(0xB74640, self, {index}); }
inline void* NativeModelPool_AllocateCanonicalSlot() { return call<void*>(0xB74EB0, 0); }
inline Model* GeneratedModel_Construct(Word self, Word name) { return call<Model*>(0xB75030, self, {name}); }
inline s32 Light_GetShadowMapOwner(Word self) { return call<s32>(0xB7AAB0, self); }
inline void* DirectionalLightPool_AllocateStaticSlot() { return call<void*>(0xB7BD40, 0); }
inline void DirectionalLight_SetShadowOwner(Word self, Word owner) { call(0xB7BDF0, self, {owner}); }
inline DirectionalLight* DirectionalLight_Construct(Word self, Word name) { return callVia<DirectionalLight*>(k3_00B7C6B0, 0xB7C6B0, self, {name}); }
inline SceneResource* SceneResource_Construct(Word self, Word name) { return callVia<SceneResource*>(k3_00B83C50, 0xB83C50, self, {name}); }
inline FogOwner* SystemFogOwner_Construct(Word self) { return callVia<FogOwner*>(k3_00B84E50, 0xB84E50, self); }
inline void WeakOwner_Construct(Word self) { callVia<u32>(k3_00925490, 0x925490, self); }
}  // namespace exe
}  // namespace game::hba1400
