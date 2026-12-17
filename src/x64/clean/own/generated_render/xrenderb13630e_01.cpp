// xrenderb13630e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb13630e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb13630e {
namespace {
// B13630
RendererRecord* RendererRecords_CopyTail(RendererRecord* rendererRecord, RendererRecord* rendererRecord2, RendererRecord* rendererRecord3) {
    exe::RendererRecords_CopyForward(rendererRecord, rendererRecord2, rendererRecord3);
    const s32 value = s32(addressOf(rendererRecord2) - addressOf(rendererRecord)) / 300;
    return advance(rendererRecord3, value * 300);
}

// B14480
Object_3* RendererRecords_Erase(RendererRecords* self, Object_3* object, RendererRecords* rendererRecords, RendererRecord* rendererRecord, RendererRecords* rendererRecords2, RendererRecord* rendererRecord2) {
    if (rendererRecord != rendererRecord2) {
        auto* copyTail = exe::RendererRecords_CopyTail(rendererRecord2, self->rendererRecord_8, rendererRecord);
        auto* rendererRecord_8 = self->rendererRecord_8.get();
        for (auto* rendererRecord3 = copyTail; rendererRecord3 != rendererRecord_8; rendererRecord3 += 75) {
            exe::RendererRecord_Destroy(rendererRecord3);
        }
        self->rendererRecord_8.address = addressOf(copyTail);
    }
    object->rendererRecords_0.address = addressOf(rendererRecords);
    object->rendererRecord_4.address = addressOf(rendererRecord);
    return object;
}

// B14500
void RendererRecordVector_DestroyStorage(RendererRecordVector* self) {
    auto* rendererRecord_4 = self->rendererRecord_4.get();
    if (rendererRecord_4) {
        auto* rendererRecord_8 = self->rendererRecord_8.get();
        for (; rendererRecord_4 != rendererRecord_8; rendererRecord_4 += 75) exe::RendererRecord_Destroy(rendererRecord_4);
        exe::free(self->rendererRecord_4);
    }
    self->rendererRecord_4.address = 0;
    self->rendererRecord_8.address = 0;
    self->field_C = 0;
}

// B14590
void RendererRecordVector_DestroyStorageThunk(RendererRecordVector* self) {
    exe::RendererRecordVector_DestroyStorage(self);
}

// B14A10
// to polish: long
RenderResources* RenderResources_Construct(RenderResources* self) {
    exe::RenderService_PublishBase(self);
    self->field_0 = kTable_RenderResources;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_84 = 0.2f;
    self->field_88 = 0.8f;
    self->field_8C = 0.18f;
    self->field_90 = 0.98f;
    self->field_9C = 1e+03f;
    self->field_94 = 1.0f;
    self->field_98 = 0.0f;
    self->field_A0 = 3.0f;
    self->field_A4 = 1e+01f;
    self->field_AC = 1.0f;
    self->field_A8 = 0;
    self->field_230 = 1.0f;
    self->field_234 = 0.5f;
    self->field_23C = 6e+02f;
    self->field_238 = 1e+02f;
    self->field_240 = 1e+02f;
    self->field_244 = 0.0f;
    self->field_248 = 0.0f;
    self->field_24C = 0.0f;
    self->field_250 = 1.0f;
    self->field_254 = 1.0f;
    self->field_264 = 0.0f;
    self->field_268 = 1.0f;
    self->field_258 = 7e+02f;
    self->field_25C = 1e+02f;
    self->field_260 = 1e+02f;
    self->field_294 = 0.0f;
    self->field_28C = 4.0f;
    self->field_29C = 2.7f;
    self->field_290 = 25.0f;
    self->field_2A0 = 22.0f;
    self->field_298 = 0.01f;
    self->field_2A4 = 0.6f;
    self->field_2A8 = 0.01f;
    exe::RenderService_InitializeParameters(&self->field_2AC);
    self->field_314 = 0.033333335f;
    self->field_318 = 0;
    auto* string2 = &self->field_684;
    self->field_59C = 1e+06f;
    self->field_5A0 = 1e+06f;
    self->field_5A4 = 1e+06f;
    string2->length = 0;
    string2->characters.address = 0;
    self->field_68C.rendererRecord_4.address = 0;
    self->field_68C.rendererRecord_8.address = 0;
    self->field_68C.field_C = 0;
    self->field_69C.field_4 = 0;
    self->field_69C.field_8 = 0;
    self->field_69C.field_C = 0;
    self->field_224 = 0.0f;
    self->field_50 = 0;
    self->field_218 = 0;
    self->field_219 = 0;
    self->field_21A = 0;
    self->field_21B = 0;
    self->field_21C = 0;
    self->field_220 = 1;
    self->field_228 = 1.0f;
    self->field_680 = 0;
    self->field_681 = 0;
    self->field_1C4 = 0;
    self->field_B0 = 0;
    self->field_44 = 0;
    self->field_48 = 0;
    self->field_18 = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_1CC = 0;
    self->frameTargets_1D4.address = 0;
    self->field_1C8 = 0;
    self->field_650 = 0;
    self->field_658 = 0;
    self->field_65C = 0;
    self->field_664 = 0;
    self->field_4C = 0;
    self->field_54 = 0;
    self->field_58 = 0;
    self->field_5C = 0;
    self->field_2C = 0;
    self->field_1D0 = 0;
    self->field_74 = 0;
    self->field_80 = 0;
    self->field_654 = 0;
    self->field_7C = 0;
    self->field_78 = 0;
    self->field_30 = 0;
    self->field_668.address = 0;
    self->field_67C = 0;
    self->field_66C = 0;
    self->field_670 = 0;
    self->field_674 = 0;
    self->field_678 = 0;
    self->field_1C = 0;
    self->field_60 = 0;
    self->field_64 = 0;
    self->field_6C = 0;
    self->field_68 = 0;
    self->field_660 = 0;
    self->field_C.address = 0;
    self->field_1C0 = 0;
    auto* allocate2 = as<FrameTargets>(allocate(64u));
    String string{};
    string.length = addressOf(allocate2);
    FrameTargets* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::FrameTargets_Construct(allocate2);
    }
    self->frameTargets_1D4.address = addressOf(construct);
    const s32 result = callVirtual<s32>(g_F8D394.get(), 74 /* Provisional */, {0});
    exe::FrameTargets_SetColorSurface(self->frameTargets_1D4, 0, result);
    const s32 result2 = callVirtual<s32>(g_F8D394.get(), 75 /* GetCurrentDepthSurfaceOwner */);
    exe::FrameTargets_SetDepthSurface(self->frameTargets_1D4, result2);
    string.construct(pointer<char>(kText_black_tga));
    self->field_668.address = addressOf(callVirtual<Object_10*>(g_F8D394.get(), 25 /* LoadTexture */, {&string, 0}));
    string.destroy();
    string.construct(pointer<char>(kText_noise_dds));
    self->field_67C = callVirtual<s32>(g_F8D394.get(), 25 /* LoadTexture */, {&string, 0});
    string.destroy();
    auto* allocate3 = as<FrameTargets>(allocate(204u));
    string.length = addressOf(allocate3);
    Object_11* construct2{};
    if (!allocate3) {
        construct2 = nullptr;
    }
    else {
        construct2 = exe::RenderServiceTextureHelper_Construct(allocate3);
    }
    self->field_34.address = addressOf(construct2);
    exe::NativeString_Resize(string2, 4, 0);
    auto* characters = string2->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(kText_XXXX), u32(string2->length));
    auto* allocate4 = as<FrameTargets>(allocate(36u));
    string.length = addressOf(allocate4);
    if (!allocate4) {
        self->field_C.address = 0;
        return self;
    }
    self->field_C.address = addressOf(exe::CockpitHelper_Construct(allocate4));
    return self;
}

// B14F60
// to polish: 3 places without a name
void RenderResources_Destroy(RenderResources* self) {
    self->field_0 = kTable_RenderResources;
    exe::RenderResources_ReleaseMembers(self);
    auto* child_34 = self->field_34.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_34) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_34, 4)}) == 0) callVirtual(child_34, 0);
        self->field_34.address = 0;
    }
    auto* child_668 = self->field_668.get();
    if (child_668) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_668, 4)}) == 0) callVirtual(child_668, 0);
        self->field_668.address = 0;
    }
    auto* child_C = self->field_C.get();
    if (child_C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_C, 4)}) == 0) callVirtual(child_C, 0);
        self->field_C.address = 0;
    }
    const s32 value_4 = self->field_69C.field_4;
    auto* object = &self->field_69C;
    if (value_4 != 0) {
        exe::STL_NativeStringRange_Destroy(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    exe::RendererRecordVector_DestroyStorage(&self->field_68C);
    self->field_684.destroy();
    exe::RenderService_DestroyBase(self);
}

// B15090
void RendererRecords_Clear(RendererRecords* self) {
    auto* rendererRecords = advance(self, 1676);
    auto* rendererRecord_8 = rendererRecords->rendererRecord_8.get();
    auto* rendererRecord_4 = rendererRecords->rendererRecord_4.get();
    Object_3 local{};
    exe::RendererRecords_Erase(rendererRecords, &local, rendererRecords, rendererRecord_4, rendererRecords, rendererRecord_8);
}

// B17240
void SceneRenderCommand_Execute(SceneRenderer* self) {
    if (exe::D3D9Renderer_CanExecuteCommand(g_F8D394)) {
        const s32 camera = exe::RenderCommand_GetCamera(self);
        exe::ShaderConstants_GatherAndUploadSystemPrefix(self->shaderConstants_4, camera);
        callVirtual(g_F8D394.get(), 69 /* CommandHookNoOp */, {&self->field_1C});
        exe::SceneRenderer_RenderScene(g_F8D39C, self);
    }
}

// B17840
LightingRecord* LightingRecord_Initialize(LightingRecord* self) {
    self->field_0 = 0x3f800000;
    self->field_4 = 0x3f800000;
    self->field_8 = 0x3f800000;
    self->field_C = 0x3f800000;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 1e+01f;
    return self;
}

// B17940
MaterialPassRoot* MaterialPassRoot_Construct(MaterialPassRoot* self) {
    self->field_0 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->field_0 = kTable_MaterialPassRoot;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    return self;
}

// B17E10
// to polish: 4 places without a name
s32 Material_RegisterParameter(Material* self, Object_18* object, s32 arg2, s32 arg3, s32 arg4) {
    if (!self->shader) return 0;
    auto* object2 = &self->parameters;
    if (object2 == advance(object2, self->parameters.field_80 * 4)) {
        return callVirtual<s32>(self->shader.get(), 4, {self, 0, object, arg2, arg3, arg4});
    }
    auto* object3 = object2;
    s32 value = 0;
    for (;;) {
        auto* child_0 = object3->field_0.get();
        const s32 value_0 = object->field_0;
        const s32 value_02 = child_0->field_0;
        if (value_02 == value_0) {
            s32 stricmp{};
            if (value_02 == 0) {
                stricmp = value_0 != 0 ? -1 : 0;
            }
            else if (value_0 == 0) {
                stricmp = 1;
            }
            else {
                stricmp = exe::stricmp(child_0->field_4, object->field_4);
            }
            if (stricmp == 0) break;
        }
        ++value;
        object3 = advance(object3, 4);
        if (object3 == advance(object2, object2->field_80 * 4)) {
            return callVirtual<s32>(self->shader.get(), 4, {self, 0, object, arg2, arg3, arg4});
        }
    }
    if (value == -1) return callVirtual<s32>(self->shader.get(), 4, {self, 0, object, arg2, arg3, arg4});
    const s32 value2 = at<s32>(&self->parameters, value * 4);
    return callVirtual<s32>(self->shader.get(), 4, {self, value2, object, arg2, arg3, arg4});
}

// B188A0
// to polish: 3 places without a name
void ShaderOwner_UnloadTextureSlots(ShaderOwner* self) {
    for (u32 i = 0u; i < u32(s16(self->field_38)); ++i) {
        if (i >= u32(s16(self->field_38))) self->field_38 = u16(i + 1);
        Object_21* object = pointer<Object_21>(at<s32>(self, s32(i) * 4 + 12));
        if (object) {
            letGo(object);
            at<s32>(self, s32(i) * 4 + 12) = 0;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_RendererRecords_CopyTail), "auto_render", "RendererRecords_CopyTail", GAME_CDECL(RendererRecords_CopyTail)},
    {EXE_ROW(fn::render::BSP_RendererRecords_Erase), "auto_render", "RendererRecords_Erase", GAME_MEMBER(RendererRecords_Erase)},
    {EXE_ROW(fn::render::BSP_RendererRecordVector_DestroyStorage), "auto_render", "RendererRecordVector_DestroyStorage", GAME_MEMBER(RendererRecordVector_DestroyStorage)},
    {EXE_ROW(fn::render::RendererRecordVector_DestroyStorageThunk), "auto_render", "RendererRecordVector_DestroyStorageThunk", GAME_MEMBER(RendererRecordVector_DestroyStorageThunk)},
    {EXE_ROW(fn::render::BSP_RenderResources_Construct), "auto_render", "RenderResources_Construct", GAME_MEMBER(RenderResources_Construct)},
    {EXE_ROW(fn::render::RenderResources_Destroy), "auto_render", "RenderResources_Destroy", GAME_MEMBER(RenderResources_Destroy)},
    {EXE_ROW(fn::render::forgetRecords), "auto_render", "RendererRecords_Clear", GAME_MEMBER(RendererRecords_Clear)},
    {EXE_ROW(fn::render::SceneRenderCommand_Execute), "auto_render", "SceneRenderCommand_Execute", GAME_MEMBER(SceneRenderCommand_Execute)},
    {EXE_ROW(fn::scene::beginLight), "auto_render", "LightingRecord_Initialize", GAME_MEMBER(LightingRecord_Initialize)},
    {EXE_ROW(fn::render::startRoot), "auto_render", "MaterialPassRoot_Construct", GAME_MEMBER(MaterialPassRoot_Construct)},
    {EXE_ROW(fn::render::addParameter), "auto_render", "Material_RegisterParameter", GAME_MEMBER(Material_RegisterParameter)},
    {EXE_ROW(fn::render::ShaderOwner_UnloadTextureSlots), "auto_render", "ShaderOwner_UnloadTextureSlots", GAME_MEMBER(ShaderOwner_UnloadTextureSlots)},
};
extern "C" const x32::Fn k3a_00B13630 = GAME_CDECL(RendererRecords_CopyTail); extern "C" void k3_00B13630(x32::Cpu& c) { k3a_00B13630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B14480 = GAME_MEMBER(RendererRecords_Erase); extern "C" void k3_00B14480(x32::Cpu& c) { k3a_00B14480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B14A10 = GAME_MEMBER(RenderResources_Construct); extern "C" void k3_00B14A10(x32::Cpu& c) { k3a_00B14A10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B17840 = GAME_MEMBER(LightingRecord_Initialize); extern "C" void k3_00B17840(x32::Cpu& c) { k3a_00B17840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B14500 = GAME_MEMBER(RendererRecordVector_DestroyStorage); extern "C" void k3_00B14500(x32::Cpu& c) { k3a_00B14500(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
