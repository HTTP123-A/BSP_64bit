// xrendera8dde0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrendera8dde0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrendera8dde0e {
namespace {
// A8DDE0
ShadowJob* ShadowJob_DeletingDestructor(ShadowJob* self, u32 arg1) {
    auto* p = !self ? nullptr : &self->field_4;
    g_E18AD4 = 0;
    *p = kText_A;
    if (arg1 & 1) exe::free(self);
    return self;
}

// A8DEC0
// to polish: 9 places without a name
void DirectionalShadowOwner_Destroy(DirectionalShadowOwner* self) {
    self->field_0 = kTable_DirectionalShadowOwner;
    auto* viewport_504 = self->viewport_504.get();
    const s32 global_CE2220 = g_CE2220;
    if (viewport_504) {
        if (call<s32>(u32(global_CE2220), 0, {advance(viewport_504, 4)}) == 0) {
            callVirtual(viewport_504, 0 /* InvokeDeletingDestructor */);
        }
        self->viewport_504.address = 0;
    }
    auto* child_10 = self->field_10.get();
    if (child_10) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_10, 4)}) == 0) callVirtual(child_10, 0);
        self->field_10.address = 0;
    }
    auto* child_14 = self->field_14.get();
    if (child_14) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_14, 4)}) == 0) callVirtual(child_14, 0);
        self->field_14.address = 0;
    }
    auto* child_18 = self->field_18.get();
    if (child_18) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_18, 4)}) == 0) callVirtual(child_18, 0);
        self->field_18.address = 0;
    }
    auto* child_1C = self->field_1C.get();
    if (child_1C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_1C, 4)}) == 0) callVirtual(child_1C, 0);
        self->field_1C.address = 0;
    }
    exe::Camera_SetViewport(self->field_20.camera_0, 0);
    auto* camera_0 = self->field_20.camera_0.get();
    if (camera_0) {
        exe::Node_UnlinkAndRelease(camera_0);
        self->field_20.camera_0.address = 0;
    }
    exe::Camera_SetViewport(self->field_20.field_4, 0);
    auto* child_4 = self->field_20.field_4.get();
    if (child_4) {
        exe::Node_UnlinkAndRelease(child_4);
        self->field_20.field_4.address = 0;
    }
    exe::Camera_SetViewport(self->field_20.camera_8, 0);
    auto* camera_8 = self->field_20.camera_8.get();
    if (camera_8) {
        exe::Node_UnlinkAndRelease(camera_8);
        self->field_20.camera_8.address = 0;
    }
    exe::Camera_SetViewport(self->field_20.camera_C, 0);
    auto* camera_C = self->field_20.camera_C.get();
    if (camera_C) {
        exe::Node_UnlinkAndRelease(camera_C);
        self->field_20.camera_C.address = 0;
    }
    Object_10* object = pointer<Object_10>(at<s32>(&self->field_20, 868));
    if (object) {
        if (call<s32>(u32(global_CE2220), 0, {advance(object, 4)}) == 0) callVirtual(object, 0);
        at<s32>(&self->field_20, 868) = 0;
    }
    auto* object2 = as<Object_11>(&self->field_20.field_4D0);
    s32 value = 4;
    for (;;) {
        auto* child_0 = object2->field_0.get();
        if (child_0) {
            letGo(child_0);
            object2->field_0.address = 0;
        }
        object2 = advance(object2, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* child_500 = self->field_500.get();
    if (child_500) {
        letGo(child_500);
        self->field_500.address = 0;
    }
    exe::RefCounted_DestroyBase(self);
}

// A8E180
// to polish: 10 places without a name
void DirectionalShadowOwner_RenderSingleView(DirectionalShadowOwner* self, s32 arg1, Transform* transform, s32 arg3, s32 arg4) {
    auto* systemShadowTarget = g_F8BBF0.get();
    if (systemShadowTarget->field_C != 0 && systemShadowTarget->field_D != 0) {
        const s32 global_CE2220 = g_CE2220;
        auto* transform_10 = self->field_20.transform_10.get();
        if (transform_10 != transform) {
            self->field_20.transform_10.address = addressOf(transform);
            hold(transform);
            if (transform_10 && call<s32>(u32(global_CE2220), 0, {&transform_10->field_4}) == 0) callVirtual(transform_10, 0);
        }
        u32 local2[16]{};
        exe::ShadowOwner_BuildViewportMatrix(self, local2, self->viewport_504);
        exe::Camera_SetViewport(self->field_20.camera_0, self->viewport_504);
        exe::DirectionalShadow_FitSingleView_Provisional(self, transform, arg3, arg4);
        u32 local3[16]{};
        exe::Matrix_Copy4x4X87(advance(&self->field_20, 292), exe::Matrix_Multiply4x4(advance(&self->field_20, 36), local3, local2));
        at<float>(&self->field_20, 300) = at<float>(&self->field_20, 1164);
        at<float>(&self->field_20, 316) = at<float>(&self->field_20, 1168);
        at<float>(&self->field_20, 332) = at<float>(&self->field_20, 1172);
        at<float>(&self->field_20, 348) = at<float>(&self->field_20, 1176);
        auto* singleton = exe::RenderCommandQueue_GetSingleton(0);
        exe::RenderCommandQueue_SubmitDrawable(singleton, self->field_20.field_14, self->field_20.camera_0, self->field_500, arg1);
        Object_15 local{};
        local.field_0 = 0;
        local.field_4 = 98;
        local.field_8 = 30;
        exe::RenderCommandQueue_SetLastCommandMetadata(exe::RenderCommandQueue_GetSingleton(0), &local);
        auto* transform_102 = self->field_20.transform_10.get();
        if (transform_102) {
            if (call<s32>(u32(global_CE2220), 0, {&transform_102->field_4}) == 0) callVirtual(transform_102, 0);
            self->field_20.transform_10.address = 0;
        }
    }
}

// A8E2E0
// to polish: 27 places without a name, long
DirectionalShadowBase* DirectionalShadowBase_Construct(DirectionalShadowBase* self, Object_19* object) {
    self->field_0 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->field_34 = 0;
    self->field_0 = kTable_DirectionalShadowOwner;
    self->field_30 = 0;
    self->field_4F0 = 0;
    self->field_4F4 = 0;
    self->field_4F8 = 0;
    self->field_4FC = 0;
    self->field_500 = 0;
    self->viewport_10.address = 0;
    self->viewport_14.address = 0;
    self->viewport_18.address = 0;
    self->viewport_1C.address = 0;
    self->camera_20.address = 0;
    self->camera_24.address = 0;
    self->camera_28.address = 0;
    self->camera_2C.address = 0;
    self->viewport_504.address = 0;
    self->field_388 = g_F8BBF0->field_4;
    self->field_38C = g_F8BBF0->field_8;
    self->field_C.address = addressOf(object);
    self->field_34 = object->field_A4;
    auto* object_21 = g_F8D394.get();
    struct { String part; u8 rest[40]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_white_tga));
    self->field_384 = callVirtual<s32>(object_21, 25, {&string, 0});
    string.destroy();
    auto* allocate2 = as<Viewport>(allocate(52u));
    Viewport* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::Viewport_Construct(allocate2);
    }
    self->viewport_504.address = addressOf(construct);
    auto* allocateStaticRawSlot = exe::CameraPool_AllocateStaticRawSlot();
    u32 value{};
    Camera* construct2{};
    if (!allocateStaticRawSlot) {
        value = 0u;
        construct2 = nullptr;
    }
    else {
        exe::NativeString_Assign(advance(&string, 8), kText_ShadowBufferCamera0);
        construct2 = exe::Camera_Construct(allocateStaticRawSlot, advance(&string, 8));
        value = 1u;
    }
    self->camera_20.address = addressOf(construct2);
    if (value & 1) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string, 12));
        value &= 0xFEu;
        if (sizedStoragePool) {
            const s32 value2 = at<s32>(&string, 8) + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool, value2, 1);
        }
    }
    auto* allocateStaticRawSlot2 = exe::CameraPool_AllocateStaticRawSlot();
    Camera* construct3{};
    if (!allocateStaticRawSlot2) {
        construct3 = nullptr;
    }
    else {
        exe::NativeString_Assign(advance(&string, 16), kText_ShadowBufferCamera1);
        value = u8(value | 2);
        construct3 = exe::Camera_Construct(allocateStaticRawSlot2, advance(&string, 16));
    }
    self->camera_24.address = addressOf(construct3);
    if (value & 2) {
        SizedStoragePool* sizedStoragePool2 = pointer<SizedStoragePool>(at<s32>(&string, 20));
        value &= 0xFDu;
        if (sizedStoragePool2) {
            const s32 value3 = at<s32>(&string, 16) + 1;
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(sizedStoragePool2);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, sizedStoragePool2, value3, 1);
        }
    }
    auto* allocateStaticRawSlot3 = exe::CameraPool_AllocateStaticRawSlot();
    Camera* construct4{};
    if (!allocateStaticRawSlot3) {
        construct4 = nullptr;
    }
    else {
        exe::NativeString_Assign(advance(&string, 24), kText_ShadowBufferCamera2);
        value = u8(value | 4);
        construct4 = exe::Camera_Construct(allocateStaticRawSlot3, advance(&string, 24));
    }
    self->camera_28.address = addressOf(construct4);
    if (value & 4) {
        SizedStoragePool* sizedStoragePool3 = pointer<SizedStoragePool>(at<s32>(&string, 28));
        value &= 0xFBu;
        if (sizedStoragePool3) {
            const s32 value4 = at<s32>(&string, 24) + 1;
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(sizedStoragePool3);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, sizedStoragePool3, value4, 1);
        }
    }
    auto* allocateStaticRawSlot4 = exe::CameraPool_AllocateStaticRawSlot();
    Camera* construct5{};
    if (!allocateStaticRawSlot4) {
        construct5 = nullptr;
    }
    else {
        exe::NativeString_Assign(advance(&string, 32), kText_ShadowBufferCamera3);
        value = u8(value | 8);
        construct5 = exe::Camera_Construct(allocateStaticRawSlot4, advance(&string, 32));
    }
    self->camera_2C.address = addressOf(construct5);
    if (value & 8) advance(&string, 32)->destroy();
    exe::Camera_SetRenderModeAndMask(self->camera_20, 2);
    exe::Camera_SetRenderModeAndMask(self->camera_24, 2);
    exe::Camera_SetRenderModeAndMask(self->camera_28, 2);
    exe::Camera_SetRenderModeAndMask(self->camera_2C, 2);
    exe::Camera_SetClearFlags(self->camera_20, 2);
    exe::Camera_SetClearFlags(self->camera_24, 2);
    exe::Camera_SetClearFlags(self->camera_28, 2);
    exe::Camera_SetClearFlags(self->camera_2C, 2);
    exe::Camera_SetClearColorWord(self->camera_20, -1);
    exe::Camera_SetClearColorWord(self->camera_24, -1);
    exe::Camera_SetClearColorWord(self->camera_28, -1);
    exe::Camera_SetClearColorWord(self->camera_2C, -1);
    auto* allocate3 = as<Viewport>(allocate(52u));
    Viewport* construct6{};
    if (!allocate3) {
        construct6 = nullptr;
    }
    else {
        construct6 = exe::Viewport_Construct(allocate3);
    }
    self->viewport_10.address = addressOf(construct6);
    auto* allocate4 = as<Viewport>(allocate(52u));
    Viewport* construct7{};
    if (!allocate4) {
        construct7 = nullptr;
    }
    else {
        construct7 = exe::Viewport_Construct(allocate4);
    }
    self->viewport_14.address = addressOf(construct7);
    auto* allocate5 = as<Viewport>(allocate(52u));
    Viewport* construct8{};
    if (!allocate5) {
        construct8 = nullptr;
    }
    else {
        construct8 = exe::Viewport_Construct(allocate5);
    }
    self->viewport_18.address = addressOf(construct8);
    auto* allocate6 = as<Viewport>(allocate(52u));
    Viewport* construct9{};
    if (!allocate6) {
        construct9 = nullptr;
    }
    else {
        construct9 = exe::Viewport_Construct(allocate6);
    }
    self->viewport_1C.address = addressOf(construct9);
    exe::Camera_SetViewport(self->camera_20, self->viewport_10);
    exe::Camera_SetViewport(self->camera_24, self->viewport_14);
    exe::Camera_SetViewport(self->camera_28, self->viewport_18);
    exe::Camera_SetViewport(self->camera_2C, self->viewport_1C);
    exe::Viewport_SetMinimumDepth(self->viewport_10, 0);
    exe::Viewport_SetMinimumDepth(self->viewport_14, 0);
    exe::Viewport_SetMinimumDepth(self->viewport_18, 0);
    exe::Viewport_SetMinimumDepth(self->viewport_1C, 0);
    exe::Viewport_SetMaximumDepth(self->viewport_10, 1.0f);
    exe::Viewport_SetMaximumDepth(self->viewport_14, 1.0f);
    exe::Viewport_SetMaximumDepth(self->viewport_18, 1.0f);
    exe::Viewport_SetMaximumDepth(self->viewport_1C, 1.0f);
    exe::Viewport_SetMinimumDepth(self->viewport_504, 0);
    exe::Viewport_SetMaximumDepth(self->viewport_504, 1.0f);
    const s32 value_38C = self->field_38C;
    auto* viewport_504 = self->viewport_504.get();
    at<s32>(&string, 40) = self->field_388;
    at<s32>(&string, 44) = value_38C;
    exe::Viewport_SetDimensions(viewport_504, advance(&string, 40));
    self->field_38 = 0.0f;
    self->field_3C = 1.0f;
    self->field_40 = 0.0f;
    self->field_390 = 0.0f;
    self->field_394 = 0.0f;
    self->field_398 = 0.0f;
    self->field_39C = 0.0f;
    self->field_8 = 3e+04f;
    return self;
}

// A8EA20
// to polish: 12 places without a name
void DirectionalShadowOwner_SubmitCascades(DirectionalShadowOwner* self) {
    at<float>(&self->field_20, 880) = 35.0f;
    at<float>(&self->field_20, 884) = 1e+02f;
    at<float>(&self->field_20, 888) = 3e+02f;
    at<float>(&self->field_20, 892) = 1e+03f;
    at<float>(&self->field_20, 1228) = 1.5f;
    exe::DirectionalShadow_FitCascade(self, 5.0f, at<s32>(&self->field_20, 880), 0);
    exe::DirectionalShadow_FitCascade(self, at<s32>(&self->field_20, 880), at<s32>(&self->field_20, 884), 1);
    exe::DirectionalShadow_FitCascade(self, at<s32>(&self->field_20, 884), at<s32>(&self->field_20, 888), 2);
    exe::DirectionalShadow_FitCascade(self, at<s32>(&self->field_20, 888), at<s32>(&self->field_20, 892), 3);
    auto* object = &self->field_20;
    s32 value = 4;
    String string{};
    Object_23 local{};
    Object_24 local2{};
    for (;;) {
        auto* transform_10 = self->field_20.transform_10.get();
        if (!(transform_10->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_10);
        auto* camera_0 = object->camera_0.get();
        if (-5.0f > transform_10->field_124) {
            local2.field_0 = 0.0f;
            local2.field_8 = 0.0f;
            local2.field_4 = -1.0f;
            local2.field_C = 2.0f;
            exe::Camera_SetExtraClipPlane(camera_0, &local2);
        }
        else {
            exe::Camera_ClearExtraClipPlane(camera_0);
        }
        auto* allocate2 = as<RenderCommand>(allocate(68u));
        RenderCommand* result{};
        if (!allocate2) {
            result = nullptr;
        }
        else {
            result = exe::RenderCommand_ConstructWithSeparateOwner(allocate2, self->field_20.field_14, object->camera_0, self->field_20.transform_10, object->field_4D0);
        }
        local.field_0 = 0;
        local.field_4 = 98;
        local.field_8 = 30;
        exe::RenderCommand_SetMetadata(result, &local);
        string.construct(pointer<char>(kText_SHBU));
        exe::RenderCommand_SetDiagnosticName(result, &string);
        string.destroy();
        exe::ShadowQueue_AppendCommand(exe::RenderCommandQueue_GetSingleton(0), result, 0);
        auto* singleton = exe::FrameJobPool_GetSingleton(0);
        callVirtual(&singleton->field_4, 1, {exe::ShadowJob_Get(0), result});
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) {
            auto* singleton2 = exe::FrameJobPool_GetSingleton(0);
            call(u32(singleton2->field_4->field_8), &singleton2->field_4, {0});
            return;
        }
        value = value2;
    }
}

// A8FCF0
Object_10* SystemShadowMap_GetDepthTexture(DirectionalShadowOwner* self) {
    auto* systemShadowTarget = g_F8BBF0.get();
    if (systemShadowTarget->field_C != 0 && systemShadowTarget->field_D != 0) {
        return exe::SystemShadowTarget_GetDepthTexture(systemShadowTarget);
    }
    return pointer<Object_10>(at<s32>(&self->field_20, 868));
}

// A8FD10
Object_10* SystemShadowMap_GetColorTexture(DirectionalShadowOwner* self) {
    auto* systemShadowTarget = g_F8BBF0.get();
    if (systemShadowTarget->field_C != 0 && systemShadowTarget->field_D != 0) {
        return exe::SystemShadowTarget_GetColorTexture(systemShadowTarget);
    }
    return pointer<Object_10>(at<s32>(&self->field_20, 868));
}

// A8FD30
s32 DirectionalLight_CreateShadowOwner(DirectionalLight* self) {
    auto* allocate2 = as<DirectionalShadowOwner>(allocate(1288u));
    if (!allocate2) return 0;
    return exe::DirectionalShadowOwner_Construct(allocate2, self);
}

// A8FDD0
u8 SystemShadowTarget_ToggleReportedDimensions(ShadowDepthTarget* self, s32 arg1) {
    s32 setReportedDimensions = u8(arg1);
    self->field_C = u8(setReportedDimensions);
    if (self->field_D != 0) {
        if (u8(setReportedDimensions) != 0) {
            exe::D3D9Texture_SetReportedDimensions(self->d3D9Texture_10, self->field_4, self->field_8);
            return u8(exe::D3D9Texture_SetReportedDimensions(self->d3D9Texture_18, self->field_4, self->field_8));
        }
        exe::D3D9Texture_SetReportedDimensions(self->d3D9Texture_10, 8, 8);
        setReportedDimensions = exe::D3D9Texture_SetReportedDimensions(self->d3D9Texture_18, 8, 8);
    }
    return u8(setReportedDimensions);
}

// A8FE30
ShadowDepthTarget* ShadowDepthTarget_Construct(ShadowDepthTarget* self, s32 arg1, s32 arg2) {
    exe::ShadowTargetExtents_Construct(self, arg1, arg2);
    self->field_0 = kTable_ShadowDepthTarget;
    self->d3D9Texture_10.address = 0;
    self->field_14.address = 0;
    self->d3D9Texture_18.address = 0;
    self->field_1C.address = 0;
    self->field_20 = 0;
    self->field_C = 0;
    self->field_D = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    auto* result = callVirtual<Object_30*>(g_F8D394.get(), 65);
    if (result->field_28 >= 512u) {
        if (!callVirtual<bool>(g_F8D394.get(), 62, {22, 256, 3, 0x36314644})) {
            if (callVirtual<bool>(g_F8D394.get(), 62, {22, 256, 3, 80})) {
                self->field_24 = 23;
                self->field_28 = 80;
                self->field_E = 1;
            }
        }
        else {
            self->field_24 = 23;
            self->field_28 = 0x36314644;
            self->field_E = 0;
        }
    }
    return self;
}

// A8FF30
void ShadowDepthTarget_CreateResources(ShadowDepthTarget* self, s32 arg1) {
    if (self->field_20 != 0) return;
    const s32 value = u8(arg1);
    s32 value_8 = self->field_8;
    s32 value_4 = self->field_4;
    self->field_C = u8(value);
    if (u8(value) == 0) {
        value_8 = 8;
        value_4 = 8;
    }
    self->field_D = 0;
    auto* result = callVirtual<Object_31*>(g_F8D394.get(), 65);
    if (result->field_28 >= 512u) {
        const s32 value_24 = self->field_24;
        if (value_24 != 0) {
            auto* result2 = callVirtual<D3D9Texture*>(g_F8D394.get(), 34, {value_4, value_8, 1, value_24, 16});
            self->d3D9Texture_10.address = addressOf(result2);
            self->field_14.address = addressOf(callVirtual<Object_33*>(result2, 12 /* GetRetainedLevelSurface */, {0, 0}));
            auto* result3 = callVirtual<D3D9Texture*>(g_F8D394.get(), 34, {value_4, value_8, 1, self->field_28, 256});
            self->d3D9Texture_18.address = addressOf(result3);
            self->field_1C.address = addressOf(callVirtual<Object_34*>(result3, 12 /* GetRetainedLevelSurface */, {0, 0}));
            self->field_D = 1;
        }
    }
    self->field_20 = 1;
}

// A8FFF0
// to polish: 2 places without a name
void ShadowDepthTarget_Destroy(ShadowDepthTarget* self) {
    self->field_0 = kTable_ShadowDepthTarget;
    auto* child_14 = self->field_14.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_14) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_14, 4)}) == 0) callVirtual(child_14, 0);
        self->field_14.address = 0;
    }
    auto* d3D9Texture_10 = self->d3D9Texture_10.get();
    if (d3D9Texture_10) {
        if (call<s32>(u32(global_CE2220), 0, {&d3D9Texture_10->users}) == 0) {
            callVirtual(d3D9Texture_10, 0 /* InvokeDeletingDestructor */);
        }
        self->d3D9Texture_10.address = 0;
    }
    auto* child_1C = self->field_1C.get();
    if (child_1C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_1C, 4)}) == 0) callVirtual(child_1C, 0);
        self->field_1C.address = 0;
    }
    auto* d3D9Texture_18 = self->d3D9Texture_18.get();
    if (d3D9Texture_18) {
        if (call<s32>(u32(global_CE2220), 0, {&d3D9Texture_18->users}) == 0) {
            callVirtual(d3D9Texture_18, 0 /* InvokeDeletingDestructor */);
        }
        self->d3D9Texture_18.address = 0;
    }
    exe::ShadowTargetExtents_Destroy(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_ShadowJob_DeletingDestructor), "auto_render", "ShadowJob_DeletingDestructor", GAME_MEMBER(ShadowJob_DeletingDestructor)},
    {EXE_ROW(fn::render::DirectionalShadowOwner_Destroy), "auto_render", "DirectionalShadowOwner_Destroy", GAME_MEMBER(DirectionalShadowOwner_Destroy)},
    {EXE_ROW(fn::render::BSP_DirectionalShadowOwner_RenderSingleView), "auto_render", "DirectionalShadowOwner_RenderSingleView", GAME_MEMBER(DirectionalShadowOwner_RenderSingleView)},
    {EXE_ROW(fn::render::BSP_DirectionalShadowBase_Construct), "auto_render", "DirectionalShadowBase_Construct", GAME_MEMBER(DirectionalShadowBase_Construct)},
    {EXE_ROW(fn::render::BSP_DirectionalShadowOwner_SubmitCascades), "auto_render", "DirectionalShadowOwner_SubmitCascades", GAME_MEMBER(DirectionalShadowOwner_SubmitCascades)},
    {EXE_ROW(fn::render::SystemShadowMap_GetDepthTexture), "auto_render", "SystemShadowMap_GetDepthTexture", GAME_MEMBER(SystemShadowMap_GetDepthTexture)},
    {EXE_ROW(fn::render::SystemShadowMap_GetColorTexture), "auto_render", "SystemShadowMap_GetColorTexture", GAME_MEMBER(SystemShadowMap_GetColorTexture)},
    {EXE_ROW(fn::render::BSP_DirectionalLight_CreateShadowOwner), "auto_render", "DirectionalLight_CreateShadowOwner", GAME_MEMBER(DirectionalLight_CreateShadowOwner)},
    {EXE_ROW(fn::render::SystemShadowTarget_ToggleReportedDimensions), "auto_render", "SystemShadowTarget_ToggleReportedDimensions", GAME_MEMBER(SystemShadowTarget_ToggleReportedDimensions)},
    {EXE_ROW(fn::render::BSP_ShadowDepthTarget_Construct), "auto_render", "ShadowDepthTarget_Construct", GAME_MEMBER(ShadowDepthTarget_Construct)},
    {EXE_ROW(fn::render::ShadowDepthTarget_CreateResources), "auto_render", "ShadowDepthTarget_CreateResources", GAME_MEMBER(ShadowDepthTarget_CreateResources)},
    {EXE_ROW(fn::render::ShadowDepthTarget_Destroy), "auto_render", "ShadowDepthTarget_Destroy", GAME_MEMBER(ShadowDepthTarget_Destroy)},
};
extern "C" const x32::Fn k3a_00A8E2E0 = GAME_MEMBER(DirectionalShadowBase_Construct); extern "C" void k3_00A8E2E0(x32::Cpu& c) { k3a_00A8E2E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A8DDE0 = GAME_MEMBER(ShadowJob_DeletingDestructor); extern "C" void k3_00A8DDE0(x32::Cpu& c) { k3a_00A8DDE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A8E180 = GAME_MEMBER(DirectionalShadowOwner_RenderSingleView); extern "C" void k3_00A8E180(x32::Cpu& c) { k3a_00A8E180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A8FD30 = GAME_MEMBER(DirectionalLight_CreateShadowOwner); extern "C" void k3_00A8FD30(x32::Cpu& c) { k3a_00A8FD30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A8FE30 = GAME_MEMBER(ShadowDepthTarget_Construct); extern "C" void k3_00A8FE30(x32::Cpu& c) { k3a_00A8FE30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
