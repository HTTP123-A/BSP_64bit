// xrenderb52400e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb52400e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb52400e {
namespace {
// B52400
// to polish: 4 places without a name
void RenderServiceTextureHelper_Destroy(RenderServiceTextureHelper* self) {
    self->field_0 = kTable_RenderServiceTextureHelper;
    exe::RenderServiceTextureHelper_ReleaseAuxiliaries(self);
    auto* child_18 = self->field_18.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_18) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_18, 4)}) == 0) callVirtual(child_18, 0);
        self->field_18.address = 0;
    }
    auto* child_3C = self->field_3C.get();
    if (child_3C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_3C, 4)}) == 0) callVirtual(child_3C, 0);
        self->field_3C.address = 0;
    }
    auto* child_70 = self->field_70.get();
    if (child_70) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_70, 4)}) == 0) callVirtual(child_70, 0);
        self->field_70.address = 0;
    }
    auto* child_98 = self->field_98.get();
    if (child_98) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_98, 4)}) == 0) callVirtual(child_98, 0);
        self->field_98.address = 0;
    }
    auto* textureVector24 = &self->field_A4;
    exe::TextureVector24_Resize(textureVector24, 0);
    exe::free(textureVector24->field_0);
    auto* textureVector12 = &self->field_8C;
    exe::TextureVector12_Resize(textureVector12, 0);
    exe::free(textureVector12->field_0);
    auto* textureVector242 = &self->field_7C;
    exe::TextureVector24_Resize(textureVector242, 0);
    exe::free(textureVector242->field_0);
    auto* textureVector243 = &self->field_24;
    exe::TextureVector24_Resize(textureVector243, 0);
    exe::free(textureVector243->field_0);
    exe::RefCounted_DestroyBase(self);
}

// B52550
// to polish: 24 places without a name
RenderServiceTextureHelper* RenderServiceTextureHelper_Construct(RenderServiceTextureHelper* self) {
    self->field_0 = kTable_LogicalTextureBase;
    struct { String part; u8 rest[28]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = addressOf(self);
    self->field_4 = 1;
    self->field_0 = kTable_RenderServiceTextureHelper;
    self->field_24.field_0 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_7C.field_0 = 0;
    self->field_80 = 0;
    self->field_84 = 0;
    self->field_8C.field_0 = 0;
    self->field_90 = 0;
    self->field_94 = 0;
    self->field_A4.field_0 = 0;
    self->field_A8 = 0;
    self->field_AC = 0;
    string.construct(pointer<char>(kText_kosz_01_tga));
    self->field_18.address = addressOf(callVirtual<Object_4*>(g_F8D394.get(), 25, {&string, 0}));
    string.destroy();
    auto* child_18 = self->field_18.get();
    string.length = addressOf(callVirtual<PostEffect20h*>(child_18, 19));
    const u32 result = callVirtual<u32>(child_18, 18);
    const s32 value = result / u32(string.length);
    self->field_30 = 0;
    at<s32>(&string, 12) = 0;
    at<s32>(&string, 16) = 0;
    self->field_1C = value;
    exe::NativeString_Resize(advance(&string, 12), 11, 1);
    const s32 value2 = at<s32>(&string, 16);
    if (value2 != 0) std::memcpy(pointer<void>(value2), pointer<void>(kText_szor_01_tga), u32(at<s32>(&string, 12) + 1));
    self->field_3C.address = addressOf(callVirtual<Object_5*>(g_F8D394.get(), 25, {advance(&string, 12), 0}));
    advance(&string, 12)->destroy();
    auto* child_3C = self->field_3C.get();
    string.length = addressOf(callVirtual<PostEffect20h*>(child_3C, 19));
    const u32 result2 = callVirtual<u32>(child_3C, 18);
    const s32 value3 = result2 / u32(string.length);
    self->field_68 = 0;
    at<s32>(&string, 20) = 0;
    at<s32>(&string, 24) = 0;
    self->field_40 = value3;
    exe::NativeString_Resize(advance(&string, 20), 10, 1);
    const s32 value4 = at<s32>(&string, 24);
    if (value4 != 0) std::memcpy(pointer<void>(value4), pointer<void>(kText_csikok_tga), u32(at<s32>(&string, 20) + 1));
    self->field_70.address = addressOf(callVirtual<Object_6*>(g_F8D394.get(), 25, {advance(&string, 20), 0}));
    advance(&string, 20)->destroy();
    self->field_74 = callVirtual<u32>(self->field_70.get(), 18) >> 1;
    self->field_88 = 0;
    advance(&string, 28)->construct(pointer<char>(kText_splotch_tga));
    self->field_98.address = addressOf(callVirtual<Object_7*>(g_F8D394.get(), 25, {advance(&string, 28), 0}));
    advance(&string, 28)->destroy();
    auto* child_98 = self->field_98.get();
    const u32 result3 = callVirtual<u32>(child_98, 19);
    const u32 result4 = callVirtual<u32>(child_98, 18);
    self->field_B0 = 0;
    self->field_9C = result4 / result3;
    return self;
}

// B540B0
// to polish: 7 places without a name
void DepthDownscalePass_Initialize(DepthDownscalePass* self, ShadowTextureHolder* shadowTextureHolder, s32 arg2, s32 arg3, s32 arg4) {
    auto* allocate2 = as<PostEffect20h>(allocate(32u));
    struct { String part; u8 rest[16]; } string_{};
    String& string = string_.part;
    string.length = addressOf(allocate2);
    RenderChild* construct{};
    u32 value{};
    if (!allocate2) {
        value = 0u;
        construct = nullptr;
    }
    else {
        exe::NativeString_Assign(advance(&string, 8), kText_downscale_depth_mshd);
        construct = exe::PostEffect20h_Construct(allocate2, advance(&string, 8), 3, 0);
        value = 1u;
    }
    self->renderChild_8.address = addressOf(construct);
    if (value & 1) advance(&string, 8)->destroy();
    const s32 value2 = arg2 * 2;
    float x = float(value2);
    if (value2 < 0) x += 4.2949673e+09f;
    const s32 value3 = arg3 * 2;
    at<float>(&string, 8) = 0.5f / x;
    float x2 = float(value3);
    if (value3 < 0) x2 += 4.2949673e+09f;
    auto* object = &self->field_10;
    object->field_8 = 0.0f;
    object->field_C = 0.0f;
    string.length = 0;
    string.characters.address = 0;
    at<float>(&string, 12) = 0.5f / x2;
    object->field_0 = at<float>(&string, 8);
    object->field_4 = at<float>(&string, 12);
    exe::NativeString_Resize(&string, 14, 1);
    auto* characters = string.characters.get();
    if (characters) std::memcpy(characters, pointer<void>(kText_cSampleOffsets), u32(string.length + 1));
    exe::Material_RegisterFloat4ArrayParameter(exe::RenderChild_GetMaterial14(self->renderChild_8), &string, object, 1);
    string.destroy();
    auto* texture = exe::ShadowTextureHolder_GetTexture(shadowTextureHolder);
    exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_8), 0, texture);
    auto* allocate3 = as<RenderTextureSurfaceOwner>(allocate(24u));
    RenderTextureSurfaceOwner* result{};
    if (!allocate3) {
        result = nullptr;
    }
    else {
        result = exe::RenderTextureSurfaceOwner_Construct_D61EB8(allocate3, arg2, arg3, arg4, 0, 0, 0);
    }
    self->renderTextureSurfaceOwner_C.address = addressOf(result);
    const s32 primarySurface = exe::RenderTextureSurfaceOwner_GetPrimarySurface(result);
    exe::PostEffect_SetColor0Surface(self->renderChild_8, primarySurface);
}

// B544F0
// to polish: 7 places without a name
void Downscale4x4Pass_Initialize(Downscale4x4Pass* self, ShadowTextureHolder* shadowTextureHolder, s32 arg2, s32 arg3, s32 arg4) {
    auto* allocate2 = as<PostEffect20h>(allocate(32u));
    struct { String part; u8 rest[16]; } string_{};
    String& string = string_.part;
    string.length = addressOf(allocate2);
    RenderChild* construct{};
    u32 value{};
    if (!allocate2) {
        value = 0u;
        construct = nullptr;
    }
    else {
        exe::NativeString_Assign(advance(&string, 8), kText_downscale4x4_mshd);
        construct = exe::PostEffect20h_Construct(allocate2, advance(&string, 8), 3, 0);
        value = 1u;
    }
    self->renderChild_8.address = addressOf(construct);
    if (value & 1) advance(&string, 8)->destroy();
    string.construct(pointer<char>(kText_cInvTextureSize));
    auto* object = &self->field_210;
    exe::Material_RegisterFloat4ArrayParameter(exe::RenderChild_GetMaterial14(self->renderChild_8), &string, object, 1);
    string.destroy();
    auto* texture = exe::ShadowTextureHolder_GetTexture(shadowTextureHolder);
    exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_8), 0, texture);
    auto* object_18 = g_109CF04.get();
    const s32 value_28 = object_18->field_28;
    const float x = 1.0f / float(object_18->field_24);
    object->field_8 = 0.0f;
    object->field_C = 0.0f;
    at<float>(&string, 8) = x;
    at<float>(&string, 12) = 1.0f / float(value_28);
    object->field_0 = at<float>(&string, 8);
    object->field_4 = at<float>(&string, 12);
    auto* allocate3 = as<RenderTextureSurfaceOwner>(allocate(24u));
    RenderTextureSurfaceOwner* result{};
    if (!allocate3) {
        result = nullptr;
    }
    else {
        result = exe::RenderTextureSurfaceOwner_Construct_D61EB8(allocate3, arg2, arg3, arg4, 0, 0, 0);
    }
    self->renderTextureSurfaceOwner_C.address = addressOf(result);
    const s32 primarySurface = exe::RenderTextureSurfaceOwner_GetPrimarySurface(result);
    exe::PostEffect_SetColor0Surface(self->renderChild_8, primarySurface);
}

// B546F0
// to polish: 3 places without a name
void Downscale2x2Pass_Initialize(Downscale2x2Pass* self, ShadowTextureHolder* shadowTextureHolder, s32 arg2, s32 arg3, s32 arg4) {
    auto* allocate2 = as<PostEffect20h>(allocate(32u));
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    string.length = addressOf(allocate2);
    u32 value{};
    RenderChild* construct{};
    if (!allocate2) {
        value = 0u;
        construct = nullptr;
    }
    else {
        exe::NativeString_Assign(advance(&string, 8), kText_downscale2x2_mshd);
        construct = exe::PostEffect20h_Construct(allocate2, advance(&string, 8), 3, 0);
        value = 1u;
    }
    self->renderChild_8.address = addressOf(construct);
    if (value & 1) advance(&string, 8)->destroy();
    string.construct(pointer<char>(kText_cSampleOffsets));
    auto* object = &self->field_10;
    exe::Material_RegisterFloat4ArrayParameter(exe::RenderChild_GetMaterial14(self->renderChild_8), &string, object, 4);
    string.destroy();
    auto* texture = exe::ShadowTextureHolder_GetTexture(shadowTextureHolder);
    exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_8), 0, texture);
    auto* object_18 = g_109CF04.get();
    exe::Downscale2x2_WriteSampleOffsets(object_18->field_24, object_18->field_28, object);
    auto* allocate3 = as<RenderTextureSurfaceOwner>(allocate(24u));
    RenderTextureSurfaceOwner* result{};
    if (!allocate3) {
        result = nullptr;
    }
    else {
        result = exe::RenderTextureSurfaceOwner_Construct_D61EB8(allocate3, arg2, arg3, arg4, 0, 0, 0);
    }
    self->renderTextureSurfaceOwner_C.address = addressOf(result);
    const s32 primarySurface = exe::RenderTextureSurfaceOwner_GetPrimarySurface(result);
    exe::PostEffect_SetColor0Surface(self->renderChild_8, primarySurface);
}

// B54940
// to polish: 6 places without a name
void BrightPass_Initialize_D5E1B4(BrightPass* self, ShadowTextureHolder* shadowTextureHolder, s32 arg2, s32 arg3, s32 arg4) {
    auto* allocate2 = as<PostEffect20h>(allocate(32u));
    struct { String part; u8 rest[16]; } string_{};
    String& string = string_.part;
    string.length = addressOf(allocate2);
    RenderChild* construct{};
    u32 value{};
    if (!allocate2) {
        value = 0u;
        construct = nullptr;
    }
    else {
        exe::NativeString_Assign(advance(&string, 16), kText_brightpassfilter_mshd);
        construct = exe::PostEffect20h_Construct(allocate2, advance(&string, 16), 3, 0);
        value = 1u;
    }
    self->renderChild_8.address = addressOf(construct);
    if (value & 1) advance(&string, 16)->destroy();
    string.construct(pointer<char>(kText_cBrightPassTreshold));
    exe::Material_RegisterFloatParameter(exe::RenderChild_GetMaterial14(self->renderChild_8), &string, &self->field_210);
    string.destroy();
    string.construct(pointer<char>(kText_cBrightPassOffset));
    exe::Material_RegisterFloatParameter(exe::RenderChild_GetMaterial14(self->renderChild_8), &string, &self->field_214);
    string.destroy();
    string.construct(pointer<char>(kText_cMiddleGray));
    exe::Material_RegisterFloatParameter(exe::RenderChild_GetMaterial14(self->renderChild_8), &string, &self->field_218);
    string.destroy();
    string.construct(pointer<char>(kText_cMinLuminance));
    exe::Material_RegisterFloatParameter(exe::RenderChild_GetMaterial14(self->renderChild_8), &string, &self->field_21C);
    string.destroy();
    advance(&string, 8)->construct(pointer<char>(kText_cMaxLuminance));
    exe::Material_RegisterFloatParameter(exe::RenderChild_GetMaterial14(self->renderChild_8), advance(&string, 8), &self->field_220);
    advance(&string, 8)->destroy();
    auto* texture = exe::ShadowTextureHolder_GetTexture(shadowTextureHolder);
    exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_8), 0, texture);
    auto* allocate3 = as<RenderTextureSurfaceOwner>(allocate(24u));
    RenderTextureSurfaceOwner* result{};
    if (!allocate3) {
        result = nullptr;
    }
    else {
        result = exe::RenderTextureSurfaceOwner_Construct_D61EB8(allocate3, arg2, arg3, arg4, 0, 0, 0);
    }
    self->renderTextureSurfaceOwner_C.address = addressOf(result);
    const s32 primarySurface = exe::RenderTextureSurfaceOwner_GetPrimarySurface(result);
    exe::PostEffect_SetColor0Surface(self->renderChild_8, primarySurface);
}

// B54CE0
void BloomOwner_Render(BloomOwner* self) {
    exe::PostEffect_SampleOffsetsGaussBlur5x5(self->field_10, self->field_14, &self->field_228, &self->field_328, 1.0f);
    const s32 primarySurface = exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->field_18.renderTextureSurfaceOwner_0);
    exe::PostEffect_SetColor0Surface(self->postEffect_24, primarySurface);
    exe::PostEffect_DrawFullscreenPrimitive(self->postEffect_24, 0);
    auto* texture = exe::ShadowTextureHolder_GetTexture(self->field_18.renderTextureSurfaceOwner_0);
    auto* texture2 = exe::ShadowTextureHolder_GetTexture(self->field_18.renderTextureSurfaceOwner_0);
    const s32 value_438 = self->field_438;
    auto* object = &self->field_28;
    const s32 result = callVirtual<s32>(texture, 16);
    exe::PostEffect_SampleOffsetsBloom15(callVirtual<s32>(texture2, 15), result, object, &self->field_128, value_438, 1.0f);
    auto* object2 = as<Object_24>(advance(&self->field_28, 4));
    s32 value = 16;
    for (;;) {
        object2->field_0 = 0.0f;
        object2 = advance(object2, 16);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* texture3 = exe::ShadowTextureHolder_GetTexture(self->field_18.renderTextureSurfaceOwner_0);
    exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_8), 0, texture3);
    const s32 primarySurface2 = exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->field_18.field_4);
    exe::PostEffect_SetColor0Surface(self->renderChild_8, primarySurface2);
    exe::PostEffect_DrawFullscreenPrimitive(self->renderChild_8, 0);
    auto* texture4 = exe::ShadowTextureHolder_GetTexture(self->field_18.renderTextureSurfaceOwner_0);
    auto* texture5 = exe::ShadowTextureHolder_GetTexture(self->field_18.field_4);
    const s32 value_4382 = self->field_438;
    const s32 result2 = callVirtual<s32>(texture4, 16);
    exe::PostEffect_SampleOffsetsBloom15(callVirtual<s32>(texture5, 15), result2, object, &self->field_128, value_4382, 1.0f);
    s32 value3 = 16;
    s32 value4{};
    for (;;) {
        object->field_0 = 0.0f;
        object = advance(object, 16);
        value4 = value3 - 1;
        if (value3 == 1) break;
        value3 = value4;
    }
    callVirtual(g_F8D394.get(), 38, {value4});
    auto* texture6 = exe::ShadowTextureHolder_GetTexture(self->field_18.field_4);
    exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_8), 0, texture6);
    const s32 primarySurface3 = exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->renderTextureSurfaceOwner_20);
    exe::PostEffect_SetColor0Surface(self->renderChild_8, primarySurface3);
    exe::PostEffect_DrawFullscreenPrimitive(self->renderChild_8, 0);
}

// B54E70
BloomOwner* BloomOwner_Construct_D62150(BloomOwner* self) {
    self->field_0 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->field_C = 0;
    self->field_0 = kTable_BloomOwner;
    self->field_18.renderTextureSurfaceOwner_0.address = 0;
    self->field_18.field_4.address = 0;
    self->renderTextureSurfaceOwner_20.address = 0;
    self->postEffect_24.address = 0;
    self->renderChild_8.address = 0;
    return self;
}

// B54EA0
void BloomOwner_Destroy_D62150(BloomOwner* self) {
    self->field_0 = kTable_BloomOwner;
    auto* object = &self->field_18;
    s32 value = 3;
    for (;;) {
        auto* renderTextureSurfaceOwner_0 = object->renderTextureSurfaceOwner_0.get();
        if (renderTextureSurfaceOwner_0) {
            letGo(renderTextureSurfaceOwner_0);
            object->renderTextureSurfaceOwner_0.address = 0;
        }
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* postEffect_24 = self->postEffect_24.get();
    if (postEffect_24) {
        letGo(postEffect_24);
        self->postEffect_24.address = 0;
    }
    auto* renderChild_8 = self->renderChild_8.get();
    if (renderChild_8) {
        letGo(renderChild_8);
        self->renderChild_8.address = 0;
    }
    exe::RenderEffectBase_Destroy_D5E140(self);
}

// B55680
void PooledRenderBatch_RecycleZeroReference(PooledRenderBatch* self) {
    callVirtual(self, 1 /* DeletingDestructor */, {0});
    exe::RenderBatchPool_AppendDeadSlot(exe::RenderBatchPool_GetSingleton(0) + 4, self);
}

// B56DE0
void ShaderStateList_DestroyAndReturn(ShaderStateList* self) {
    auto* shaderStatePairs_0 = self->shaderStatePairs_0.get();
    if (!shaderStatePairs_0) return;
    if (shaderStatePairs_0->field_8 < 0) exe::ShaderStatePairs_Reserve(shaderStatePairs_0, 0);
    while (shaderStatePairs_0->field_4 > 0) --shaderStatePairs_0->field_4;
    shaderStatePairs_0->field_4 = 0;
    exe::free(shaderStatePairs_0->field_0);
    exe::ShaderStateListPool_ReturnGlobalSlot(shaderStatePairs_0);
    self->shaderStatePairs_0.address = 0;
}

// B56EA0
void ShaderSampler_Destroy(ShaderSampler* self) {
    self->field_0 = kTable_ShaderSampler;
    exe::ShaderStateList_DestroyAndReturn(&self->field_24);
    exe::ShaderStateList_DestroyAndReturn(&self->field_28);
    self->field_18.destroy();
    self->field_4.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::RenderServiceTextureHelper_Destroy), "auto_render", "RenderServiceTextureHelper_Destroy", GAME_MEMBER(RenderServiceTextureHelper_Destroy)},
    {EXE_ROW(fn::render::BSP_RenderServiceTextureHelper_Construct), "auto_render", "RenderServiceTextureHelper_Construct", GAME_MEMBER(RenderServiceTextureHelper_Construct)},
    {EXE_ROW(fn::app::BSP_DepthDownscalePass_Initialize), "auto_render", "DepthDownscalePass_Initialize", GAME_MEMBER(DepthDownscalePass_Initialize)},
    {EXE_ROW(fn::app::BSP_Downscale4x4Pass_Initialize), "auto_render", "Downscale4x4Pass_Initialize", GAME_MEMBER(Downscale4x4Pass_Initialize)},
    {EXE_ROW(fn::app::BSP_Downscale2x2Pass_Initialize), "auto_render", "Downscale2x2Pass_Initialize", GAME_MEMBER(Downscale2x2Pass_Initialize)},
    {EXE_ROW(fn::app::BSP_BrightPass_Initialize_D5E1B4), "auto_render", "BrightPass_Initialize_D5E1B4", GAME_MEMBER(BrightPass_Initialize_D5E1B4)},
    {EXE_ROW(fn::render::BloomOwner_Render), "auto_render", "BloomOwner_Render", GAME_MEMBER(BloomOwner_Render)},
    {EXE_ROW(fn::other::BSP_BloomOwner_Construct_D62150), "auto_render", "BloomOwner_Construct_D62150", GAME_MEMBER(BloomOwner_Construct_D62150)},
    {EXE_ROW(fn::render::BloomOwner_Destroy_D62150), "auto_render", "BloomOwner_Destroy_D62150", GAME_MEMBER(BloomOwner_Destroy_D62150)},
    {EXE_ROW(fn::render::PooledRenderBatch_RecycleZeroReference), "auto_render", "PooledRenderBatch_RecycleZeroReference", GAME_MEMBER(PooledRenderBatch_RecycleZeroReference)},
    {EXE_ROW(fn::render::BSP_ShaderStateList_DestroyAndReturn), "auto_render", "ShaderStateList_DestroyAndReturn", GAME_MEMBER(ShaderStateList_DestroyAndReturn)},
    {EXE_ROW(fn::render::ShaderSampler_Destroy), "auto_render", "ShaderSampler_Destroy", GAME_MEMBER(ShaderSampler_Destroy)},
};
extern "C" const x32::Fn k3a_00B52550 = GAME_MEMBER(RenderServiceTextureHelper_Construct); extern "C" void k3_00B52550(x32::Cpu& c) { k3a_00B52550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B56DE0 = GAME_MEMBER(ShaderStateList_DestroyAndReturn); extern "C" void k3_00B56DE0(x32::Cpu& c) { k3a_00B56DE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
