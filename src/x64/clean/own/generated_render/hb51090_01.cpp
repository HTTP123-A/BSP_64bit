// by hand: fix_network, 15.12.2026; the judge: weak
#include "hb51090_calls.h"

namespace game::hb51090 {
namespace {
// B51090
// to polish: 50 places without a name, long
void LuminanceOwner_Initialize_D61FE0(LuminanceOwner* self, ShadowTextureHolder* shadowTextureHolder) {
    auto* object = &self->field_228;
    u32 value = 0u;
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    do {
        const s32 value2 = 1u << s32(value & 0x1Fu);
        auto* allocate2 = as<RenderTextureSurfaceOwner>(allocate(24u));
        string.length = addressOf(allocate2);
        RenderTextureSurfaceOwner* result{};
        if (!allocate2) {
            result = nullptr;
        }
        else {
            result = exe::RenderTextureSurfaceOwner_Construct_D61EB8(allocate2, value2, value2, 114, 0, 0, 0);
        }
        object->renderTextureSurfaceOwner_0.address = addressOf(result);
        value += 2;
        object = advance(object, 4);
    } while (value < 8u);
    auto* allocate3 = as<RenderTextureSurfaceOwner>(allocate(24u));
    string.length = addressOf(allocate3);
    RenderTextureSurfaceOwner* result2{};
    if (!allocate3) {
        result2 = nullptr;
    }
    else {
        result2 = exe::RenderTextureSurfaceOwner_Construct_D61EB8(allocate3, 1, 1, 114, 0, 0, 0);
    }
    self->renderTextureSurfaceOwner_238.address = addressOf(result2);
    auto* allocate4 = as<RenderTextureSurfaceOwner>(allocate(24u));
    string.length = addressOf(allocate4);
    RenderTextureSurfaceOwner* result3{};
    if (!allocate4) {
        result3 = nullptr;
    }
    else {
        result3 = exe::RenderTextureSurfaceOwner_Construct_D61EB8(allocate4, 1, 1, 114, 0, 0, 0);
    }
    self->renderTextureSurfaceOwner_23C.address = addressOf(result3);
    auto* allocate5 = as<RenderTextureSurfaceOwner>(allocate(32u));
    string.length = addressOf(allocate5);
    u32 value3{};
    RenderChild* construct{};
    if (!allocate5) {
        value3 = 0u;
        construct = nullptr;
    }
    else {
        advance(&string, 8)->construct(pointer<char>(kText_cleartargets_mshd));
        construct = exe::PostEffect20h_Construct(allocate5, advance(&string, 8), 3, 0);
        value3 = 1u;
    }
    self->renderChild_210.address = addressOf(construct);
    if (value3 & 1) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string, 12));
        value3 &= 0xFEu;
        if (sizedStoragePool) {
            const s32 value4 = at<s32>(&string, 8) + 1;
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool), sizedStoragePool, value4, 1);
        }
    }
    auto* allocate6 = as<RenderTextureSurfaceOwner>(allocate(32u));
    string.length = addressOf(allocate6);
    RenderChild* construct2{};
    if (!allocate6) {
        construct2 = nullptr;
    }
    else {
        advance(&string, 8)->construct(pointer<char>(kText_SampleAvgLum_mshd));
        value3 = u8(value3 | 2);
        construct2 = exe::PostEffect20h_Construct(allocate6, advance(&string, 8), 3, 0);
    }
    self->renderChild_214.address = addressOf(construct2);
    if (value3 & 2) {
        SizedStoragePool* sizedStoragePool2 = pointer<SizedStoragePool>(at<s32>(&string, 12));
        value3 &= 0xFDu;
        if (sizedStoragePool2) {
            const s32 value5 = at<s32>(&string, 8) + 1;
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool2), sizedStoragePool2, value5, 1);
        }
    }
    const s32 texture = exe::ShadowTextureHolder_GetTexture(shadowTextureHolder);
    exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_214), 0, texture);
    advance(&string, 8)->construct(pointer<char>(kText_cSampleOffsets));
    exe::Material_RegisterFloat4ArrayParameter(exe::RenderChild_GetMaterial14(self->renderChild_214), advance(&string, 8), &self->field_10, 16);
    advance(&string, 8)->destroy();
    const s32 primarySurface = exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->renderTextureSurfaceOwner_234);
    exe::PostEffect_SetColor0Surface(self->renderChild_214, primarySurface);
    auto* allocate7 = as<PostEffect20h>(allocate(32u));
    RenderChild* construct3{};
    if (!allocate7) {
        construct3 = nullptr;
    }
    else {
        advance(&string, 8)->construct(pointer<char>(kText_ResampleAvgLum_mshd));
        value3 = u8(value3 | 4);
        construct3 = exe::PostEffect20h_Construct(allocate7, advance(&string, 8), 3, 0);
    }
    self->renderChild_218.address = addressOf(construct3);
    if (value3 & 4) {
        SizedStoragePool* sizedStoragePool3 = pointer<SizedStoragePool>(at<s32>(&string, 12));
        value3 &= 0xFBu;
        if (sizedStoragePool3) {
            const s32 value6 = at<s32>(&string, 8) + 1;
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool3), sizedStoragePool3, value6, 1);
        }
    }
    const s32 texture2 = exe::ShadowTextureHolder_GetTexture(self->renderTextureSurfaceOwner_234);
    exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_218), 0, texture2);
    advance(&string, 8)->construct(pointer<char>(kText_cSampleOffsets));
    exe::Material_RegisterFloat4ArrayParameter(exe::RenderChild_GetMaterial14(self->renderChild_218), advance(&string, 8), &self->field_10, 16);
    advance(&string, 8)->destroy();
    const s32 primarySurface2 = exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->renderTextureSurfaceOwner_230);
    exe::PostEffect_SetColor0Surface(self->renderChild_218, primarySurface2);
    auto* allocate8 = as<PostEffect20h>(allocate(32u));
    RenderChild* construct4{};
    if (!allocate8) {
        construct4 = nullptr;
    }
    else {
        advance(&string, 8)->construct(pointer<char>(kText_ResampleAvgLum_mshd));
        value3 = u8(value3 | 8);
        construct4 = exe::PostEffect20h_Construct(allocate8, advance(&string, 8), 3, 0);
    }
    self->renderChild_21C.address = addressOf(construct4);
    if (value3 & 8) {
        SizedStoragePool* sizedStoragePool4 = pointer<SizedStoragePool>(at<s32>(&string, 12));
        value3 &= 0xF7u;
        if (sizedStoragePool4) {
            const s32 value7 = at<s32>(&string, 8) + 1;
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool4), sizedStoragePool4, value7, 1);
        }
    }
    const s32 texture3 = exe::ShadowTextureHolder_GetTexture(self->renderTextureSurfaceOwner_230);
    exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_21C), 0, texture3);
    advance(&string, 8)->construct(pointer<char>(kText_cSampleOffsets));
    exe::Material_RegisterFloat4ArrayParameter(exe::RenderChild_GetMaterial14(self->renderChild_21C), advance(&string, 8), &self->field_10, 16);
    advance(&string, 8)->destroy();
    const s32 primarySurface3 = exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->field_228.field_4);
    exe::PostEffect_SetColor0Surface(self->renderChild_21C, primarySurface3);
    auto* allocate9 = as<PostEffect20h>(allocate(32u));
    RenderChild* construct5{};
    if (!allocate9) {
        construct5 = nullptr;
    }
    else {
        advance(&string, 8)->construct(pointer<char>(kText_ResampleAvgLumExp_mshd));
        value3 = u8(value3 | 0x10u);
        construct5 = exe::PostEffect20h_Construct(allocate9, advance(&string, 8), 3, 0);
    }
    self->renderChild_220.address = addressOf(construct5);
    if (value3 & 0x10u) {
        SizedStoragePool* sizedStoragePool5 = pointer<SizedStoragePool>(at<s32>(&string, 12));
        value3 &= 0xEFu;
        if (sizedStoragePool5) {
            const s32 value8 = at<s32>(&string, 8) + 1;
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool5), sizedStoragePool5, value8, 1);
        }
    }
    const s32 texture4 = exe::ShadowTextureHolder_GetTexture(self->field_228.field_4);
    exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_220), 0, texture4);
    advance(&string, 8)->construct(pointer<char>(kText_cSampleOffsets));
    exe::Material_RegisterFloat4ArrayParameter(exe::RenderChild_GetMaterial14(self->renderChild_220), advance(&string, 8), &self->field_10, 16);
    advance(&string, 8)->destroy();
    const s32 primarySurface4 = exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->field_228.renderTextureSurfaceOwner_0);
    exe::PostEffect_SetColor0Surface(self->renderChild_220, primarySurface4);
    auto* allocate10 = as<PostEffect20h>(allocate(32u));
    RenderChild* construct6{};
    if (!allocate10) {
        construct6 = nullptr;
    }
    else {
        advance(&string, 8)->construct(pointer<char>(kText_CalculateAdaptedLum_mshd));
        value3 = u8(value3 | 0x20u);
        construct6 = exe::PostEffect20h_Construct(allocate10, advance(&string, 8), 3, 0);
    }
    self->renderChild_224.address = addressOf(construct6);
    if (value3 & 0x20u) advance(&string, 8)->destroy();
    string.construct(pointer<char>(kText_cAdaptationPercent));
    exe::Material_RegisterFloatParameter(exe::RenderChild_GetMaterial14(self->renderChild_224), &string, &self->field_240);
    string.destroy();
    auto* result4 = callVirtual<Object_10*>(g_F8D394.get(), 34, {1, 1, 1, 114, 2});
    self->field_244.address = addressOf(result4);
    self->field_248 = callVirtual<s32>(result4, 12, {0, 0});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_LuminanceOwner_Initialize_D61FE0), "auto_render", "LuminanceOwner_Initialize_D61FE0", GAME_MEMBER(LuminanceOwner_Initialize_D61FE0)},
};
const bool installed = install(rows);
}  // namespace
}
