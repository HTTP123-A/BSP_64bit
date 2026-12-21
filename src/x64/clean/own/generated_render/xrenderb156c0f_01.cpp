// xrenderb156c0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/camera_input/lens.h"
#include "xrenderb156c0f_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb156c0f {
namespace {
// B156C0
// to polish: block left with break, long
void SceneRenderer_RenderScene(SceneRenderer* self, s32 extra, RenderCommand* renderCommand) {
    if (!callVirtual<bool>(g_F8D394.get(), 11)) return;
    auto* camera = exe::RenderCommand_GetCamera(renderCommand);
    Object_6 local{};
    local.field_4 = bitsOf(optics::camera(camera).nearest);
    exe::Camera_SetNearPlane(exe::RenderCommand_GetCamera(renderCommand), optics::sceneNear);
    Object_7 local2{};
    exe::Camera_GetField190(exe::RenderCommand_GetCamera(renderCommand), &local2);
    part<u8>(local2.field_0, 3) = 255;
    auto* projectedYAxis = exe::Camera_GetProjectedYAxis(exe::RenderCommand_GetCamera(renderCommand));
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    string.length = bitsOf(projectedYAxis->x);
    string.characters.address = bitsOf(projectedYAxis->y);
    at<float>(&string, 8) = projectedYAxis->z;
    auto* projectedXAxis = exe::Camera_GetProjectedXAxis(exe::RenderCommand_GetCamera(renderCommand));
    struct { Vector3f part; u8 rest[60]; } vector3f_{};
    Vector3f& vector3f = vector3f_.part;
    vector3f.field_14 = projectedXAxis->x;
    vector3f.field_18 = projectedXAxis->y;
    vector3f.field_1C = projectedXAxis->z;
    exe::Vector3f_Normalize(&vector3f, &self->field_19C);
    const double value_0 = vector3f.field_0;
    const double value_4 = vector3f.field_4;
    const double value_8 = vector3f.field_8;
    const double value = float(value_0 * floatOf(string.length) + value_4 * floatOf(string.characters.address) + value_8 * at<float>(&string, 8));
    const double value2 = value_0 * vector3f.field_14 + value_4 * vector3f.field_18 + value_8 * vector3f.field_1C;
    string.length = bitsOf(float(value2));
    self->field_1A8 = float(floatOf(string.length) * -0.5);
    self->field_1AC = float(-0.5 * value);
    const s32 value_42 = g_1090AB0->field_4;
    exe::CameraHistory_UpdateDelayedViewProjection(&self->field_314, value_42, exe::RenderCommand_GetCamera(renderCommand));
    exe::Matrix_Copy4x4X87(&self->field_5A8, &self->field_55C);
    exe::Matrix_Copy4x4X87(&self->field_5E8, exe::Matrix4f_InvertGeneral(&vector3f.field_20, exe::Camera_GetViewProjectionMatrix(exe::RenderCommand_GetCamera(renderCommand))));
    auto* texture = exe::ShadowTextureHolder_GetTexture(self->shadowTextureHolder_4C);
    const s32 result = callVirtual<s32>(exe::ShadowTextureHolder_GetTexture(self->shadowTextureHolder_4C), 15);
    local.field_8 = result;
    double value3 = double(local.field_8);
    if (result < 0) value3 += 4294967296.0;
    const double value4 = float(0.5 / value3);
    const s32 result2 = callVirtual<s32>(texture, 16);
    local.field_8 = result2;
    double value5 = double(local.field_8);
    if (result2 < 0) value5 += 4294967296.0;
    self->field_4 = float(value4);
    self->field_8 = float(0.5 / value5);
    auto* texture2 = exe::ShadowTextureHolder_GetTexture(self->shadowTextureHolder_4C);
    const s32 result3 = callVirtual<s32>(exe::ShadowTextureHolder_GetTexture(self->shadowTextureHolder_4C), 15);
    local.field_8 = result3;
    double value6 = double(local.field_8);
    if (result3 < 0) value6 += 4294967296.0;
    const double value7 = float(1.0 / value6);
    const s32 result4 = callVirtual<s32>(texture2, 16);
    local.field_8 = result4;
    double value8 = double(local.field_8);
    if (result4 < 0) value8 += 4294967296.0;
    self->field_184 = float(value7);
    self->field_188 = float(1.0 / value8);
    self->field_F4 = float(-1.0);
    self->field_F8 = float(-1.0);
    self->field_FC = float(0.0);
    self->field_100 = float(0.0);
    self->field_104 = float(0.0);
    self->field_108 = float(-1.0);
    self->field_10C = float(0.0);
    self->field_110 = float(0.0);
    self->field_114 = float(1.0);
    self->field_118 = float(-1.0);
    self->field_11C = float(0.0);
    self->field_120 = float(0.0);
    self->field_124 = float(-1.0);
    self->field_128 = float(0.0);
    self->field_12C = float(0.0);
    self->field_130 = float(0.0);
    self->field_134 = float(0.0);
    self->field_138 = float(0.0);
    self->field_13C = float(0.0);
    self->field_140 = float(0.0);
    self->field_144 = float(1.0);
    self->field_148 = float(0.0);
    self->field_14C = float(0.0);
    self->field_150 = float(0.0);
    self->field_154 = float(-1.0);
    self->field_158 = float(1.0);
    self->field_15C = float(0.0);
    self->field_160 = float(0.0);
    self->field_164 = float(0.0);
    self->field_168 = float(1.0);
    self->field_16C = float(0.0);
    self->field_170 = float(0.0);
    self->field_174 = float(1.0);
    self->field_178 = float(1.0);
    self->field_17C = float(0.0);
    self->field_180 = float(0.0);
    self->field_F4 = float(double(self->field_F4) * self->field_184);
    self->field_F8 = float(double(self->field_F8) * self->field_188);
    self->field_104 = float(double(self->field_104) * self->field_184);
    self->field_108 = float(double(self->field_188) * self->field_108);
    self->field_114 = float(double(self->field_114) * self->field_184);
    self->field_118 = float(double(self->field_118) * self->field_188);
    self->field_124 = float(double(self->field_124) * self->field_184);
    self->field_128 = float(double(self->field_128) * self->field_188);
    self->field_134 = float(double(self->field_134) * self->field_184);
    self->field_138 = float(double(self->field_138) * self->field_188);
    self->field_144 = float(double(self->field_144) * self->field_184);
    self->field_148 = float(double(self->field_188) * self->field_148);
    self->field_154 = float(double(self->field_154) * self->field_184);
    self->field_158 = float(double(self->field_158) * self->field_188);
    self->field_164 = float(double(self->field_164) * self->field_184);
    self->field_168 = float(double(self->field_168) * self->field_188);
    self->field_174 = float(double(self->field_174) * self->field_184);
    self->field_178 = float(double(self->field_178) * self->field_188);
    exe::Camera_ComputeFarCornerRays(exe::RenderCommand_GetCamera(renderCommand), &self->field_B4);
    if (self->field_21A != 0) {
        auto* texture3 = exe::ShadowTextureHolder_GetTexture(exe::BloomOwner_GetOutputHolder(self->bloomOwner_2C));
        const s32 result5 = callVirtual<s32>(exe::ShadowTextureHolder_GetTexture(exe::BloomOwner_GetOutputHolder(self->bloomOwner_2C)), 15);
        local.field_8 = result5;
        double value9 = double(local.field_8);
        if (result5 < 0) value9 += 4294967296.0;
        const double value10 = float(0.5 / value9);
        const s32 result6 = callVirtual<s32>(texture3, 16);
        local.field_8 = result6;
        double value11 = double(local.field_8);
        if (result6 < 0) value11 += 4294967296.0;
        self->field_18C = float(value10);
        self->field_190 = float(0.5 / value11);
        self->field_26C = float(self->field_258 / double(optics::displayFar));
        self->field_270 = float(1.0 / (self->field_25C / double(optics::displayFar)));
        double value12 = float(1.0 - self->field_264);
        if (0.0 > value12) {
            value12 = 0.0;
        }
        else if (value12 > 1.0) value12 = 1.0;
        self->field_274 = float(value12);
        self->field_278 = float(1.0 / (self->field_260 / double(optics::displayFar)));
        double value13 = float(1.0 - self->field_268);
        if (0.0 > value13) {
            self->field_27C = float(0.0);
        }
        else {
            if (value13 > 1.0) value13 = 1.0;
            self->field_27C = float(value13);
        }
    }
    self->field_1D8 = float(0.5);
    self->field_1EC = float(-0.5);
    const u32 value14 = bitsOf(float(0.5 + self->field_8));
    self->field_208 = float(self->field_4 + 0.5);
    self->field_1DC = float(0.0);
    self->field_1E0 = float(0.0);
    self->field_1E4 = float(0.0);
    self->field_1E8 = float(0.0);
    self->field_1F0 = float(0.0);
    self->field_1F4 = float(0.0);
    self->field_1F8 = float(0.0);
    self->field_1FC = float(0.0);
    self->field_200 = float(1.0);
    self->field_204 = float(0.0);
    self->field_20C = floatOf(value14);
    self->field_210 = float(0.0);
    self->field_214 = float(1.0);
    auto* camera2 = exe::RenderCommand_GetCamera(renderCommand);
    local.field_8 = camera2->field_188;
    exe::Camera_SetClearFlags(exe::RenderCommand_GetCamera(renderCommand), 7);
    const s32 value15 = (((((((value14 & 0xFF00FFFFu) | 0xFF0000u) & 0xFFFF00FFu) | 0xFF00u) & 0xFFFFFF00u) | 0xFFu) & 0xFFFFFFu) | 0xFF000000u;
    exe::Camera_SetClearColorWord(exe::RenderCommand_GetCamera(renderCommand), value15);
    const s32 primarySurface = exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->renderTextureSurfaceOwner_38);
    exe::FrameTargets_SetColorSurface(self->frameTargets_1C8, 0, primarySurface);
    const s32 primarySurface2 = exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->renderTextureSurfaceOwner_3C);
    exe::FrameTargets_SetColorSurface(self->frameTargets_1C8, 1, primarySurface2);
    const s32 primarySurface3 = exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->renderTextureSurfaceOwner_40);
    exe::FrameTargets_SetColorSurface(self->frameTargets_1C8, 2, primarySurface3);
    callVirtual(g_F8D394.get(), 38, {self->frameTargets_1C8});
    exe::Camera_ExecuteFrameCommand(exe::RenderCommand_GetCamera(renderCommand));
    auto* camera3 = exe::RenderCommand_GetCamera(renderCommand);
    u32 drawKind = camera3->drawKind;
    exe::Camera_SetRenderModeAndMask(exe::RenderCommand_GetCamera(renderCommand), 6);
    auto* camera4 = exe::RenderCommand_GetCamera(renderCommand);
    auto* root = camera4->root.get();
    exe::ShaderConstants_GatherAndUploadSystemPrefix(root, exe::RenderCommand_GetCamera(renderCommand));
    string.construct(pointer<char>(kText_DRSH));
    const s32 characters = string.characters.address;
    const s32 global_F8D39C = g_F8D39C;
    if (global_F8D39C != 0) {
        String* string2 = pointer<String>(global_F8D39C + 1668);
        if (string2 != &string) {
            exe::NativeString_Resize(string2, string.length, 1);
            if (string.length != 0) std::memcpy(string2->characters.get(), pointer<void>(characters), u32(string2->length));
        }
    }
    if (characters != 0) {
        const s32 value16 = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value16, 1);
    }
    s32 value_10{};
    if (g_108D6DC == 0 && exe::RenderBatch_GetCount(renderCommand->field_C) > 50 && exe::RenderBatch_GetCount(renderCommand->field_10) > 50) {
        const s32 value_C = renderCommand->field_C;
        pointer<RenderBatch>(value_C)->jobs = 0;
        auto* singleton2 = exe::FrameJobPool_GetSingleton(value_C);
        const s32 value_C2 = renderCommand->field_C;
        callVirtual(&singleton2->field_4, 1, {exe::RenderBatchPreparationJob_GetSingleton(0), value_C2});
        const s32 value_102 = renderCommand->field_10;
        pointer<RenderBatch>(value_102)->jobs = 1;
        auto* singleton3 = exe::FrameJobPool_GetSingleton(value_102);
        const s32 value_103 = renderCommand->field_10;
        callVirtual(&singleton3->field_4, 1, {exe::RenderBatchPreparationJob_GetSingleton(0), value_103});
        auto* singleton4 = exe::FrameJobPool_GetSingleton(0);
        call(u32(at<s32>(pointer<u8>(singleton4->field_4.table), 8)), &singleton4->field_4, {1});
        const s32 value_C3 = renderCommand->field_C;
        callVirtual(pointer<void>(value_C3), 2, {0, exe::RenderCommand_GetCamera(renderCommand)});
        value_10 = renderCommand->field_10;
        callVirtual(pointer<void>(value_10), 2, {1, exe::RenderCommand_GetCamera(renderCommand)});
    }
    else {
        callVirtual(pointer<void>(renderCommand->field_C), 3, {0});
        const s32 value_C4 = renderCommand->field_C;
        callVirtual(pointer<void>(value_C4), 2, {0, exe::RenderCommand_GetCamera(renderCommand)});
        callVirtual(pointer<void>(renderCommand->field_10), 3, {1});
        const s32 value_104 = renderCommand->field_10;
        value_10 = pointer<RenderBatch>(value_104)->table;
        callVirtual(pointer<void>(value_104), 2, {1, exe::RenderCommand_GetCamera(renderCommand)});
    }
    if (self->field_22D != 0) exe::SceneRenderer_DrawExcludedMotionBlurNode(self, renderCommand, self->frameTargets_1C8);
    exe::Camera_SetRenderModeAndMask(exe::RenderCommand_GetCamera(renderCommand), drawKind);
    exe::RenderDiagnostics_ResetCommandLabel(value_10);
    const s32 value_82 = local.field_8;
    exe::Camera_SetClearFlags(exe::RenderCommand_GetCamera(renderCommand), value_82);
    const s32 value_43 = local.field_4;
    exe::Camera_SetNearPlane(exe::RenderCommand_GetCamera(renderCommand), value_43);
    callVirtual(self->field_60.get(), 4);
    auto* camera5 = exe::RenderCommand_GetCamera(renderCommand);
    auto* root2 = camera5->root.get();
    exe::ShaderConstants_GatherAndUploadSystemPrefix(root2, exe::RenderCommand_GetCamera(renderCommand));
    const s32 value_02 = local2.field_0;
    exe::Camera_SetClearColorWord(exe::RenderCommand_GetCamera(renderCommand), value_02);
    string.construct(pointer<char>(kText_SCNE));
    const s32 characters2 = string.characters.address;
    const s32 global_F8D39C2 = g_F8D39C;
    if (global_F8D39C2 != 0) {
        String* string3 = pointer<String>(global_F8D39C2 + 1668);
        if (string3 != &string) {
            exe::NativeString_Resize(string3, string.length, 1);
            if (string.length != 0) std::memcpy(string3->characters.get(), pointer<void>(characters2), u32(string3->length));
        }
    }
    if (characters2 != 0) {
        const s32 value17 = string.length + 1;
        auto* singleton5 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, characters2, value17, 1);
    }
    auto* renderTextureSurfaceOwner = self->field_22D == 0 ? self->renderTextureSurfaceOwner_44.get() : self->renderTextureSurfaceOwner_48.get();
    do {
        const s32 primarySurface4 = exe::RenderTextureSurfaceOwner_GetPrimarySurface(renderTextureSurfaceOwner);
        exe::FrameTargets_SetColorSurface(self->frameTargets_1CC, 0, primarySurface4);
        callVirtual(g_F8D394.get(), 38, {self->frameTargets_1CC});
        exe::Camera_ExecuteFrameCommand(exe::RenderCommand_GetCamera(renderCommand));
        if (g_108D6DC == 0 && exe::RenderBatch_GetCount(renderCommand->field_C) > 50) {
            const s32 value_105 = renderCommand->field_10;
            if (exe::RenderBatch_GetCount(value_105) > 50) {
                at<s32>(pointer<u8>(renderCommand->field_C), 8) = 0;
                auto* singleton6 = exe::FrameJobPool_GetSingleton(value_105);
                const s32 value_C5 = renderCommand->field_C;
                callVirtual(&singleton6->field_4, 1, {exe::RenderBatchPreparationJob_GetSingleton(0), value_C5});
                const s32 value_106 = renderCommand->field_10;
                pointer<RenderBatch>(value_106)->jobs = 1;
                auto* singleton7 = exe::FrameJobPool_GetSingleton(value_106);
                const s32 value_107 = renderCommand->field_10;
                callVirtual(&singleton7->field_4, 1, {exe::RenderBatchPreparationJob_GetSingleton(0), value_107});
                auto* singleton8 = exe::FrameJobPool_GetSingleton(0);
                call(u32(at<s32>(pointer<u8>(singleton8->field_4.table), 8)), &singleton8->field_4, {1});
                const s32 value_C6 = renderCommand->field_C;
                callVirtual(pointer<void>(value_C6), 2, {0, exe::RenderCommand_GetCamera(renderCommand)});
                const s32 value_108 = renderCommand->field_10;
                callVirtual(pointer<void>(value_108), 2, {1, exe::RenderCommand_GetCamera(renderCommand)});
                break;
            }
        }
        callVirtual(pointer<void>(renderCommand->field_C), 3, {0});
        const s32 value_C7 = renderCommand->field_C;
        const s32 table = pointer<RenderBatch>(value_C7)->table;
        local.field_4 = value_C7;
        auto* camera6 = exe::RenderCommand_GetCamera(renderCommand);
        call(u32(pointer<RenderBatch>(table)->jobs), local.field_4, {0, camera6});
        callVirtual(pointer<void>(renderCommand->field_10), 3, {1});
        const s32 value_109 = renderCommand->field_10;
        const s32 table2 = pointer<RenderBatch>(value_109)->table;
        local.field_4 = value_109;
        auto* camera7 = exe::RenderCommand_GetCamera(renderCommand);
        call(u32(pointer<RenderBatch>(table2)->jobs), local.field_4, {1, camera7});
    } while (false);
    auto* renderTextureSurfaceOwner2 = self->field_22D == 0 ? self->renderTextureSurfaceOwner_44.get() : self->renderTextureSurfaceOwner_48.get();
    exe::PostEffectCapture_CopyIfEnabled(renderTextureSurfaceOwner2);
    s32 value18 = 0;
    do {
        callVirtual(g_F8D394.get(), 76, {value18, 0});
        ++value18;
    } while (u32(value18) < 8u);
    exe::RenderDiagnostics_ResetCommandLabel(value18);
    self->field_680 = 0;
    string.construct(pointer<char>(kText_POST));
    const s32 characters3 = string.characters.address;
    const s32 global_F8D39C3 = g_F8D39C;
    if (global_F8D39C3 != 0) {
        String* string4 = pointer<String>(global_F8D39C3 + 1668);
        if (string4 != &string) {
            exe::NativeString_Resize(string4, string.length, 1);
            if (string.length != 0) std::memcpy(string4->characters.get(), pointer<void>(characters3), u32(string4->length));
        }
    }
    if (characters3 != 0) {
        const s32 value19 = string.length + 1;
        auto* singleton9 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton9, singleton9, characters3, value19, 1);
    }
    if (self->field_22D != 0) {
        callVirtual(g_F8D394.get(), 38, {0});
        const s32 primarySurface5 = exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->renderTextureSurfaceOwner_44);
        exe::FrameTargets_SetColorSurface(self->frameTargets_1CC, 0, primarySurface5);
        exe::PostEffect20_AssignFrameTargetOwner(self->postEffect20_664, self->frameTargets_1CC);
        auto* texture4 = exe::ShadowTextureHolder_GetTexture(self->renderTextureSurfaceOwner_48);
        exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->postEffect20_664), 0, texture4);
        exe::PostEffect_DrawFullscreenPrimitive(self->postEffect20_664, 0);
        auto* camera8 = exe::RenderCommand_GetCamera(renderCommand);
        const s32 value_188 = camera8->field_188;
        exe::Camera_SetClearFlags(exe::RenderCommand_GetCamera(renderCommand), 2);
        exe::Camera_SubmitViewToRenderer(exe::RenderCommand_GetCamera(renderCommand));
        exe::Camera_SetClearFlags(exe::RenderCommand_GetCamera(renderCommand), value_188);
        exe::SceneRenderer_DrawExcludedMotionBlurNode(self, renderCommand, self->frameTargets_1CC);
        exe::PostEffectCapture_CopyIfEnabled(self->renderTextureSurfaceOwner_44);
    }
    do {
        auto* camera9 = exe::RenderCommand_GetCamera(renderCommand);
        auto* root3 = camera9->root.get();
        exe::ShaderConstants_GatherAndUploadSystemPrefix(root3, exe::RenderCommand_GetCamera(renderCommand));
        callVirtual(g_F8D394.get(), 38, {0});
        exe::FrameTargets_SetColorSurface(self->frameTargets_1CC, 0, self->field_58);
        callVirtual(g_F8D394.get(), 38, {self->frameTargets_1CC});
        auto* camera10 = exe::RenderCommand_GetCamera(renderCommand);
        u32 value20{};
        if (camera10->drawKind == 0u) {
            value20 = 8u;
        }
        else {
            auto* camera11 = exe::RenderCommand_GetCamera(renderCommand);
            if (camera11->drawKind != 3u) break;
            value20 = 9u;
        }
        exe::Camera_SetRenderModeAndMask(exe::RenderCommand_GetCamera(renderCommand), value20);
    } while (false);
    exe::Camera_SetClearColorWord(exe::RenderCommand_GetCamera(renderCommand), 0);
    exe::Camera_SetClearFlags(exe::RenderCommand_GetCamera(renderCommand), 7);
    exe::Camera_SetField194(exe::RenderCommand_GetCamera(renderCommand), 0);
    exe::Camera_SubmitViewToRenderer(exe::RenderCommand_GetCamera(renderCommand));
    callVirtual(pointer<void>(renderCommand->field_10), 3, {1});
    const s32 value_1010 = renderCommand->field_10;
    callVirtual(pointer<void>(value_1010), 2, {1, exe::RenderCommand_GetCamera(renderCommand)});
    exe::Camera_SetRenderModeAndMask(exe::RenderCommand_GetCamera(renderCommand), drawKind);
    exe::D3D9Surface_StretchFrom(self->d3D9Surface_5C, self->field_58);
    callVirtual(g_F8D394.get(), 38, {0});
    exe::Camera_SetClearColorWord(exe::RenderCommand_GetCamera(renderCommand), 0x1000000u);
    auto* cockpitHelper_C = self->cockpitHelper_C.get();
    if (cockpitHelper_C && exe::CockpitHelper_IsNodeVisible(cockpitHelper_C)) {
        do {
            auto* frameTargets_1CC = self->frameTargets_1CC.get();
            auto* camera12 = exe::RenderCommand_GetCamera(renderCommand);
            exe::CockpitHelper_BeginFrame(self->cockpitHelper_C, camera12, frameTargets_1CC);
            const s32 primarySurface6 = exe::RenderTextureSurfaceOwner_GetPrimarySurface(exe::NativeShadowMap_GetTextureHolder(self->field_64));
            exe::FrameTargets_SetColorSurface(self->frameTargets_1CC, 0, primarySurface6);
            const s32 result7 = callVirtual<s32>(g_F8D394.get(), 75);
            exe::FrameTargets_SetDepthSurface(self->frameTargets_1CC, result7);
            callVirtual(g_F8D394.get(), 38, {self->frameTargets_1CC});
            auto* texture5 = exe::ShadowTextureHolder_GetTexture(self->renderTextureSurfaceOwner_44);
            exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_68), 0, texture5);
            exe::PostEffect20_AssignFrameTargetOwner(self->renderChild_68, self->frameTargets_1CC);
            exe::PostEffect_DrawFullscreenPrimitive(self->renderChild_68, 0);
            exe::Camera_SetClearFlags(exe::RenderCommand_GetCamera(renderCommand), 6);
            exe::Camera_SetField194(exe::RenderCommand_GetCamera(renderCommand), 0);
            exe::Camera_SubmitViewToRenderer(exe::RenderCommand_GetCamera(renderCommand));
            auto* child_54 = self->field_54.get();
            exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_6C), 0, child_54);
            auto* texture6 = exe::ShadowTextureHolder_GetTexture(exe::NativeShadowMap_GetTextureHolder(self->field_60));
            exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_6C), 1, texture6);
            exe::PostEffect20_AssignFrameTargetOwner(self->renderChild_6C, self->frameTargets_1CC);
            exe::PostEffect_DrawFullscreenPrimitive(self->renderChild_6C, 0);
            auto* camera13 = exe::RenderCommand_GetCamera(renderCommand);
            u32 value21{};
            if (camera13->drawKind == 0u) {
                value21 = 10u;
            }
            else {
                auto* camera14 = exe::RenderCommand_GetCamera(renderCommand);
                if (camera14->drawKind != 3u) break;
                value21 = 11u;
            }
            exe::Camera_SetRenderModeAndMask(exe::RenderCommand_GetCamera(renderCommand), value21);
        } while (false);
        auto* camera15 = exe::RenderCommand_GetCamera(renderCommand);
        auto* root4 = camera15->root.get();
        exe::ShaderConstants_GatherAndUploadSystemPrefix(root4, exe::RenderCommand_GetCamera(renderCommand));
        callVirtual(pointer<void>(renderCommand->field_10), 3, {1});
        const s32 value_1011 = renderCommand->field_10;
        callVirtual(pointer<void>(value_1011), 2, {1, exe::RenderCommand_GetCamera(renderCommand)});
        exe::Camera_SetRenderModeAndMask(exe::RenderCommand_GetCamera(renderCommand), drawKind);
        auto* frameTargets_1CC2 = self->frameTargets_1CC.get();
        auto* camera16 = exe::RenderCommand_GetCamera(renderCommand);
        exe::CockpitHelper_DrawCockpit(self->cockpitHelper_C, camera16, frameTargets_1CC2);
        exe::PostEffectCapture_CopyIfEnabled(exe::NativeShadowMap_GetTextureHolder(self->field_64));
        exe::Camera_SetClearFlags(exe::RenderCommand_GetCamera(renderCommand), 7);
        callVirtual(g_F8D394.get(), 38, {0});
    }
    else {
        do {
            const s32 primarySurface7 = exe::RenderTextureSurfaceOwner_GetPrimarySurface(exe::NativeShadowMap_GetTextureHolder(self->field_64));
            exe::FrameTargets_SetColorSurface(self->frameTargets_1CC, 0, primarySurface7);
            const s32 result8 = callVirtual<s32>(g_F8D394.get(), 75);
            exe::FrameTargets_SetDepthSurface(self->frameTargets_1CC, result8);
            callVirtual(g_F8D394.get(), 38, {self->frameTargets_1CC});
            auto* texture7 = exe::ShadowTextureHolder_GetTexture(self->renderTextureSurfaceOwner_44);
            exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_68), 0, texture7);
            exe::PostEffect20_AssignFrameTargetOwner(self->renderChild_68, self->frameTargets_1CC);
            exe::PostEffect_DrawFullscreenPrimitive(self->renderChild_68, 0);
            exe::Camera_SetClearFlags(exe::RenderCommand_GetCamera(renderCommand), 6);
            exe::Camera_SetField194(exe::RenderCommand_GetCamera(renderCommand), 0);
            exe::Camera_SubmitViewToRenderer(exe::RenderCommand_GetCamera(renderCommand));
            auto* child_542 = self->field_54.get();
            exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_6C), 0, child_542);
            auto* texture8 = exe::ShadowTextureHolder_GetTexture(exe::NativeShadowMap_GetTextureHolder(self->field_60));
            exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_6C), 1, texture8);
            exe::PostEffect20_AssignFrameTargetOwner(self->renderChild_6C, self->frameTargets_1CC);
            exe::PostEffect_DrawFullscreenPrimitive(self->renderChild_6C, 0);
            auto* camera17 = exe::RenderCommand_GetCamera(renderCommand);
            u32 value22{};
            if (camera17->drawKind == 0u) {
                value22 = 10u;
            }
            else {
                auto* camera18 = exe::RenderCommand_GetCamera(renderCommand);
                if (camera18->drawKind != 3u) break;
                value22 = 11u;
            }
            exe::Camera_SetRenderModeAndMask(exe::RenderCommand_GetCamera(renderCommand), value22);
        } while (false);
        callVirtual(pointer<void>(renderCommand->field_10), 3, {1});
        const s32 value_1012 = renderCommand->field_10;
        callVirtual(pointer<void>(value_1012), 2, {1, exe::RenderCommand_GetCamera(renderCommand)});
        exe::Camera_SetRenderModeAndMask(exe::RenderCommand_GetCamera(renderCommand), drawKind);
        exe::PostEffectCapture_CopyIfEnabled(exe::NativeShadowMap_GetTextureHolder(self->field_64));
        exe::Camera_SetClearFlags(exe::RenderCommand_GetCamera(renderCommand), 7);
    }
    callVirtual(self->field_18.get(), 4);
    vector3f.field_0 = 0.0f;
    vector3f.field_4 = 2.2e-44f;
    vector3f.field_8 = 1.57e-43f;
    callVirtual(g_F8D394.get(), 69, {&vector3f});
    if (self->field_21A != 0 || self->field_21B != 0) callVirtual(self->field_1C.get(), 4);
    if (self->field_21A != 0 || self->field_21B != 0) callVirtual(self->bloomOwner_2C.get(), 4 /* Render */);
    exe::LuminanceOwner_MeasureAndAdapt(self->luminanceOwner_20, self->field_90);
    const s32 value_9C = self->field_9C;
    const s32 value_98 = self->field_98;
    const s32 value_8C = self->field_8C;
    const s32 value_88 = self->field_88;
    const s32 value_84 = self->field_84;
    auto* raw23C = exe::PostEffectOwner_GetRaw23C(self->luminanceOwner_20);
    exe::PostEffectPass_SetParamsAndDraw(self->postEffectPass_24, raw23C, value_84, value_88, value_8C, value_98, value_9C);
    callVirtual(self->field_28.get(), 4);
    auto* luminanceOwner_20 = self->luminanceOwner_20.get();
    RenderChild* renderChild_70{};
    if (self->field_21A == 0) {
        if (self->field_21B == 0) {
            auto* texture9 = exe::ShadowTextureHolder_GetTexture(exe::PostEffectOwner_GetRaw23C(luminanceOwner_20));
            exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_70), 2, texture9);
            exe::FrameTargets_SetSrgbWriteByte(exe::PostEffectPass_GetRaw08(self->renderChild_70), 1);
            renderChild_70 = self->renderChild_70.get();
        }
        else {
            auto* texture10 = exe::ShadowTextureHolder_GetTexture(exe::PostEffectOwner_GetRaw23C(luminanceOwner_20));
            exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_80), 2, texture10);
            auto* texture11 = exe::ShadowTextureHolder_GetTexture(exe::BloomOwner_GetOutputHolder(self->bloomOwner_2C));
            exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_80), 3, texture11);
            exe::FrameTargets_SetSrgbWriteByte(exe::PostEffectPass_GetRaw08(self->renderChild_80), 1);
            renderChild_70 = self->renderChild_80.get();
        }
    }
    else {
        auto* texture12 = exe::ShadowTextureHolder_GetTexture(exe::PostEffectOwner_GetRaw23C(luminanceOwner_20));
        exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_74), 2, texture12);
        auto* texture13 = exe::ShadowTextureHolder_GetTexture(exe::BloomOwner_GetOutputHolder(self->bloomOwner_2C));
        exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_74), 3, texture13);
        auto* texture14 = exe::ShadowTextureHolder_GetTexture(self->renderTextureSurfaceOwner_38);
        exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_74), 4, texture14);
        exe::FrameTargets_SetSrgbWriteByte(exe::PostEffectPass_GetRaw08(self->renderChild_74), 1);
        renderChild_70 = self->renderChild_74.get();
    }
    exe::PostEffect_DrawFullscreenPrimitive(renderChild_70, 0);
    if (self->distortionOwner_30) {
        auto* camera19 = exe::RenderCommand_GetCamera(renderCommand);
        exe::DistortionOwner_Render(self->distortionOwner_30, camera19);
        auto* extent = exe::PostEffectPass_GetExtent(self->distortionOwner_30, &vector3f.field_C);
        self->field_194 = extent->field_0;
        self->field_198 = extent->field_4;
    }
    const s32 value_220 = self->field_220;
    if (value_220 != 0) {
        const double value_224 = self->field_224;
        if (value_224 > 0.0 || value_220 >= 2) {
            do {
                if (!(value_224 > 0.0)) {
                    drawKind &= 0xFFFFFF00u;
                    if (value_220 != 3) break;
                }
                drawKind = (drawKind & 0xFFFFFF00u) | 1;
            } while (false);
            exe::Gui_GetAspectExtent(&vector3f.field_C);
            const double value_2242 = self->field_224;
            self->field_228 = float(vector3f.field_10 / (1.0 - (value_2242 + value_2242)));
            const s32 result9 = callVirtual<s32>(exe::ShadowTextureHolder_GetTexture(self->shadowTextureHolder_4C), 15);
            local.field_4 = result9;
            double value23 = double(local.field_4);
            if (result9 < 0) value23 += 4294967296.0;
            auto* child_67C = self->field_67C.get();
            at<double>(&string, 0) = value23 * 0.5;
            const s32 result10 = callVirtual<s32>(child_67C, 18);
            local.field_4 = result10;
            double value24 = double(local.field_4);
            if (result10 < 0) value24 += 4294967296.0;
            self->field_648 = float(at<double>(&string, 0) / value24);
            const s32 result11 = callVirtual<s32>(exe::ShadowTextureHolder_GetTexture(self->shadowTextureHolder_4C), 16);
            local.field_4 = result11;
            double value25 = double(local.field_4);
            if (result11 < 0) value25 += 4294967296.0;
            auto* child_67C2 = self->field_67C.get();
            at<double>(&string, 0) = value25 * 0.5;
            const s32 result12 = callVirtual<s32>(child_67C2, 19);
            local.field_4 = result12;
            double value26 = double(local.field_4);
            if (result12 < 0) value26 += 4294967296.0;
            auto* frameTargets_1D4 = self->frameTargets_1D4.get();
            self->field_64C = float(at<double>(&string, 0) / value26);
            PostEffect20* postEffect20_658{};
            if (self->field_21C == 0) {
                exe::PostEffect20_AssignFrameTargetOwner(self->postEffect20_658, frameTargets_1D4);
                auto* texture15 = exe::ShadowTextureHolder_GetTexture(self->shadowTextureHolder_4C);
                exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->postEffect20_658), 0, texture15);
                Object_13* texture16{};
                if (self->distortionOwner_30 && !exe::CockpitHelper_IsNodeVisible(self->cockpitHelper_C)) {
                    texture16 = exe::ShadowTextureHolder_GetTexture(exe::PostEffectPass_GetRaw18(self->distortionOwner_30));
                }
                else {
                    texture16 = self->field_668.get();
                }
                exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->postEffect20_658), 1, texture16);
                auto* child_674 = self->field_674.get();
                exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->postEffect20_658), 2, child_674);
                postEffect20_658 = self->postEffect20_658.get();
            }
            else {
                exe::PostEffect20_AssignFrameTargetOwner(self->postEffect20_65C, frameTargets_1D4);
                auto* texture17 = exe::ShadowTextureHolder_GetTexture(self->shadowTextureHolder_4C);
                exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->postEffect20_65C), 0, texture17);
                Object_13* texture18{};
                if (self->distortionOwner_30 && !exe::CockpitHelper_IsNodeVisible(self->cockpitHelper_C)) {
                    texture18 = exe::ShadowTextureHolder_GetTexture(exe::PostEffectPass_GetRaw18(self->distortionOwner_30));
                }
                else {
                    texture18 = self->field_668.get();
                }
                exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->postEffect20_65C), 1, texture18);
                auto* child_678 = self->field_678.get();
                exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->postEffect20_65C), 2, child_678);
                postEffect20_658 = self->postEffect20_65C.get();
            }
            exe::PostEffect_DrawFullscreenPrimitive(postEffect20_658, 0);
            auto* postEffectState_34 = self->postEffectState_34.get();
            exe::PostEffectState_RenderOldFilm(postEffectState_34, self->frameTargets_1D4, &self->field_2AC, drawKind, vector3f.field_10, self->field_224);
            exe::SceneRenderer_DrawStatsOverlay(self);
            exe::RenderDiagnostics_ResetCommandLabel(extra);
            return;
        }
    }
    auto* frameTargets_1D42 = self->frameTargets_1D4.get();
    PostEffect20* postEffect20_650{};
    if (self->field_21C == 0) {
        exe::PostEffect20_AssignFrameTargetOwner(self->postEffect20_650, frameTargets_1D42);
        auto* texture19 = exe::ShadowTextureHolder_GetTexture(self->shadowTextureHolder_4C);
        exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->postEffect20_650), 0, texture19);
        Object_13* texture20{};
        if (self->distortionOwner_30 && !exe::CockpitHelper_IsNodeVisible(self->cockpitHelper_C)) {
            texture20 = exe::ShadowTextureHolder_GetTexture(exe::PostEffectPass_GetRaw18(self->distortionOwner_30));
        }
        else {
            texture20 = self->field_668.get();
        }
        exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->postEffect20_650), 1, texture20);
        auto* child_66C = self->field_66C.get();
        exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->postEffect20_650), 2, child_66C);
        postEffect20_650 = self->postEffect20_650.get();
    }
    else {
        exe::PostEffect20_AssignFrameTargetOwner(self->postEffect20_654, frameTargets_1D42);
        auto* texture21 = exe::ShadowTextureHolder_GetTexture(self->shadowTextureHolder_4C);
        exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->postEffect20_654), 0, texture21);
        auto* distortionOwner_30 = self->distortionOwner_30.get();
        Object_13* child_668{};
        if (!distortionOwner_30) {
            child_668 = self->field_668.get();
        }
        else {
            child_668 = exe::ShadowTextureHolder_GetTexture(exe::PostEffectPass_GetRaw18(distortionOwner_30));
        }
        exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->postEffect20_654), 1, child_668);
        auto* child_670 = self->field_670.get();
        exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->postEffect20_654), 2, child_670);
        postEffect20_650 = self->postEffect20_654.get();
    }
    exe::PostEffect_DrawFullscreenPrimitive(postEffect20_650, 0);
    exe::SceneRenderer_DrawStatsOverlay(self);
    exe::RenderDiagnostics_ResetCommandLabel(extra);
}

// ---- functions whose arguments come in registers
void enter_B156C0(Cpu& c) { enterPrivate(c, 1, [&] { return SceneRenderer_RenderScene(incoming<SceneRenderer*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<RenderCommand*>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_SceneRenderer_RenderScene), "auto_render", "SceneRenderer_RenderScene", enter_B156C0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00B156C0 = &::game::xrenderb156c0f::enter_B156C0; extern "C" void k3_00B156C0(x32::Cpu& c) { k3a_00B156C0(c); }   // K3 direct target (batch 6: adapter of this module)
