// by hand: fix_network, 15.12.2026; the judge: proven
#include "distortion_owner_render_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render_distortion_owner_render {
namespace {
constexpr s32 kMostRenderEntries = 40000;

// a patch of the mod: the list of a frame has room for 40000 entries. Whoever comes later shares the one behind them, instead of writing over other memory
RenderEntry* takeRenderEntry() {
    auto* const list = &g_frameObjects->renderEntries;
    s32 count = list->count;
    while (count < kMostRenderEntries) {
        const s32 seen = _InterlockedCompareExchange(reinterpret_cast<WinLong*>(&list->count), count + 1, count);
        if (seen == count) return list->items.get() + count;
        count = seen;
    }
    return list->items.get() + kMostRenderEntries;
}

// B4F1C0
void DistortionOwner_Render(DistortionOwner* self, Camera* camera) {
    if (self->field_251 != 0) {
        const float x_244 = self->field_244;
        self->field_251 = 0;
        self->field_244 = 1e+09f;
        exe::Camera_SetClearFlags(exe::function_B4CBB0(self->postEffect_1C), 1);
        const s32 primarySurface = exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->renderTextureSurfaceOwner_10);
        exe::PostEffect_SetColor0Surface(self->postEffect_1C, primarySurface);
        auto* texture = exe::ShadowTextureHolder_GetTexture(self->shadowTextureHolder_14);
        exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->postEffect_1C), 0, texture);
        exe::PostEffect_DrawFullscreenPrimitive(self->postEffect_1C, 0);
        exe::Camera_SetClearFlags(exe::function_B4CBB0(self->postEffect_1C), 1);
        const s32 primarySurface2 = exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->shadowTextureHolder_14);
        exe::PostEffect_SetColor0Surface(self->postEffect_1C, primarySurface2);
        auto* texture2 = exe::ShadowTextureHolder_GetTexture(self->renderTextureSurfaceOwner_10);
        exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->postEffect_1C), 0, texture2);
        exe::PostEffect_DrawFullscreenPrimitive(self->postEffect_1C, 0);
        self->field_244 = x_244;
    }
    const s32 primarySurface3 = exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->renderTextureSurfaceOwner_10);
    exe::FrameTargets_SetColorSurface(self->frameTargets_38, 0, primarySurface3);
    callVirtual(g_F8D394.get(), 38, {self->frameTargets_38});
    auto* camera_34 = self->camera_34.get();
    const bool yes = self->field_250 != 0;
    exe::Camera_SetClearFlags(camera_34, yes);
    exe::Camera_ExecuteFrameCommand(self->camera_34);
    self->field_250 = 0;
    auto* generatedModel_C = self->field_3C->generatedModel_C.get();
    while (generatedModel_C) {
        s32* p = pointer<s32>(generatedModel_C->table + 12);
        const s32 currentType = exe::GeneratedModel_GetCurrentType();
        if (call<bool>(u32(*p), generatedModel_C, {currentType})) {
            auto* geometry = exe::GeneratedModel_GetGeometry(generatedModel_C, 0);
            auto* element = exe::MeshObject_GetElement(geometry, 0);
            callVirtual(generatedModel_C, 22 /* AcceptRender */, {self->camera_34, 1.0f});
            RenderEntry* renderEntry = takeRenderEntry();
            exe::RenderEntry_Initialize(renderEntry, 1.0f, element, geometry, generatedModel_C, self->camera_34, 1.0f, 0, 0);
            callVirtual(element->field_20->field_7C->field_9C.get(), 2, {renderEntry});
        }
        generatedModel_C = generatedModel_C->nextSibling.get();
    }
    auto* texture3 = exe::ShadowTextureHolder_GetTexture(self->renderTextureSurfaceOwner_10);
    auto* texture4 = exe::ShadowTextureHolder_GetTexture(self->renderTextureSurfaceOwner_10);
    const s32 result2 = callVirtual<s32>(texture3, 16);
    exe::PostEffect_SampleOffsetsGaussBlur5x5(callVirtual<s32>(texture4, 15), result2, &self->field_40, &self->field_140, 1.0f);
    exe::Camera_SetClearFlags(exe::function_B4CBB0(self->postEffect_1C), 1);
    const s32 primarySurface4 = exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->shadowTextureHolder_14);
    exe::PostEffect_SetColor0Surface(self->postEffect_1C, primarySurface4);
    auto* texture5 = exe::ShadowTextureHolder_GetTexture(self->renderTextureSurfaceOwner_10);
    exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->postEffect_1C), 0, texture5);
    exe::PostEffect_DrawFullscreenPrimitive(self->postEffect_1C, 0);
    exe::Camera_SetClearFlags(exe::function_B4CBB0(self->postEffect_20), 1);
    auto* texture6 = exe::ShadowTextureHolder_GetTexture(self->shadowTextureHolder_14);
    exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->postEffect_20), 0, texture6);
    exe::PostEffect_DrawFullscreenPrimitive(self->postEffect_20, 0);
    if (self->field_260 != 0 && self->field_258 != 0u) {
        u32 value = 0u;
        do {
            SceneNode* sceneNode = pointer<SceneNode>(at<s32>(self->field_254, s32(value) * 8));
            exe::SceneNode_SetVisibilityFactor(sceneNode, 1.0f, 0);
            MeshObject* meshObject = pointer<MeshObject>(at<s32>(self->field_254, s32(value) * 8 + 4));
            auto* element2 = exe::MeshObject_GetElement(meshObject, 0);
            RenderEntry* renderEntry2 = takeRenderEntry();
            exe::RenderEntry_Initialize(renderEntry2, 1.0f, element2, meshObject, sceneNode, camera, 1.0f, 0, 0);
            callVirtual(element2->field_20->field_7C->field_9C.get(), 2, {renderEntry2});
            ++value;
        } while (value < self->field_258);
    }
    auto* renderTextureSurfaceOwner_10 = self->renderTextureSurfaceOwner_10.get();
    self->renderTextureSurfaceOwner_10.address = self->shadowTextureHolder_14.address;
    self->shadowTextureHolder_14.address = addressOf(renderTextureSurfaceOwner_10);
    exe::DistortionOwner_ReleaseObjects(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::bend), "render_distortion_owner_render", "DistortionOwner_Render", GAME_MEMBER(DistortionOwner_Render)},
};
extern "C" const x32::Fn k3a_00B4F1C0 = GAME_MEMBER(DistortionOwner_Render); extern "C" void k3_00B4F1C0(x32::Cpu& c) { k3a_00B4F1C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
