// xocean4015a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/camera_input/lens.h"
#include "xocean4015a0e_calls.h"
#include "own/ocean/shadow_parts.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xocean4015a0e {
namespace {
// 4015A0
Vec3* Mit_Vec3_Cross(Vec3* self, Vec3* to, Vec3* to2) {
    const float z = to2->z;
    const float y = to->y;
    const float y2 = to2->y;
    const float z2 = to->z;
    self->x = z * y - y2 * z2;
    const float x = to2->x;
    const float x2 = to->x;
    self->y = z2 * x - z * x2;
    self->z = x2 * y2 - x * y;
    return self;
}

// B0EA70
SceneRenderer* SceneRenderer_SetUnderwaterWaveParams(SceneRenderer* self, s32 arg1) {
    auto* p = &self->field_28C;
    std::memcpy(p, pointer<void>(arg1), 32u);
    const float p2 = *p;
    self->field_628 = self->field_294;
    self->field_62C = self->field_290;
    self->field_630 = p2;
    self->field_634 = self->field_298;
    self->field_638 = self->field_2A4;
    self->field_63C = self->field_2A0;
    self->field_640 = self->field_29C;
    self->field_644 = self->field_2A8;
    return self;
}

// B17350
void function_B17350(Object_2* self, s32 arg1) {
    self->field_8 = arg1;
}

// B96EA0
void function_B96EA0() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// B9A7A0
Vector2f* Vector2f_ComponentMinimum(Vector2f* self, Object_6* object, Object_7* object2) {
    const float x_4 = object->field_4;
    float x_42 = object2->field_4;
    if (x_42 > x_4) x_42 = x_4;
    const float x_0 = object->field_0;
    const float x_02 = object2->field_0;
    if (!(x_02 > x_0)) {
        self->field_0 = x_02;
        self->field_4 = x_42;
        return self;
    }
    self->field_0 = x_0;
    self->field_4 = x_42;
    return self;
}

// B9A820
Vector2f* Vector2f_ComponentMaximum(Vector2f* self, Object_8* object, Object_9* object2) {
    const float x_4 = object->field_4;
    float x_42 = object2->field_4;
    if (x_4 > x_42) x_42 = x_4;
    const float x_0 = object->field_0;
    const float x_02 = object2->field_0;
    if (!(x_0 > x_02)) {
        self->field_0 = x_02;
        self->field_4 = x_42;
        return self;
    }
    self->field_0 = x_0;
    self->field_4 = x_42;
    return self;
}

// B9F0A0
// to polish: long
void OceanWaveField_RenderReflectionAndRefraction(OceanWaveField* self, Transform* transform) {
    double value_1D4 = optics::camera(transform).nearest;
    if (1.5 > value_1D4) value_1D4 = 1.5;
    const ::game::ocean::ShadowParts shadow = ::game::ocean::shadowPartsOf(self);   // by hand 20.12: +498, +49C and +60C belong to the 64-bit owner of the sea
    auto* sceneNode_11C = self->sceneNode_11C.get();
    struct { Object_17 part; u8 rest[60]; } local3_{};
    Object_17& local3 = local3_.part;
    local3.field_40 = bitsOf(sceneNode_11C->scale);
    exe::SceneNode_SetVisibilityFactor(sceneNode_11C, 0, 0);
    if (!(transform->flags & 2)) exe::Transform_RefreshWorldMatrix(transform);
    Vector3f vector3f{};
    vector3f.field_0 = transform->field_120;
    vector3f.field_4 = transform->field_124;
    vector3f.field_8 = transform->field_128;
    Object_15 local{};
    at<double>(&local, 0) = vector3f.field_4;
    const double sampleHeight = exe::OceanWaveField_SampleHeight(self, vector3f.field_0, vector3f.field_8);
    String string{};
    Vector3f vector3f2{};
    if (sampleHeight > at<double>(&local, 0)) {
        self->field_CC = 1;
        exe::Camera_SetRenderModeAndMask(transform, 3);
        transform->field_174 = 0;
        auto* systemFogOwner_184 = static_cast<SystemFogOwner*>(optics::camera(self->camera_D0.get()).fog);
        exe::SystemFogOwner_SetColor08(systemFogOwner_184, exe::AmbientLight_GetColor(optics::fogAddress(transform)));
        s32 value = 0;
        do {
            auto* systemFogOwner_1842 = static_cast<SystemFogOwner*>(optics::camera(self->camera_D0.get()).fog);
            exe::SystemFogOwner_SetDirectionalColor28(systemFogOwner_1842, exe::FogOwner_GetDirectionalColor(optics::fogAddress(transform), value), value);
            ++value;
        } while (value < 4);
        exe::SystemFogOwner_SetScalar68(optics::fogAddress(self->camera_D0.get()), optics::reflectionFogDensity);
        exe::SystemFogOwner_SetScalar78(optics::fogAddress(self->camera_D0.get()), 0);
        exe::SystemFogOwner_SetScalar6C(optics::fogAddress(self->camera_D0.get()), 0);
        exe::SystemFogOwner_SetScalar70(optics::fogAddress(self->camera_D0.get()), optics::reflectionFogEnd);
        Object_16 local2{};
        exe::Camera_GetField190(transform, &local2);
        auto* camera_D0 = self->camera_D0.get();
        part<u8>(local2.field_0, 3) = 0;
        exe::Camera_SetClearColorWord(camera_D0, local2.field_0);
        local.field_0 = bitsOf(optics::camera(transform).angle);
        exe::Camera_SetFieldOfView(self->camera_D0, local.field_0);
        auto* camera_D02 = self->camera_D0.get();
        local.field_0 = bitsOf(transform->field_1C8);
        exe::Camera_SetAspectRatio(camera_D02, local.field_0);
        exe::Camera_SetNearPlane(self->camera_C8, value_1D4);
        local.field_0 = bitsOf(optics::camera(transform).farthest);
        exe::Camera_SetFarPlane(self->camera_C8, local.field_0);
        exe::Camera_SetRenderModeAndMask(self->camera_D0, 4);
        exe::Camera_SetClearFlags(self->camera_C8, 7);
        auto* camera_D03 = self->camera_D0.get();
        vector3f2.field_0 = float(0.0);
        vector3f2.field_4 = float(1.0);
        vector3f2.field_8 = float(0.0);
        vector3f2.field_C = float(1.0);
        exe::Camera_SetExtraClipPlane(camera_D03, &vector3f2);
        if (!(transform->flags & 2)) exe::Transform_RefreshWorldMatrix(transform);
        std::memcpy(&local3, &transform->world, 64u);
        callVirtual(self->camera_D0.get(), 13 /* SetWorldMatrix */, {&local3});
        auto* colorSurface = exe::FrameTargets_GetColorSurface(self->frameTargets_608, 0);
        auto* colorSurface2 = exe::FrameTargets_GetColorSurface(self->frameTargets_608, 0);
        const s32 result = callVirtual<s32>(colorSurface, 8 /* GetHeight */);
        const s32 result2 = callVirtual<s32>(colorSurface2, 7 /* GetWidth */);
        auto* camera_D04 = self->camera_D0.get();
        local.field_0 = result2;
        local.field_4 = floatOf(result);
        exe::Viewport_SetDimensions(exe::Camera_GetViewport(camera_D04), &local);
        local.field_0 = addressOf(&string);
        string.construct(pointer<char>(kText_REFR));
        auto* singleton = exe::RenderCommandQueue_GetSingleton(0);
        auto* characters = string.characters.get();
        exe::RenderCommandQueue_SubmitScene(singleton, self->field_C0, self->camera_D0, self->frameTargets_608, string.length, characters);
        vector3f.field_0 = 0.0f;
        vector3f.field_4 = 5e-44f;
        vector3f.field_8 = 1.29e-43f;
        exe::RenderCommandQueue_SetLastCommandMetadata(exe::RenderCommandQueue_GetSingleton(0), &vector3f);
    }
    else {
        self->field_CC = 0;
        exe::Camera_SetRenderModeAndMask(transform, 0);
        transform->field_174 = 1;
        self->camera_C8->screenScale = float(1.0);
        exe::Camera_SetNearPlane(self->camera_C8, value_1D4);
        local.field_0 = bitsOf(optics::camera(transform).farthest);
        auto* camera_C8 = self->camera_C8.get();
        local.field_0 = bitsOf(float(floatOf(local.field_0) * 0.5));
        exe::Camera_SetFarPlane(camera_C8, local.field_0);
        auto* camera_C82 = self->camera_C8.get();
        local.field_0 = bitsOf(optics::camera(transform).angle);
        exe::Camera_SetFieldOfView(camera_C82, local.field_0);
        auto* camera_C83 = self->camera_C8.get();
        local.field_0 = bitsOf(transform->field_1C8);
        exe::Camera_SetAspectRatio(camera_C83, local.field_0);
        exe::Camera_SetRenderModeAndMask(self->camera_C8, 1);
        exe::Camera_SetClearFlags(self->camera_C8, 7);
        exe::Camera_SetSystemFogOwner(self->camera_C8, self->ambientLight_2AC);
        exe::Camera_SetClearColorWord(self->camera_C8, 0);
        exe::Camera_SetExtraClipPlane(self->camera_C8, &self->field_28C);
        if (!(transform->flags & 2)) exe::Transform_RefreshWorldMatrix(transform);
        std::memcpy(&local3, &transform->world, 64u);
        local3.field_34 = float(-0.0 - local3.field_34);
        vector3f.field_0 = local3.field_20;
        vector3f.field_8 = local3.field_28;
        local.field_0 = bitsOf(local3.field_10);
        local.field_8 = local3.field_18;
        vector3f.field_4 = float(-0.0 - local3.field_24);
        local.field_4 = float(-0.0 - local3.field_14);
        exe::Vector3f_Cross(&vector3f2, &local, &vector3f);
        auto* camera_C84 = self->camera_C8.get();
        local3.field_24 = vector3f.field_4;
        local3.field_14 = local.field_4;
        local3.field_0 = vector3f2.field_0;
        local3.field_4 = vector3f2.field_4;
        local3.field_8 = vector3f2.field_8;
        callVirtual(camera_C84, 13 /* SetWorldMatrix */, {&local3});
        auto* colorSurface3 = exe::FrameTargets_GetColorSurface(self->frameTargets_604, 0);
        auto* colorSurface4 = exe::FrameTargets_GetColorSurface(self->frameTargets_604, 0);
        const s32 result3 = callVirtual<s32>(colorSurface3, 8 /* GetHeight */);
        const s32 result4 = callVirtual<s32>(colorSurface4, 7 /* GetWidth */);
        auto* camera_C85 = self->camera_C8.get();
        local.field_0 = result4;
        local.field_4 = floatOf(result3);
        exe::Viewport_SetDimensions(exe::Camera_GetViewport(camera_C85), &local);
        const s32 value_F8 = self->field_F8;
        local.field_0 = addressOf(&string);
        s32 value_4E4{};
        FrameTargets* frameTargets_604{};
        RenderCommandQueue* singleton2{};
        if (value_F8 == 0) {
            exe::NativeString_Assign(&string, kText_REFL);
            singleton2 = exe::RenderCommandQueue_GetSingleton(0);
            frameTargets_604 = self->frameTargets_604.get();
            value_4E4 = self->field_4E4;
        }
        else {
            exe::NativeString_Assign(&string, kText_REFL);
            singleton2 = exe::RenderCommandQueue_GetSingleton(0);
            frameTargets_604 = self->frameTargets_604.get();
            value_4E4 = self->field_C0;
        }
        exe::RenderCommandQueue_SubmitScene(singleton2, value_4E4, self->camera_C8, frameTargets_604, string.length, string.characters);
        vector3f2.field_0 = 0.0f;
        vector3f2.field_4 = 4.2e-44f;
        vector3f2.field_8 = 1.37e-43f;
        exe::RenderCommandQueue_SetLastCommandMetadata(exe::RenderCommandQueue_GetSingleton(0), &vector3f2);
        auto* viewMatrix = exe::Camera_GetViewMatrix(transform);
        exe::Camera_SetViewMatrix(self->camera_D0, viewMatrix);
        void* projectionMatrix = pointer<void>(exe::Camera_GetProjectionMatrix(transform));
        exe::Camera_SetProjectionMatrix(self->camera_D0, projectionMatrix);
    }
    exe::Camera_SetSystemFogOwner(shadow.camera, optics::fogAddress(transform));
    exe::Material_SetTextureSlot(self->material_12C, 1, shadow.picture);
    const s32 result5 = exe::function_B0D0F0(g_F8D39C);
    exe::Material_SetTextureSlot(self->material_12C, 6, result5);
    auto* viewMatrix2 = exe::Camera_GetViewMatrix(self->camera_D0);
    exe::Camera_SetViewMatrix(shadow.camera, viewMatrix2);
    void* projectionMatrix2 = pointer<void>(exe::Camera_GetProjectionMatrix(self->camera_D0));
    exe::Camera_SetProjectionMatrix(shadow.camera, projectionMatrix2);
    exe::Camera_SetRenderModeAndMask(shadow.camera, 4);
    exe::Camera_SetClearColorWord(shadow.camera, 0);
    Material* material_12C{};
    if (self->field_CC == 0) {
        string.construct(pointer<char>(game::exe::var::rdata::passName));
        auto* singleton3 = exe::RenderCommandQueue_GetSingleton(0);
        auto* characters2 = string.characters.get();
        exe::RenderCommandQueue_SubmitScene(singleton3, self->field_14, shadow.camera, shadow.targets, string.length, characters2);
        exe::Matrix_Copy4x4X87(&self->field_67C, exe::Camera_GetViewMatrix(transform));
        local3.field_0 = float(2.0);
        local3.field_14 = float(-2.0);
        auto* matrix = &self->field_1F4;
        local3.field_4 = float(0.0);
        local3.field_8 = float(0.0);
        local3.field_C = float(0.0);
        local3.field_10 = float(0.0);
        local3.field_18 = float(0.0);
        local3.field_1C = float(0.0);
        local3.field_20 = float(0.0);
        local3.field_24 = float(0.0);
        local3.field_28 = float(1.0);
        local3.field_2C = float(0.0);
        local3.field_30 = float(-1.0);
        local3.field_34 = float(1.0);
        local3.field_38 = float(0.0);
        local3.field_3C = float(1.0);
        exe::Matrix_Multiply4x4(matrix, &local3.field_50, &local3);
        exe::Matrix_Copy4x4X87(&self->field_234, matrix);
        exe::Camera_SetProjectionMatrix(shadow.camera, &local3.field_50);
        if (!(transform->flags & 2)) exe::Transform_RefreshWorldMatrix(transform);
        auto* camera_49C = pointer<Camera>(shadow.camera);
        local3.field_44 = transform->field_120;
        local3.field_48 = transform->field_124;
        local3.field_4C = transform->field_128;
        callVirtual(camera_49C, 12 /* SetWorldPosition */, {&local3.field_44});
        if (self->field_CC == 0) {
            exe::Material_SetTextureSlot(self->material_12C, 0, self->field_E4);
            exe::Material_SetTextureSlot(self->material_12C, 3, self->field_E8);
            const s32 target = exe::OceanHeightGenerator_GetTarget(self->oceanHeightGenerator_2BC, 1);
            exe::Material_SetTextureSlot(self->material_12C, 4, target);
            material_12C = self->material_12C.get();
            exe::DrawSection_SetMaterial(exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self->sceneNode_11C, 0), 0), material_12C);
            exe::SceneNode_SetVisibilityFactor(self->sceneNode_11C, local3.field_40, 0);
            return;
        }
    }
    exe::Material_SetTextureSlot(self->material_130, 0, self->field_E8);
    exe::Material_SetTextureSlot(self->material_130, 3, shadow.picture);
    const s32 target2 = exe::OceanHeightGenerator_GetTarget(self->oceanHeightGenerator_2BC, 1);
    exe::Material_SetTextureSlot(self->material_130, 4, target2);
    material_12C = self->material_130.get();
    exe::DrawSection_SetMaterial(exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self->sceneNode_11C, 0), 0), material_12C);
    exe::SceneNode_SetVisibilityFactor(self->sceneNode_11C, local3.field_40, 0);
}

// BA5000
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_BA5000(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(ecx + 4);
    ecx = memory<u32>(eax + 0x20);
    word4 = esi;
    enter(c, entry - 4, game::exe::fn::effects::fn_B17370, game::exe::fn::ocean::fn_BA5000 + 0xC);
    if (eax == 0) goto atBA5015;
    esi = eax - 4;
    goto atBA5017;
atBA5015:
    esi = 0;
atBA5017:
    ecx = esi;
    enter(c, entry - 4, game::exe::fn::files::BSP_OceanWaveField_BindHeightStream, game::exe::fn::ocean::fn_BA5000 + 0x1E);  // OceanWaveField_BindHeightStream
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    esi = word4;
    { leaveTo(c, entry, eax); return; }
}

// BA51C0
void OceanWaveField_CaptureSceneColor(OceanWaveField* self) {
    if (self->disabled != 0 || self->field_CC != 0 || !exe::function_B0D1C0(g_F8D39C)) return;
    auto* device = exe::D3D9Renderer_GetDevice(g_F8D394);
    callInterface(device, 42, {});
    auto* colorSurface = exe::FrameTargets_GetColorSurface(exe::function_B0D1C0(g_F8D39C), 0);
    exe::D3D9Surface_StretchFrom(exe::FrameTargets_GetColorSurface(self->frameTargets_608, 0), colorSurface);
    callInterface(device, 41, {});
}

// BA7190
s32 TaggedLeaf_ReadDword0044(TaggedLeaf* self) {
    return self->field_44;
}

// BAE2E0
// to polish: 78 places without a name, long
WaterSprayResource* WaterSprayResource_Construct(WaterSprayResource* self, Object_31* object) {
    self->field_0 = kTable_LogicalTextureBase;
    struct { String part; u8 rest[36]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = addressOf(self);
    self->field_4 = 1;
    self->field_0 = kTable_WaterSprayResource;
    self->geometry_8.address = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    u32 value{};
    if (object->field_40 == 0u) {
        value = 0u;
    }
    else {
        auto* child_3C = object->field_3C.get();
        u32 value2 = 0u;
        value = 0u;
        do {
            const s32 value3 = self->field_14 + child_3C[s32(value2)] * 4;
            self->field_14 = value3;
            const s32 value4 = self->field_18 + object->field_3C.get()[s32(value2)] * 2;
            self->field_18 = value4;
            child_3C = object->field_3C.get();
            value = s32(value) + child_3C[s32(value2)];
            ++value2;
        } while (value2 < object->field_40);
    }
    string.construct(pointer<char>(kText_waterspray_mvfm));
    auto* result = callVirtual<Object_32*>(g_F8D394.get(), 14 /* LoadVertexDeclaration */, {&string});
    string.destroy();
    auto* result2 = callVirtual<Object_33*>(g_F8D394.get(), 23 /* CreateRegisteredVertexStream */, {self->field_14, 1, result});
    letGo(result);
    auto* result3 = callVirtual<Object_34*>(result2, 4, {0, 0, 0});
    float x{};
    float x2{};
    s32 i{};
    float length2{};
    float x3{};
    float x4{};
    float uniformFloatRange{};
    float x5{};
    float x6{};
    float x7{};
    s32* child_3C2{};
    for (u32 j = 0u; j < object->field_40; ++j) {
        auto* child_0 = object->field_0.get();
        auto* child_30 = object->field_30.get();
        const s32 value5 = j * 8;
        at<float>(&string, 36) = at<float>(child_0, value5);
        Object_36* object2 = pointer<Object_36>(object->field_C + value5);
        auto* child_24 = object->field_24.get();
        at<float>(&string, 40) = at<float>(child_0, value5 + 4);
        at<float>(&string, 28) = object2->field_0;
        auto* child_18 = object->field_18.get();
        at<float>(&string, 32) = object2->field_4;
        const float child_242 = child_24[j];
        const float child_302 = child_30[j];
        const float child_182 = child_18[j];
        auto* object3 = as<Object_37>(advance(result3, 16));
        for (i = 0; u32(i) < u32(object->field_3C.get()[j]); ++i) {
            uniformFloatRange = exe::Random_UniformFloatRange(0, -0x3F36F025, 0x40c90fdb);
            string.length = i;
            x5 = float(string.length);
            if (i < 0) x5 += 4.2949673e+09f;
            child_3C2 = object->field_3C.get();
            x2 = float(child_3C2[j]);
            if (child_3C2[j] < 0) x2 += 4.2949673e+09f;
            x3 = at<float>(&string, 28);
            x4 = at<float>(&string, 32);
            at<float>(object3, i * 192 + 20) = 1.0f;
            x6 = at<float>(&string, 36);
            x7 = at<float>(&string, 40);
            string.length = bitsOf(x5 / x2);
            at<float>(object3, i * 192 + 24) = uniformFloatRange;
            at<float>(object3, i * 192 + 4) = x3;
            at<float>(object3, i * 192 + 8) = x4;
            at<float>(object3, i * 192 + 12) = child_242;
            at<float>(object3, i * 192 + 16) = child_302;
            x = child_182 * -1.0f;
            at<float>(object3, i * 192 + -12) = 0.0f;
            result3->field_0 = x6;
            at<float>(object3, i * 192 + -8) = x7;
            at<float>(object3, i * 192 + -4) = x;
            at<float>(object3, i * 192) = child_182;
            length2 = floatOf(string.length);
            at<float>(object3, i * 192 + 68) = 1.0f;
            at<float>(object3, i * 192 + 72) = uniformFloatRange;
            at<float>(object3, i * 192 + 28) = length2;
            at<float>(object3, i * 192 + 52) = x3;
            at<float>(object3, i * 192 + 56) = x4;
            at<float>(object3, i * 192 + 60) = child_242;
            at<float>(object3, i * 192 + 64) = child_302;
            at<float>(object3, i * 192 + 36) = 0.0f;
            at<float>(object3, i * 192 + 32) = x6;
            at<float>(object3, i * 192 + 40) = x7;
            at<float>(object3, i * 192 + 44) = x;
            at<float>(object3, i * 192 + 48) = x;
            at<float>(object3, i * 192 + 116) = 1.0f;
            at<float>(object3, i * 192 + 120) = uniformFloatRange;
            at<float>(object3, i * 192 + 76) = length2;
            at<float>(object3, i * 192 + 100) = x3;
            at<float>(object3, i * 192 + 104) = x4;
            at<float>(object3, i * 192 + 108) = child_242;
            at<float>(object3, i * 192 + 112) = child_302;
            at<float>(object3, i * 192 + 80) = x6;
            at<float>(object3, i * 192 + 84) = 0.0f;
            at<float>(object3, i * 192 + 88) = x7;
            at<float>(object3, i * 192 + 96) = x;
            at<float>(object3, i * 192 + 92) = child_182;
            at<float>(object3, i * 192 + 164) = 1.0f;
            at<float>(object3, i * 192 + 168) = uniformFloatRange;
            at<float>(object3, i * 192 + 124) = length2;
            at<float>(object3, i * 192 + 148) = x3;
            at<float>(object3, i * 192 + 152) = x4;
            at<float>(object3, i * 192 + 156) = child_242;
            at<float>(object3, i * 192 + 160) = child_302;
            at<float>(object3, i * 192 + 132) = 0.0f;
            at<float>(object3, i * 192 + 128) = x6;
            at<float>(object3, i * 192 + 136) = x7;
            at<float>(object3, i * 192 + 140) = child_182;
            at<float>(object3, i * 192 + 144) = child_182;
            at<float>(object3, i * 192 + 172) = length2;
            result3 = advance(result3, 192);
        }
    }
    callVirtual(result2, 5);
    auto* result4 = callVirtual<Object_38*>(g_F8D394.get(), 24 /* CreateRegisteredIndexStream */, {value * 6, 1, 101});
    auto* result5 = callVirtual<Object_39*>(result4, 3, {0, 0, 0});
    for (u32 k = 0u; k < value; ++k) {
        const s32 value6 = u16(k * 4);
        result5->field_2 = u16(value6 + 1);
        result5->field_0 = u16(value6);
        const s32 value7 = u16(value6 + 2);
        result5->field_4 = u16(value7);
        auto* object4 = as<Object_40>(result5->items_6);
        object4->field_0 = u16(value7);
        object4->field_2 = u16(value6 + 3);
        object4->field_4 = u16(value6);
        result5 = as<Object_39>(advance(object4, 6));
    }
    callVirtual(result4, 4);
    auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    Geometry* construct{};
    if (!allocationContextEntry) {
        construct = nullptr;
    }
    else {
        construct = exe::MeshObject_Construct(allocationContextEntry);
    }
    self->geometry_8.address = addressOf(construct);
    exe::Geometry_SetVertexStream(construct, 0, result2);
    const s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {&result2->field_4}) == 0) callVirtual(result2, 0);
    exe::Geometry_SetIndexStream(self->geometry_8, result4);
    if (call<s32>(u32(global_CE2220), 0, {&result4->field_4}) == 0) callVirtual(result4, 0);
    advance(&string, 12)->construct(pointer<char>(kText_waterspray_mshd));
    const s32 result6 = callVirtual<s32>(g_F8D394.get(), 18 /* LoadMaterialEffect */, {advance(&string, 12)});
    SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string, 16));
    self->field_C = result6;
    if (sizedStoragePool) {
        const s32 value8 = at<s32>(&string, 12) + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool, value8, 1);
    }
    self->field_1C = 0.0f;
    self->field_20 = 0.0f;
    self->field_24 = 0.0f;
    self->field_28 = 1e+10f;
    advance(&string, 20)->construct(pointer<char>(kText_p_bubbles_0002_dds));
    const s32 result7 = callVirtual<s32>(g_F8D394.get(), 25 /* LoadTexture */, {advance(&string, 20), 0});
    SizedStoragePool* sizedStoragePool2 = pointer<SizedStoragePool>(at<s32>(&string, 24));
    self->field_10 = result7;
    if (sizedStoragePool2) {
        const s32 value9 = at<s32>(&string, 20) + 1;
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(sizedStoragePool2);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, sizedStoragePool2, value9, 1);
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::Mit_Vec3_Cross), "auto_ocean", "Mit_Vec3_Cross", GAME_REGISTERS(Mit_Vec3_Cross)},
    {EXE_ROW(fn::render::BSP_SceneRenderer_SetUnderwaterWaveParams), "auto_ocean", "SceneRenderer_SetUnderwaterWaveParams", GAME_MEMBER(SceneRenderer_SetUnderwaterWaveParams)},
    {EXE_ROW(fn::ocean::fn_B17350), "auto_ocean", "function_B17350", GAME_MEMBER(function_B17350)},
    {EXE_ROW(fn::ocean::function_B96EA0), "auto_ocean", "function_B96EA0", GAME_STDCALL(function_B96EA0)},
    {EXE_ROW(fn::ocean::Vector2f_ComponentMinimum), "auto_ocean", "Vector2f_ComponentMinimum", GAME_REGISTERS(Vector2f_ComponentMinimum)},
    {EXE_ROW(fn::ocean::Vector2f_ComponentMaximum), "auto_ocean", "Vector2f_ComponentMaximum", GAME_REGISTERS(Vector2f_ComponentMaximum)},
    {EXE_ROW(fn::ocean::reflections), "auto_ocean", "OceanWaveField_RenderReflectionAndRefraction", GAME_MEMBER(OceanWaveField_RenderReflectionAndRefraction)},
    {s32(game::exe::fn::ocean::fn_BA5000), "auto_ocean", "sub_BA5000", enter_BA5000},
    {EXE_ROW(fn::ocean::OceanWaveField_CaptureSceneColor), "auto_ocean", "OceanWaveField_CaptureSceneColor", GAME_MEMBER(OceanWaveField_CaptureSceneColor)},
    {EXE_ROW(fn::ocean::TaggedLeaf_ReadDword0044), "auto_ocean", "TaggedLeaf_ReadDword0044", GAME_MEMBER(TaggedLeaf_ReadDword0044)},
    {EXE_ROW(fn::files::BSP_WaterSprayResource_Construct), "auto_ocean", "WaterSprayResource_Construct", GAME_MEMBER(WaterSprayResource_Construct)},
};
extern "C" const x32::Fn k3a_00BAE2E0 = GAME_MEMBER(WaterSprayResource_Construct); extern "C" void k3_00BAE2E0(x32::Cpu& c) { k3a_00BAE2E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0EA70 = GAME_MEMBER(SceneRenderer_SetUnderwaterWaveParams); extern "C" void k3_00B0EA70(x32::Cpu& c) { k3a_00B0EA70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B17350 = GAME_MEMBER(function_B17350); extern "C" void k3_00B17350(x32::Cpu& c) { k3a_00B17350(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
