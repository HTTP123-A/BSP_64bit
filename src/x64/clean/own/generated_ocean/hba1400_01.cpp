#include "own/camera_input/lens.h"
#include "own/weapons/scale_fire.h"
// by hand: fix_scene, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "hba1400_calls.h"

namespace game::hba1400 {
namespace {
// BA1400
enum VertexBufferFunction { kLock = 4, kUnlock = 5 };
enum NodeFunction { kAttachToScene = 20 };
constexpr s32 kFormat16Float4 = 113, kTriangles = 4;

const char* textAt(u32 address) { return pointer<char>(address); }

Scene* newScene(u32 name) {
    void* room = allocate(36);
    if (!room) return nullptr;
    const OwnedString text(textAt(name));
    return exe::NativeScene_Construct(room, &text);
}

Model* newModel(u32 name, u32 vertexFormat, u32 shader, s32 vertices, s32 primitives) {
    const OwnedString shaderText(textAt(shader)), formatText(textAt(vertexFormat)), nameText(textAt(name));
    return exe::D3D9Renderer_CreateGeneratedModel(&nameText, &formatText, &shaderText, kTriangles, vertices, primitives, 0);
}

Geometry* geometryOf(Model* model) { return exe::GeneratedModel_GetGeometry(model, 0); }
Material* materialOf(Model* model) { return exe::MeshObject_GetElement(geometryOf(model), 0)->material.get(); }

// one triangle that is larger than any view
void coverSea(Model* model) {
    auto* buffer = exe::Geometry_GetVertexStream(geometryOf(model), 0);
    auto* corner = callVirtual<Vec3*>(buffer, kLock, {0, 0, 0});
    const float kFar = ::scale_fire::oceanExtent();   // ours [scale_fire] big_map: 400 km (game optics::oceanExtent 50 km)
    corner[0] = {0.0f, 0.0f, kFar};
    corner[1] = {kFar, 0.0f, -kFar};
    corner[2] = {-kFar, 0.0f, -kFar};
    callVirtual(buffer, kUnlock);
}

Camera* newCamera(u32 name) {
    void* room = exe::CameraPool_AllocateStaticRawSlot();
    if (!room) return nullptr;
    const OwnedString text(textAt(name));
    return exe::Camera_Construct(room, &text);
}

// the targets, a view of 512 x 512 and fog of its own
void prepareCamera(Camera* camera, Ref<FrameTargets>& targets) {
    exe::Camera_SetClearFlags(camera, 7);
    void* targetsRoom = allocate(64);
    targets.address = addressOf(targetsRoom ? exe::FrameTargets_Construct(targetsRoom) : nullptr);
    void* viewportRoom = allocate(52);
    Viewport* viewport = viewportRoom ? exe::Viewport_Construct(viewportRoom) : nullptr;
    exe::Camera_SetViewport(camera, viewport);
    const s32 size[2] = {512, 512};
    exe::Viewport_SetDimensions(viewport, size);
    letGo(viewport);
    void* fogRoom = allocate(148);
    FogOwner* fog = fogRoom ? exe::SystemFogOwner_Construct(fogRoom) : nullptr;
    exe::Camera_SetSystemFogOwner(camera, fog);
    letGo(fog);
}

void clearFields(OceanWaveField* self) {
    self->floatingScene.address = 0;
    self->field_84 = 0;
    for (s32& field : self->field_A0) field = 0;
    self->field_114 = 20.0f;
    self->field_BC = 0;
    self->scene.address = 0;
    self->field_C4 = 0;
    self->reflectionCamera.address = 0;
    self->field_CC = 0;
    self->refractionCamera.address = 0;
    self->field_E4 = 0;
    self->field_E8 = 0;
    self->field_F0 = 0;
    self->field_F4 = 0;
    self->field_F8 = 1;
    self->field_118 = 0.5f;
    self->surface.address = 0;
    self->foam.address = 0;
    self->field_124 = 0;
    self->field_12C = 0;
    self->field_130 = 0;
    for (s32& field : self->field_27C) field = 0;
    for (s32& field : self->field_2AC) field = 0;
    self->field_498 = 0;
    self->field_49C = 0;
    self->shadow.address = 0;
    self->emptyScene.address = 0;
    self->field_4E8 = 0;
    self->field_4F0 = 0;
    for (s32& field : self->field_4F8) field = 0;
    self->splashes.address = 0;
    for (s32& field : self->field_5F4) field = 0;
    self->sun.address = 0;
    self->reflectionTargets.address = 0;
    for (s32& field : self->field_60C) field = 0;
}

void makeCameras(OceanWaveField* self) {
    self->reflectionCamera.address = addressOf(newCamera(kText_WaterReflection));
    prepareCamera(self->reflectionCamera.get(), self->reflectionTargets);
    self->refractionCamera.address = addressOf(newCamera(kText_WaterRefraction));
    prepareCamera(self->refractionCamera.get(), self->refractionTargets);
}

void makeSurface(OceanWaveField* self) {
    void* room = exe::NativeModelPool_AllocateCanonicalSlot();
    Model* surface{};
    if (room) {
        const OwnedString name(textAt(kText_OceanSurface));
        surface = exe::GeneratedModel_Construct(room, &name);
    }
    self->surface.address = addressOf(surface);
    exe::Node_PropagateRootRegistration(self->surface, self->scene);
}

void makeShadow(OceanWaveField* self) {
    const u32 shader = self->hasVertexTextures == 0 ? kText_oceanshadow_mshd : kText_oceanshadow_vsampler_mshd;
    self->shadow.address = addressOf(newModel(kText_ShadowRender, kText_position_mvfm, shader, 3, 1));
    Model* shadow = self->shadow.get();
    exe::Node_PropagateRootRegistration(shadow, self->floatingScene);
    {
        const OwnedString name(textAt(kText_cStaticShot_Size_OffsetX_OffsetY));
        exe::Material_RegisterFloat4ArrayParameter(materialOf(shadow), &name, self->shadowShot, 1);
    }
    {
        const OwnedString name(textAt(kText_cCameraViewMat));
        exe::Material_RegisterMatrixParameter(materialOf(shadow), &name, &self->cameraView);
    }
    coverSea(shadow);
}

// the scene of the floating objects gets a light that shares the shadows of the sun
void lightFloatingScene(OceanWaveField* self) {
    void* resourceRoom = allocate(60);
    SceneResource* resource{};
    if (resourceRoom) {
        const OwnedString name(textAt(kText_AllLights));
        resource = exe::SceneResource_Construct(resourceRoom, &name);
    }
    exe::Scene_SetSceneResource(self->floatingScene, resource);
    letGo(resource);
    const auto head = exe::Scene_GetLightingOwner(self->scene)->lights;
    const auto first = head->next;
    checked::checkIterator(first.address != head.address);
    Light* light = first->light.get();
    void* sunRoom = exe::DirectionalLightPool_AllocateStaticSlot();
    DirectionalLight* sun{};
    if (sunRoom) {
        const OwnedString name(textAt(kText_TheSun));
        sun = exe::DirectionalLight_Construct(sunRoom, &name);
    }
    self->sun.address = addressOf(sun);
    exe::DirectionalLight_SetShadowOwner(self->sun, exe::Light_GetShadowMapOwner(light));
    callVirtual(self->sun.get(), kAttachToScene, {exe::Scene_GetLightingOwner(self->floatingScene), 1});
    callVirtual(self->shadow.get(), kAttachToScene, {exe::Scene_GetLightingOwner(self->floatingScene), 1});
}

OceanWaveField* OceanWaveFieldBase_Construct(OceanWaveField* self, Scene* scene) {
    exe::WeakOwner_Construct(&self->weakOwner);
    self->vtable = kTable_OceanWaveFieldBase_;
    self->weakOwner.vtable = kTable_OceanWaveFieldBase__;
    clearFields(self);
    self->hasVertexTextures = exe::D3D9Renderer_CheckVertexTextureRenderTargetFormat(g_device, kFormat16Float4);
    const float shot[4] = {5000.0f, 0.0f, 0.0f, 0.0f};
    std::copy(shot, shot + 4, self->shadowShot);
    self->field_D4 = 0.5f;
    self->field_20 = 1.0f;
    self->field_D8 = 0.05f;
    for (float& field : self->field_34) field = 1.0f;
    self->field_E0 = 0;
    self->field_DC = 0;

    self->floatingScene.address = addressOf(newScene(kText_FloatingObjectScene));
    exe::FoliageGroupManager_CreateFloatingParticles(g_foliage);
    exe::Node_PropagateRootRegistration(g_foliage->floatingParticles, self->floatingScene);
    makeCameras(self);
    self->field_B0 = 300.0f;
    self->field_B4 = 0.0033333334f;
    self->field_B8 = 1.4f;
    self->field_24 = 0.0f;
    Scene* before = self->scene.get();
    if (before != scene) {
        self->scene.address = addressOf(scene);
        hold(scene);
        letGo(before);
    }
    self->field_278 = 0;
    self->field_274 = 0;
    makeSurface(self);
    const float waves[8] = {0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 3.0f};
    std::copy(waves, waves + 8, self->field_28C);
    makeShadow(self);
    lightFloatingScene(self);
    self->foam.address = addressOf(newModel(kText_OceanFoam, kText_position_mvfm, kText_oceanfoam_mshd, 3, 1));
    coverSea(self->foam.get());
    self->splashes.address = addressOf(newModel(kText_Splashes, kText_pf43nf43uf44_mvfm, kText_oceansplash_mshd, 0, 0));
    self->emptyScene.address = addressOf(newScene(kText_EmptyReflection));
    for (float& field : self->field_104) field = -1e+10f;
    Model* depth = newModel(kText_OceanVelAndDepth, kText_position_mvfm, kText_ocean_vel_and_depth_mshd, 3, 1);
    exe::Node_PropagateRootRegistration(depth, scene);
    coverSea(depth);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::fieldBase), "auto_ocean", "OceanWaveFieldBase_Construct", GAME_MEMBER(OceanWaveFieldBase_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
