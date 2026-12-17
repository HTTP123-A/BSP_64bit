#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hba1400_types.h"

namespace game::hba1400 {
constexpr u32 kTable_OceanWaveFieldBase = game::exe::var::rdata::rdata_D63928;   // table of functions
constexpr u32 kTable_OceanWaveFieldBase_ = game::exe::vtable::FieldLifeBase;   // table of functions
constexpr u32 kTable_OceanWaveFieldBase__ = game::exe::vtable::FieldLifeBaseWatched;   // table of functions
constexpr u32 kText_AllLights = game::exe::var::text::AllLights;   // "AllLights"
constexpr u32 kText_EmptyReflection = game::exe::var::text::EmptyReflection;   // "EmptyReflection"
constexpr u32 kText_FloatingObjectScene = game::exe::var::text::FloatingObjectScene;   // "FloatingObjectScene"
constexpr u32 kText_OceanFoam = game::exe::var::text::OceanFoam;   // "OceanFoam"
constexpr u32 kText_OceanSurface = game::exe::var::text::OceanSurface;   // "OceanSurface"
constexpr u32 kText_OceanVelAndDepth = game::exe::var::text::OceanVelAndDepth;   // "OceanVelAndDepth"
constexpr u32 kText_ShadowRender = game::exe::var::text::ShadowRender;   // "ShadowRender"
constexpr u32 kText_Splashes = game::exe::var::text::Splashes;   // "Splashes"
constexpr u32 kText_TheSun = game::exe::var::text::TheSun;   // "TheSun"
constexpr u32 kText_WaterReflection = game::exe::var::text::WaterReflection;   // "WaterReflection"
constexpr u32 kText_WaterRefraction = game::exe::var::text::WaterRefraction;   // "WaterRefraction"
constexpr u32 kText_cCameraViewMat = game::exe::var::text::cCameraViewMat;   // "cCameraViewMat"
constexpr u32 kText_cStaticShot_Size_OffsetX_OffsetY = game::exe::var::text::cStaticShot_Size_OffsetX_OffsetY;   // "cStaticShot_Size_OffsetX_OffsetY"
constexpr u32 kText_ocean_vel_and_depth_mshd = game::exe::var::text::ocean_vel_and_depth_mshd;   // "ocean_vel_and_depth.mshd"
constexpr u32 kText_oceanfoam_mshd = game::exe::var::text::oceanfoam_mshd;   // "oceanfoam.mshd"
constexpr u32 kText_oceanshadow_mshd = game::exe::var::text::oceanshadow_mshd;   // "oceanshadow.mshd"
constexpr u32 kText_oceanshadow_vsampler_mshd = game::exe::var::text::oceanshadow_vsampler_mshd;   // "oceanshadow_vsampler.mshd"
constexpr u32 kText_oceansplash_mshd = game::exe::var::text::oceansplash_mshd;   // "oceansplash.mshd"
constexpr u32 kText_pf43nf43uf44_mvfm = game::exe::var::text::pf43nf43uf44_mvfm;   // "pf43nf43uf44.mvfm"
constexpr u32 kText_position_mvfm = game::exe::var::text::position_mvfm;   // "position.mvfm"
inline Ref<FoliageGroupManager>& g_foliage = global<Ref<FoliageGroupManager>>(game::exe::var::effects::particleWorld);
inline Ref<Device>& g_device = global<Ref<Device>>(game::exe::var::mission::renderer);
namespace exe {
inline void FoliageGroupManager_CreateFloatingParticles(Word self) { callVia<u32>(k3_00AF0F20, game::exe::fn::ocean::BSP_FoliageGroupManager_CreateFloatingParticles, self); }
inline void Material_RegisterFloat4ArrayParameter(Word self, Word name, Word values, Word count) { callVia<u32>(k3_00B18AC0, game::exe::fn::render::floats4, self, {name, values, count}); }
inline void Material_RegisterMatrixParameter(Word self, Word name, Word matrix) { callVia<u32>(k3_00B18B40, game::exe::fn::render::matrix, self, {name, matrix}); }
inline Viewport* Viewport_Construct(Word self) { return callVia<Viewport*>(k3_00B1F850, game::exe::fn::render::startViewport, self); }
inline void Viewport_SetDimensions(Word self, Word size) { callVia<u32>(k3_00B1F940, game::exe::fn::render::viewportSize, self, {size}); }
inline FrameTargets* FrameTargets_Construct(Word self) { return callVia<FrameTargets*>(k3_00B1FBB0, game::exe::fn::render::startTargets, self); }
inline bool D3D9Renderer_CheckVertexTextureRenderTargetFormat(Word self, Word format) { return callVia<bool>(k3_00B20190, game::exe::fn::render::BSP_D3D9Renderer_CheckVertexTextureRenderTargetF, self, {format}); }
inline Model* D3D9Renderer_CreateGeneratedModel(Word name, Word vertexFormat, Word shader, Word primitive, Word vertices, Word primitives, Word indices) { return callRegistersVia<Model*>(k3_00B4C700, game::exe::fn::render::BSP_D3D9Renderer_CreateGeneratedModel, name, vertexFormat, {shader, primitive, vertices, primitives, indices}); }
inline void Node_PropagateRootRegistration(Word self, Word scene) { callVia<u32>(k3_00B6D890, game::exe::fn::ship::initModel, self, {scene}); }
inline void Camera_SetClearFlags(Word self, Word flags) { callVia<u32>(k3_00B6FE10, game::exe::fn::render::clearFlags, self, {flags}); }
inline void* CameraPool_AllocateStaticRawSlot() { return callVia<void*>(k3_00B71930, game::exe::fn::render::takeCamera, 0); }
inline void Camera_SetSystemFogOwner(Word self, Word fog) { callVia<u32>(k3_00B71940, game::exe::fn::render::BSP_Camera_SetSystemFogOwner, self, {fog}); }
inline void Camera_SetViewport(Word self, Word viewport) { callVia<u32>(k3_00B71990, game::exe::fn::render::setViewport, self, {viewport}); }
inline Camera* Camera_Construct(Word self, Word name) { return callVia<Camera*>(k3_00B71A80, game::exe::fn::render::startCamera, self, {name}); }
inline LightingOwner* Scene_GetLightingOwner(Word self) { return callVia<LightingOwner*>(k3_00B72110, game::exe::fn::render::BSP_Scene_GetLightingOwner, self); }
inline void Scene_SetSceneResource(Word self, Word resource) { callVia<u32>(k3_00B723F0, game::exe::fn::files::BSP_Scene_SetSceneResource, self, {resource}); }
inline Scene* NativeScene_Construct(Word self, Word name) { return callVia<Scene*>(k3_00B724E0, game::exe::fn::other::BSP_NativeScene_Construct, self, {name}); }
inline VertexBuffer* Geometry_GetVertexStream(Word self, Word stream) { return callVia<VertexBuffer*>(k3_00B73260, game::exe::fn::effects::vertexStream, self, {stream}); }
inline DrawSection* MeshObject_GetElement(Word self, Word index) { return callVia<DrawSection*>(k3_00B732C0, game::exe::fn::effects::part, self, {index}); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word index) { return callVia<Geometry*>(k3_00B74640, game::exe::fn::effects::geometry, self, {index}); }
inline void* NativeModelPool_AllocateCanonicalSlot() { return callVia<void*>(k3_00B74EB0, game::exe::fn::menu::allocateNode, 0); }
inline Model* GeneratedModel_Construct(Word self, Word name) { return callVia<Model*>(k3_00B75030, game::exe::fn::effects::generatedModel, self, {name}); }
inline s32 Light_GetShadowMapOwner(Word self) { return callVia<s32>(k3_00B7AAB0, game::exe::fn::render::BSP_Light_GetShadowMapOwner, self); }
inline void* DirectionalLightPool_AllocateStaticSlot() { return callVia<void*>(k3_00B7BD40, game::exe::fn::render::BSP_DirectionalLightPool_AllocateStaticSlot, 0); }
inline void DirectionalLight_SetShadowOwner(Word self, Word owner) { callVia<u32>(k3_00B7BDF0, game::exe::fn::render::BSP_DirectionalLight_SetShadowOwner, self, {owner}); }
inline DirectionalLight* DirectionalLight_Construct(Word self, Word name) { return callVia<DirectionalLight*>(k3_00B7C6B0, game::exe::fn::render::BSP_DirectionalLight_Construct, self, {name}); }
inline SceneResource* SceneResource_Construct(Word self, Word name) { return callVia<SceneResource*>(k3_00B83C50, game::exe::fn::files::BSP_SceneResource_Construct, self, {name}); }
inline FogOwner* SystemFogOwner_Construct(Word self) { return callVia<FogOwner*>(k3_00B84E50, game::exe::fn::ocean::startFog, self); }
inline void WeakOwner_Construct(Word self) { callVia<u32>(k3_00925490, game::exe::fn::render::startLinked, self); }
}  // namespace exe
}  // namespace game::hba1400
