// xrenderb0f1c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xrenderb0f1c0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb0f1c0e {
namespace {
// B0F1C0
RenderBatchPreparationJob* RenderBatchPreparationJob_SecondaryDeletingThunk(RenderBatchPreparationJob* self, u32 arg1) {
    return exe::RenderBatchPreparationJob_ScalarDeletingDestructor(advance(self, -4), arg1);
}

// B0F210
RenderBatchPreparationJob* RenderBatchPreparationJob_ScalarDeletingDestructor(RenderBatchPreparationJob* self, u32 arg1) {
    auto* p = !self ? nullptr : &self->global00f8d444;
    g_F8D444 = 0;
    *p = kText_A;
    if (arg1 & 1) exe::free(self);
    return self;
}

// B0F6E0
// to polish: 36 places without a name, long
void RenderResources_ReleaseMembers_B0F6E0(RenderResources* self) {
    exe::RenderServiceTextureHelper_ReleaseAuxiliaries(self->renderServiceTextureHelper_34);
    auto* child_50 = self->field_50.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_50) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_50, 4)}) == 0) callVirtual(child_50, 0);
        self->field_50.address = 0;
    }
    auto* child_1D0 = self->field_1D0.get();
    if (child_1D0) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_1D0, 4)}) == 0) callVirtual(child_1D0, 0);
        self->field_1D0.address = 0;
    }
    auto* child_44 = self->field_44.get();
    if (child_44) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_44, 4)}) == 0) callVirtual(child_44, 0);
        self->field_44.address = 0;
    }
    auto* child_48 = self->field_48.get();
    if (child_48) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_48, 4)}) == 0) callVirtual(child_48, 0);
        self->field_48.address = 0;
    }
    auto* child_4C = self->field_4C.get();
    if (child_4C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_4C, 4)}) == 0) callVirtual(child_4C, 0);
        self->field_4C.address = 0;
    }
    auto* child_2C = self->field_2C.get();
    if (child_2C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_2C, 4)}) == 0) callVirtual(child_2C, 0);
        self->field_2C.address = 0;
    }
    auto* renderChild_650 = self->renderChild_650.get();
    if (renderChild_650) {
        if (call<s32>(u32(global_CE2220), 0, {advance(renderChild_650, 4)}) == 0) callVirtual(renderChild_650, 0);
        self->renderChild_650.address = 0;
    }
    auto* renderChild_658 = self->renderChild_658.get();
    if (renderChild_658) {
        if (call<s32>(u32(global_CE2220), 0, {advance(renderChild_658, 4)}) == 0) callVirtual(renderChild_658, 0);
        self->renderChild_658.address = 0;
    }
    auto* renderChild_65C = self->renderChild_65C.get();
    if (renderChild_65C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(renderChild_65C, 4)}) == 0) callVirtual(renderChild_65C, 0);
        self->renderChild_65C.address = 0;
    }
    auto* child_664 = self->field_664.get();
    if (child_664) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_664, 4)}) == 0) callVirtual(child_664, 0);
        self->field_664.address = 0;
    }
    auto* child_18 = self->field_18.get();
    if (child_18) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_18, 4)}) == 0) callVirtual(child_18, 0);
        self->field_18.address = 0;
    }
    auto* child_20 = self->field_20.get();
    if (child_20) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_20, 4)}) == 0) callVirtual(child_20, 0);
        self->field_20.address = 0;
    }
    auto* child_24 = self->field_24.get();
    if (child_24) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_24, 4)}) == 0) callVirtual(child_24, 0);
        self->field_24.address = 0;
    }
    auto* child_28 = self->field_28.get();
    if (child_28) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_28, 4)}) == 0) callVirtual(child_28, 0);
        self->field_28.address = 0;
    }
    auto* child_38 = self->field_38.get();
    if (child_38) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_38, 4)}) == 0) callVirtual(child_38, 0);
        self->field_38.address = 0;
    }
    auto* child_3C = self->field_3C.get();
    if (child_3C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_3C, 4)}) == 0) callVirtual(child_3C, 0);
        self->field_3C.address = 0;
    }
    auto* child_40 = self->field_40.get();
    if (child_40) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_40, 4)}) == 0) callVirtual(child_40, 0);
        self->field_40.address = 0;
    }
    auto* child_1CC = self->field_1CC.get();
    if (child_1CC) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_1CC, 4)}) == 0) callVirtual(child_1CC, 0);
        self->field_1CC.address = 0;
    }
    auto* child_1D4 = self->field_1D4.get();
    if (child_1D4) {
        if (call<s32>(u32(global_CE2220), 0, {&child_1D4->field_4}) == 0) callVirtual(child_1D4, 0);
        self->field_1D4.address = 0;
    }
    auto* frameTargets_1C8 = self->frameTargets_1C8.get();
    if (frameTargets_1C8) {
        if (call<s32>(u32(global_CE2220), 0, {advance(frameTargets_1C8, 4)}) == 0) {
            callVirtual(frameTargets_1C8, 0 /* InvokeDeletingDestructor */);
        }
        self->frameTargets_1C8.address = 0;
    }
    auto* child_1D42 = self->field_1D4.get();
    if (child_1D42) {
        if (call<s32>(u32(global_CE2220), 0, {&child_1D42->field_4}) == 0) callVirtual(child_1D42, 0);
        self->field_1D4.address = 0;
    }
    auto* child_70 = self->field_70.get();
    if (child_70) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_70, 4)}) == 0) callVirtual(child_70, 0);
        self->field_70.address = 0;
    }
    auto* child_74 = self->field_74.get();
    if (child_74) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_74, 4)}) == 0) callVirtual(child_74, 0);
        self->field_74.address = 0;
    }
    auto* child_80 = self->field_80.get();
    if (child_80) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_80, 4)}) == 0) callVirtual(child_80, 0);
        self->field_80.address = 0;
    }
    auto* child_1C = self->field_1C.get();
    if (child_1C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_1C, 4)}) == 0) callVirtual(child_1C, 0);
        self->field_1C.address = 0;
    }
    auto* child_60 = self->field_60.get();
    if (child_60) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_60, 4)}) == 0) callVirtual(child_60, 0);
        self->field_60.address = 0;
    }
    auto* child_64 = self->field_64.get();
    if (child_64) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_64, 4)}) == 0) callVirtual(child_64, 0);
        self->field_64.address = 0;
    }
    auto* child_6C = self->field_6C.get();
    if (child_6C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_6C, 4)}) == 0) callVirtual(child_6C, 0);
        self->field_6C.address = 0;
    }
    auto* child_68 = self->field_68.get();
    if (child_68) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_68, 4)}) == 0) callVirtual(child_68, 0);
        self->field_68.address = 0;
    }
    auto* renderChild_654 = self->renderChild_654.get();
    if (renderChild_654) {
        if (call<s32>(u32(global_CE2220), 0, {advance(renderChild_654, 4)}) == 0) callVirtual(renderChild_654, 0);
        self->renderChild_654.address = 0;
    }
    auto* child_78 = self->field_78.get();
    if (child_78) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_78, 4)}) == 0) callVirtual(child_78, 0);
        self->field_78.address = 0;
    }
    auto* child_7C = self->field_7C.get();
    if (child_7C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_7C, 4)}) == 0) callVirtual(child_7C, 0);
        self->field_7C.address = 0;
    }
    auto* child_30 = self->field_30.get();
    if (child_30) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_30, 4)}) == 0) callVirtual(child_30, 0);
        self->field_30.address = 0;
    }
    auto* child_660 = self->field_660.get();
    if (child_660) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_660, 4)}) == 0) callVirtual(child_660, 0);
        self->field_660.address = 0;
    }
    auto* child_10 = self->field_10.get();
    if (child_10) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_10, 4)}) == 0) callVirtual(child_10, 0);
        self->field_10.address = 0;
    }
    auto* child_66C = self->field_66C.get();
    if (child_66C) {
        if (call<s32>(u32(global_CE2220), 0, {&child_66C->field_4}) == 0) callVirtual(child_66C, 0);
        self->field_66C.address = 0;
    }
    auto* child_670 = self->field_670.get();
    if (child_670) {
        if (call<s32>(u32(global_CE2220), 0, {&child_670->field_4}) == 0) callVirtual(child_670, 0);
        self->field_670.address = 0;
    }
    auto* child_674 = self->field_674.get();
    if (child_674) {
        if (call<s32>(u32(global_CE2220), 0, {&child_674->field_4}) == 0) callVirtual(child_674, 0);
        self->field_674.address = 0;
    }
    auto* child_678 = self->field_678.get();
    if (child_678) {
        if (call<s32>(u32(global_CE2220), 0, {&child_678->field_4}) == 0) callVirtual(child_678, 0);
        self->field_678.address = 0;
    }
    auto* child_54 = self->field_54.get();
    if (child_54) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_54, 4)}) == 0) callVirtual(child_54, 0);
        self->field_54.address = 0;
    }
    auto* child_5C = self->field_5C.get();
    if (child_5C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_5C, 4)}) == 0) callVirtual(child_5C, 0);
        self->field_5C.address = 0;
    }
    auto* child_58 = self->field_58.get();
    if (child_58) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_58, 4)}) == 0) callVirtual(child_58, 0);
        self->field_58.address = 0;
    }
    self->field_1C4 = 0;
}

// B0FC00
void RenderResources_ReleaseMembers_B0FC00(RenderResources* self) {
    exe::RenderResources_ReleaseMembers(self);
}

// B0FC10
void RenderResources_ResizeDepthTarget(RenderResources* self, s32 arg1, s32 arg2, u32) {
    auto* frameTargets_1C8 = self->frameTargets_1C8.get();
    if (frameTargets_1C8) {
        exe::FrameTargets_SetDepthSurface(frameTargets_1C8, 0);
        auto* result = callVirtual<Object_41*>(g_F8D394.get(), 37, {arg1, arg2, 75, 0, 0, 1});
        exe::FrameTargets_SetDepthSurface(self->frameTargets_1C8, result);
        if (result && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(result, 4)}) == 0) callVirtual(result, 0);
    }
}

// B0FEB0
void RenderResources_ResetRemapTextures(RenderResources* self) {
    auto* renderChild_65C = self->renderChild_65C.get();
    if (renderChild_65C) exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(renderChild_65C), 2, 0);
    auto* renderChild_658 = self->renderChild_658.get();
    if (renderChild_658) exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(renderChild_658), 2, 0);
    auto* renderChild_654 = self->renderChild_654.get();
    if (renderChild_654) exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(renderChild_654), 2, 0);
    auto* renderChild_650 = self->renderChild_650.get();
    if (renderChild_650) exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(renderChild_650), 2, 0);
    auto* child_66C = self->field_66C.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_66C) {
        if (call<s32>(u32(global_CE2220), 0, {&child_66C->field_4}) == 0) callVirtual(child_66C, 0);
        self->field_66C.address = 0;
    }
    auto* child_670 = self->field_670.get();
    if (child_670) {
        if (call<s32>(u32(global_CE2220), 0, {&child_670->field_4}) == 0) callVirtual(child_670, 0);
        self->field_670.address = 0;
    }
    auto* child_674 = self->field_674.get();
    if (child_674) {
        if (call<s32>(u32(global_CE2220), 0, {&child_674->field_4}) == 0) callVirtual(child_674, 0);
        self->field_674.address = 0;
    }
    auto* child_678 = self->field_678.get();
    if (child_678) {
        if (call<s32>(u32(global_CE2220), 0, {&child_678->field_4}) == 0) callVirtual(child_678, 0);
        self->field_678.address = 0;
    }
}

// B101C0
// to polish: block left with break
void SceneRenderer_SubmitSceneRender(SceneRenderer* self, s32 arg1, Transform* transform) {
    auto* transform_1C0 = self->transform_1C0.get();
    if (transform_1C0 && transform_1C0->field_44 == 0) {
        self->field_22C = 1;
    }
    else {
        self->field_22C = 0;
    }
    Object_47 local{};
    if (self->field_22C != 0) {
        auto* result = callVirtual<Object_48*>(g_1090AB0.get(), 7);
        auto* transform_1C02 = self->transform_1C0.get();
        const float x = float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8)));
        if (!(transform_1C02->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_1C02);
        local.field_0 = transform_1C02->field_120;
        auto* vector3f = &self->field_19C;
        local.field_4 = transform_1C02->field_124;
        local.field_8 = transform_1C02->field_128;
        const float x2 = self->field_244 + (local.field_0 - self->field_1B4) / x;
        const float x3 = self->field_248 + (local.field_4 - self->field_1B8) / x;
        const float x4 = self->field_24C + (local.field_8 - self->field_1BC) / x;
        vector3f->field_0 = x2;
        vector3f->field_4 = x3;
        vector3f->field_8 = x4;
        self->field_244 = 0.0f;
        self->field_248 = 0.0f;
        self->field_24C = 0.0f;
        self->field_1B0 = exe::Vector3f_Length(vector3f);
        auto* transform_1C03 = self->transform_1C0.get();
        if (!(transform_1C03->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_1C03);
        const float x_124 = transform_1C03->field_124;
        const float x_128 = transform_1C03->field_128;
        self->field_1B4 = transform_1C03->field_120;
        self->field_1B8 = x_124;
        self->field_1BC = x_128;
    }
    s32 value_22C{};
    do {
        value_22C = self->field_22C;
        if (u8(value_22C) == 0) {
            self->field_22D = 0;
        }
        else {
            if (!(self->field_1B0 > self->field_238) || self->field_219 == 0) {
                if (u8(value_22C) == 0 || self->field_22D == 0) {
                    self->field_22D = 0;
                    break;
                }
                const float x_238 = self->field_238;
                if (!(self->field_1B0 > x_238 - x_238 * 0.05f)) {
                    self->field_22D = 0;
                    break;
                }
            }
            self->field_22D = 1;
        }
    } while (false);
    do {
        float x5{};
        if (self->field_22D == 0) {
            if (u8(value_22C) == 0) break;
            x5 = 1.0f;
        }
        else {
            x5 = 0.0f;
        }
        exe::SceneNode_SetVisibilityFactor(self->transform_1C0, x5, 0);
    } while (false);
    auto* allocate2 = as<RenderCommand>(allocate(68u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        exe::RenderCommand_Construct(allocate2, arg1, transform, self->field_1D4);
        allocate2->key = kTable_SceneRenderer;
    }
    if (!(transform->flags & 2)) exe::Transform_RefreshWorldMatrix(transform);
    if (-5.0f > transform->field_124) {
        local.field_0 = 0.0f;
        local.field_8 = 0.0f;
        local.field_4 = -1.0f;
        local.field_C = 2.0f;
        exe::Camera_SetExtraClipPlane(transform, &local);
    }
    else {
        exe::Camera_ClearExtraClipPlane(transform);
    }
    exe::ShadowQueue_AppendCommand(exe::RenderCommandQueue_GetSingleton(0), allocate2, 1);
    local.field_0 = 0.0f;
    local.field_4 = 5e-44f;
    local.field_8 = 1.29e-43f;
    exe::RenderCommandQueue_SetLastCommandMetadata(exe::RenderCommandQueue_GetSingleton(0), &local);
    if (self->field_B0 != 0) {
        auto* transform_10 = self->transform_10.get();
        if (transform_10 != transform) {
            self->transform_10.address = addressOf(transform);
            hold(transform);
            if (transform_10 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&transform_10->field_4}) == 0) {
                callVirtual(transform_10, 0);
            }
        }
    }
}

// B10500
void SceneRenderer_DrawExcludedMotionBlurNode(SceneRenderer* self, RenderCommand* renderCommand, s32 arg2) {
    if (self->field_22C == 0) return;
    auto* camera = exe::RenderCommand_GetCamera(renderCommand);
    const s32 value_188 = camera->field_188;
    exe::SceneNode_SetVisibilityFactor(self->transform_1C0, 1.0f, 0);
    exe::Camera_SetClearFlags(exe::RenderCommand_GetCamera(renderCommand), 0);
    auto* camera2 = exe::RenderCommand_GetCamera(renderCommand);
    const s32 root = camera2->root;
    auto* singleton = exe::RenderCommandQueue_GetSingleton(renderCommand);
    auto* transform_1C0 = self->transform_1C0.get();
    exe::RenderCommandQueue_SubmitDrawable(singleton, root, exe::RenderCommand_GetCamera(renderCommand), arg2, transform_1C0);
    exe::RenderCommandQueue_ExecuteAndPopLast(exe::RenderCommandQueue_GetSingleton(0));
    exe::Camera_SetClearFlags(exe::RenderCommand_GetCamera(renderCommand), value_188);
    exe::SceneNode_SetVisibilityFactor(self->transform_1C0, 0, 0);
}

// B105B0
Object_52* SceneRenderer_FindStatsFilterName(SceneRenderer* self, Object_52* object, Object_53* object2) {
    auto* child_4 = self->field_69C.field_4.get();
    auto* object3 = &self->field_69C;
    checked::checkIteratorRange(addressOf(child_4), object3->field_8.address);
    for (;;) {
        auto* child_8 = object3->field_8.get();
        checked::checkIteratorRange(object3->field_4.address, addressOf(child_8));
        checked::checkIterator(addressOf(object3) == addressOf(object3));
        if (child_4 == child_8) break;
        checked::checkIterator(addressOf(child_4) < object3->field_8.address);
        const s32 value_0 = object2->field_0;
        const s32 value_02 = child_4->field_0;
        if (value_0 == value_02) {
            s32 stricmp{};
            if (value_0 == 0) {
                stricmp = value_02 != 0 ? -1 : 0;
            }
            else if (value_02 == 0) {
                stricmp = 1;
            }
            else {
                stricmp = exe::stricmp(object2->field_4, child_4->field_4);
            }
            if (stricmp == 0) {
                object->field_0.address = addressOf(object3);
                object->field_4.address = addressOf(child_4);
                return object;
            }
        }
        checked::checkIterator(addressOf(child_4) < object3->field_8.address);
        child_4 = advance(child_4, 8);
    }
    auto* child_82 = object3->field_8.get();
    const u32 first = object3->field_4.address;
    object->field_0.address = 0;
    checked::checkIteratorRange(first, addressOf(child_82));
    object->field_0.address = addressOf(object3);
    object->field_4.address = addressOf(child_82);
    return object;
}

// B13070
MaterialRecord* MaterialRecord_CopyConstruct(MaterialRecord* self, Object_57* object) {
    self->field_0 = object->field_0;
    std::memcpy(&self->field_4, &object->field_4, 56u);
    std::memcpy(&self->field_3C, &object->field_3C, 56u);
    std::memcpy(&self->field_74, &object->field_74, 56u);
    std::memcpy(&self->field_AC, &object->field_AC, 56u);
    std::memcpy(&self->field_E4, &object->field_E4, 56u);
    auto* string = &self->field_11C;
    auto* string2 = &object->field_11C;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    auto* string3 = &self->field_124;
    auto* string4 = &object->field_124;
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string4);
    return self;
}

// B13180
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_B13180(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebx;
    word8 = ebp;
    ebp = arg1;
    eax = memory<u32>(ebp);
    wordC = esi;
    esi = ecx;
    memory<u32>(esi) = eax;
    eax = ebp;
    word10 = edi;
    ecx = esi + 4;
    eax -= esi;
    edx = 0xEu;
    goto atB131A0;
atB131A0:
    edi = memory<u32>(eax + ecx);
    memory<u32>(ecx) = edi;
    ecx += 4;
    edx -= 1;
    if (edx != 0) goto atB131A0;
    ecx = esi + 0x3C;
    edx = 0xEu;
atB131B5:
    edi = memory<u32>(ecx + eax);
    memory<u32>(ecx) = edi;
    ecx += 4;
    edx -= 1;
    if (edx != 0) goto atB131B5;
    ecx = esi + 0x74;
    edx = 0xEu;
    ebx = ebx;
atB131D0:
    edi = memory<u32>(ecx + eax);
    memory<u32>(ecx) = edi;
    ecx += 4;
    edx -= 1;
    if (edx != 0) goto atB131D0;
    ecx = esi + 0xAC;
    edx = 0xEu;
atB131E8:
    edi = memory<u32>(ecx + eax);
    memory<u32>(ecx) = edi;
    ecx += 4;
    edx -= 1;
    if (edx != 0) goto atB131E8;
    ecx = esi + 0xE4;
    edx = 0xEu;
atB13200:
    edi = memory<u32>(ecx + eax);
    memory<u32>(ecx) = edi;
    ecx += 4;
    edx -= 1;
    if (edx != 0) goto atB13200;
    edi = ebp + 0x11C;
    ebx = esi + 0x11C;
    if (ebx == edi) goto atB13241;
    ecx = memory<u32>(edi);
    word14 = 1;
    word18 = ecx;
    ecx = ebx;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_RendererRecord_Assign + 0xA9);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto atB13241;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edi + 4);
    ecx = memory<u32>(ebx + 4);
    word14 = edx;
    word18 = eax;
    word1C = ecx;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_RendererRecord_Assign + 0xBE);  // _memcpy
atB13241:
    edi = ebp + 0x124;
    ebx = esi + 0x124;
    if (ebx == edi) goto atB13275;
    edx = memory<u32>(edi);
    word14 = 1;
    word18 = edx;
    ecx = ebx;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_RendererRecord_Assign + 0xDD);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto atB13275;
    eax = memory<u32>(ebx);
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(ebx + 4);
    word14 = eax;
    word18 = ecx;
    word1C = edx;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_RendererRecord_Assign + 0xF2);  // _memcpy
atB13275:
    edi = word10;
    eax = esi;
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 8; return;
}

// B13180 typed name kept for callers in this unit
RendererRecord* RendererRecord_Assign(RendererRecord* self, Object_64* object) { return callVia<RendererRecord*>(enter_B13180, ::game::exe::fn::render::BSP_RendererRecord_Assign, self, {object}); }   // lane F 17.12: forwards to the plain form at B13180 (direct), one path; typed text in tools/_retired/laneF_gen

// B13280
RendererRecord* RendererRecords_CopyForward(Object_64* object, Object_64* object2, RendererRecord* rendererRecord) {
    for (; object != object2; ++object) {
        exe::RendererRecord_Assign(rendererRecord, object);
        rendererRecord = advance(rendererRecord, 300);
    }
    return rendererRecord;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::RenderBatchPreparationJob_SecondaryDeletingThunk), "auto_render", "RenderBatchPreparationJob_SecondaryDeletingThunk", GAME_MEMBER(RenderBatchPreparationJob_SecondaryDeletingThunk)},
    {EXE_ROW(fn::render::BSP_RenderBatchPreparationJob_ScalarDeletingDest), "auto_render", "RenderBatchPreparationJob_ScalarDeletingDestructor", GAME_MEMBER(RenderBatchPreparationJob_ScalarDeletingDestructor)},
    {EXE_ROW(fn::render::BSP_RenderResources_ReleaseMembers), "auto_render", "RenderResources_ReleaseMembers_B0F6E0", GAME_MEMBER(RenderResources_ReleaseMembers_B0F6E0)},
    {EXE_ROW(fn::render::BSP_RenderResources_ReleaseMembers_00b0fc00), "auto_render", "RenderResources_ReleaseMembers_B0FC00", GAME_MEMBER(RenderResources_ReleaseMembers_B0FC00)},
    {EXE_ROW(fn::render::BSP_RenderResources_ResizeDepthTarget), "auto_render", "RenderResources_ResizeDepthTarget", GAME_MEMBER(RenderResources_ResizeDepthTarget)},
    {EXE_ROW(fn::render::BSP_RenderResources_ResetRemapTextures), "auto_render", "RenderResources_ResetRemapTextures", GAME_MEMBER(RenderResources_ResetRemapTextures)},
    {EXE_ROW(fn::render::BSP_SceneRenderer_SubmitSceneRender), "auto_render", "SceneRenderer_SubmitSceneRender", GAME_MEMBER(SceneRenderer_SubmitSceneRender)},
    {EXE_ROW(fn::sceneRenderer::drawExcludedMotionBlurNode), "auto_render", "SceneRenderer_DrawExcludedMotionBlurNode", GAME_MEMBER(SceneRenderer_DrawExcludedMotionBlurNode)},
    {EXE_ROW(fn::render::BSP_SceneRenderer_FindStatsFilterName), "auto_render", "SceneRenderer_FindStatsFilterName", GAME_MEMBER(SceneRenderer_FindStatsFilterName)},
    {EXE_ROW(fn::render::BSP_MaterialRecord_CopyConstruct), "auto_render", "MaterialRecord_CopyConstruct", GAME_MEMBER(MaterialRecord_CopyConstruct)},
    {EXE_ROW(fn::render::BSP_RendererRecord_Assign), "auto_render", "RendererRecord_Assign", enter_B13180},
    {EXE_ROW(fn::render::BSP_RendererRecords_CopyForward), "auto_render", "RendererRecords_CopyForward", GAME_CDECL(RendererRecords_CopyForward)},
};
extern "C" const x32::Fn k3a_00B101C0 = GAME_MEMBER(SceneRenderer_SubmitSceneRender); extern "C" void k3_00B101C0(x32::Cpu& c) { k3a_00B101C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B10500 = GAME_MEMBER(SceneRenderer_DrawExcludedMotionBlurNode); extern "C" void k3_00B10500(x32::Cpu& c) { k3a_00B10500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0F210 = GAME_MEMBER(RenderBatchPreparationJob_ScalarDeletingDestructor); extern "C" void k3_00B0F210(x32::Cpu& c) { k3a_00B0F210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0F6E0 = GAME_MEMBER(RenderResources_ReleaseMembers_B0F6E0); extern "C" void k3_00B0F6E0(x32::Cpu& c) { k3a_00B0F6E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0FC00 = GAME_MEMBER(RenderResources_ReleaseMembers_B0FC00); extern "C" void k3_00B0FC00(x32::Cpu& c) { k3a_00B0FC00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0FEB0 = GAME_MEMBER(RenderResources_ResetRemapTextures); extern "C" void k3_00B0FEB0(x32::Cpu& c) { k3a_00B0FEB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B105B0 = GAME_MEMBER(SceneRenderer_FindStatsFilterName); extern "C" void k3_00B105B0(x32::Cpu& c) { k3a_00B105B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B13070 = GAME_MEMBER(MaterialRecord_CopyConstruct); extern "C" void k3_00B13070(x32::Cpu& c) { k3a_00B13070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B13180 = enter_B13180; extern "C" void k3_00B13180(x32::Cpu& c) { k3a_00B13180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B13280 = GAME_CDECL(RendererRecords_CopyForward); extern "C" void k3_00B13280(x32::Cpu& c) { k3a_00B13280(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
