// xsceneae5550y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneae5550y_calls.h"

namespace game::xsceneae5550y {
namespace {
// AF0C50
// to polish: block left with break
void FoliageGroups_BuildVisibleSet(FoliageGroups* self, Transform* transform, Transform* transform2) {
    ++self->field_20;
    self->transform_1C.address = addressOf(transform);
    exe::ParticleManagerPointers_Resize(&self->field_10, 0);
    auto* frameJobPool_4 = self->frameJobPool_4.get();
    auto* frameJobPool = advance(frameJobPool_4, self->field_8 * 4);
    s32 value{};
    if (frameJobPool_4 == frameJobPool) {
        value = 0;
    }
    else {
        value = 0;
        do {
            auto* sceneNode_0 = frameJobPool_4->sceneNode_0.get();
            if ((sceneNode_0->field_18C->field_70 != 1 || transform->field_198 != 0) && exe::NativeParticleModel_UpdateVisibility(sceneNode_0, transform)) {
                const s32 classifySphere = exe::NativeCamera_ClassifySphere(transform, callVirtual<s32>(sceneNode_0, 18));
                auto* singleton = exe::DebugRenderFlags_GetSingleton(0);
                if (singleton->field_4 != 0) {
                    auto* global_F8D394 = g_F8D394.get();
                    s32* p = pointer<s32>(*global_F8D394 + 200);
                    const s32 result = callVirtual<s32>(sceneNode_0, 18);
                    call(u32(*p), global_F8D394, {result, transform, classifySphere});
                }
                s32 value2{};
                if (classifySphere == 2730 && (sceneNode_0->field_18C->field_7A == 0 || exe::NativeCamera_ClassifySphere(transform2, callVirtual<s32>(sceneNode_0, 18)) == 2730)) {
                    value2 = 0;
                }
                else {
                    value2 = 1;
                }
                exe::SceneNode_SetVisibilityFactor(sceneNode_0, float(u8(value2) != 0), 0);
                if (u8(value2) != 0) value = value + sceneNode_0->field_1F8 * 4;
            }
            frameJobPool_4 = advance(frameJobPool_4, 4);
        } while (frameJobPool_4 != frameJobPool);
    }
    s32 value3{};
    do {
        if (value != 0) {
            auto* generatedModel_24 = self->generatedModel_24.get();
            if (generatedModel_24) {
                auto* element = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(generatedModel_24, 0), 0);
                self->field_28 = callVirtual<s32>(element->field_3C.get(), 4, {value, 0, 0});
                value3 = 1;
                break;
            }
        }
        value3 = 0;
    } while (false);
    if (!(transform->flags & 2)) exe::Transform_RefreshWorldMatrix(transform);
    exe::Camera_GetViewMatrix(transform);
    exe::Camera_GetViewProjectionMatrix(transform);
    auto* frameJobPool_42 = self->frameJobPool_4.get();
    auto* frameJobPool2 = advance(frameJobPool_42, self->field_8 * 4);
    for (; frameJobPool_42 != frameJobPool2; frameJobPool_42 = advance(frameJobPool_42, 4)) {
        auto* sceneNode_02 = frameJobPool_42->sceneNode_0.get();
        if (sceneNode_02->scale != 0.0f && sceneNode_02->field_1F8 == 0) {
            auto* singleton2 = exe::FrameJobPool_GetSingleton(frameJobPool2);
            callVirtual(&singleton2->field_4, 1, {exe::GraphicsSingleton_00f8c278_Get(0), sceneNode_02});
        }
    }
    auto* singleton3 = exe::FrameJobPool_GetSingleton(frameJobPool2);
    call(u32(singleton3->field_4->field_8), &singleton3->field_4, {1});
    auto* frameJobPool_43 = self->frameJobPool_4.get();
    auto* frameJobPool3 = advance(frameJobPool_43, self->field_8 * 4);
    s32 value4{};
    if (frameJobPool_43 == frameJobPool3) {
        value4 = 0;
    }
    else {
        value4 = 0;
        do {
            auto* sceneNode_03 = frameJobPool_43->sceneNode_0.get();
            if (sceneNode_03->scale != 0.0f) {
                if (sceneNode_03->field_1F8 != 0) exe::NativeParticleModel_BuildFrameGeometry(sceneNode_03, transform);
                value4 += sceneNode_03->field_1F8;
            }
            frameJobPool_43 = advance(frameJobPool_43, 4);
        } while (frameJobPool_43 != frameJobPool3);
    }
    auto* generatedModel_242 = self->generatedModel_24.get();
    if (generatedModel_242) {
        if (u8(value3) != 0) {
            auto* element2 = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(generatedModel_242, 0), 0);
            callVirtual(element2->field_3C.get(), 5);
            self->field_28 = 0;
        }
        exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self->generatedModel_24, 0), 0)->field_10 = value4 * 4;
        exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self->generatedModel_24, 0), 0)->field_18 = value4 * 2;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::BSP_FoliageGroups_BuildVisibleSet), "auto_scene", "FoliageGroups_BuildVisibleSet", GAME_MEMBER(FoliageGroups_BuildVisibleSet)},
};
const bool installed = install(rows);
}  // namespace
}
