// xrenderb50050z_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb50050z_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb50050z {
namespace {
// B50050
// to polish: 144 places without a name, long
void LuminanceOwner_MeasureAndAdapt(LuminanceOwner* self, float x1) {
    self->field_240 = x1;
    auto* material14 = exe::RenderChild_GetMaterial14(self->renderChild_214);
    auto* object = s16(material14->textureCount) <= 0 ? nullptr : material14->firstTexture.get();
    void* p = &self->field_10;
    const s32 result = callVirtual<s32>(object, 16);
    exe::PostEffect_SampleOffsetsAvgLum3x3(callVirtual<s32>(object, 15), result, p);
    const s32 result2 = callVirtual<s32>(exe::FrameTargets_GetColorSurface(exe::PostEffectPass_GetRaw08(self->renderChild_214), 0), 7);
    float x = float(result2);
    if (result2 < 0) x += 4.2949673e+09f;
    const s32 result3 = callVirtual<s32>(exe::FrameTargets_GetColorSurface(exe::PostEffectPass_GetRaw08(self->renderChild_214), 0), 8);
    float x2 = float(result3);
    if (result3 < 0) x2 += 4.2949673e+09f;
    auto* object2 = &self->field_18;
    const float x3 = 0.5f / x2;
    const float x4 = 0.5f / x;
    auto* object3 = object2;
    s32 value = 2;
    s32 value2{};
    for (;;) {
        at<float>(object3, -8) += x4;
        at<float>(object3, -4) += x3;
        object3->field_0 += 0.0f;
        object3->field_4 += 0.0f;
        object3->field_8 = x4 + object3->field_8;
        object3->field_C += x3;
        object3->field_10 += 0.0f;
        object3->field_14 += 0.0f;
        object3->field_18 += x4;
        object3->field_1C = x3 + object3->field_1C;
        object3->field_20 += 0.0f;
        object3->field_24 += 0.0f;
        object3->field_28 = x4 + object3->field_28;
        object3->field_2C = x3 + object3->field_2C;
        object3->field_30 += 0.0f;
        object3->field_34 += 0.0f;
        auto* object4 = advance(object3, 128);
        value2 = value - 1;
        at<float>(object4, -72) = object3->field_38 + x4;
        at<float>(object4, -68) += x3;
        at<float>(object4, -64) += 0.0f;
        at<float>(object4, -60) += 0.0f;
        at<float>(object4, -56) = x4 + at<float>(object4, -56);
        at<float>(object4, -52) += x3;
        at<float>(object4, -48) += 0.0f;
        at<float>(object4, -44) += 0.0f;
        at<float>(object4, -40) += x4;
        at<float>(object4, -36) = x3 + at<float>(object4, -36);
        at<float>(object4, -32) += 0.0f;
        at<float>(object4, -28) += 0.0f;
        at<float>(object4, -24) = x4 + at<float>(object4, -24);
        at<float>(object4, -20) = x3 + at<float>(object4, -20);
        at<float>(object4, -16) += 0.0f;
        at<float>(object4, -12) += 0.0f;
        if (value == 1) break;
        object3 = object4;
        value = value2;
    }
    exe::PostEffect_DrawFullscreenPrimitive(self->renderChild_214, value2);
    auto* texture = exe::ShadowTextureHolder_GetTexture(self->shadowTextureHolder_234);
    auto* texture2 = exe::ShadowTextureHolder_GetTexture(self->shadowTextureHolder_234);
    const s32 result4 = callVirtual<s32>(texture, 16);
    exe::PostEffect_SampleOffsetsDownScale4x4(callVirtual<s32>(texture2, 15), result4, p);
    const s32 result5 = callVirtual<s32>(exe::FrameTargets_GetColorSurface(exe::PostEffectPass_GetRaw08(self->postEffectPass_218), 0), 7);
    float x5 = float(result5);
    if (result5 < 0) x5 += 4.2949673e+09f;
    const s32 result6 = callVirtual<s32>(exe::FrameTargets_GetColorSurface(exe::PostEffectPass_GetRaw08(self->postEffectPass_218), 0), 8);
    float x6 = float(result6);
    if (result6 < 0) x6 += 4.2949673e+09f;
    const float x7 = 0.5f / x6;
    const float x8 = 0.5f / x5;
    auto* object5 = object2;
    s32 value3 = 2;
    s32 value4{};
    for (;;) {
        at<float>(object5, -8) = x8 + at<float>(object5, -8);
        at<float>(object5, -4) = x7 + at<float>(object5, -4);
        object5->field_0 += 0.0f;
        object5->field_4 += 0.0f;
        object5->field_8 += x8;
        object5->field_C = x7 + object5->field_C;
        object5->field_10 += 0.0f;
        object5->field_14 += 0.0f;
        object5->field_18 = x8 + object5->field_18;
        object5->field_1C += x7;
        object5->field_20 += 0.0f;
        object5->field_24 += 0.0f;
        object5->field_28 += x8;
        object5->field_2C += x7;
        object5->field_30 += 0.0f;
        object5->field_34 += 0.0f;
        auto* object6 = advance(object5, 128);
        value4 = value3 - 1;
        at<float>(object6, -72) = x8 + object5->field_38;
        at<float>(object6, -68) = x7 + at<float>(object6, -68);
        at<float>(object6, -64) += 0.0f;
        at<float>(object6, -60) += 0.0f;
        at<float>(object6, -56) += x8;
        at<float>(object6, -52) = x7 + at<float>(object6, -52);
        at<float>(object6, -48) += 0.0f;
        at<float>(object6, -44) += 0.0f;
        at<float>(object6, -40) = x8 + at<float>(object6, -40);
        at<float>(object6, -36) += x7;
        at<float>(object6, -32) += 0.0f;
        at<float>(object6, -28) += 0.0f;
        at<float>(object6, -24) += x8;
        at<float>(object6, -20) += x7;
        at<float>(object6, -16) += 0.0f;
        at<float>(object6, -12) += 0.0f;
        if (value3 == 1) break;
        object5 = object6;
        value3 = value4;
    }
    exe::PostEffect_DrawFullscreenPrimitive(self->postEffectPass_218, value4);
    auto* texture3 = exe::ShadowTextureHolder_GetTexture(self->shadowTextureHolder_230);
    auto* texture4 = exe::ShadowTextureHolder_GetTexture(self->shadowTextureHolder_230);
    const s32 result7 = callVirtual<s32>(texture3, 16);
    exe::PostEffect_SampleOffsetsDownScale4x4(callVirtual<s32>(texture4, 15), result7, p);
    const s32 result8 = callVirtual<s32>(exe::FrameTargets_GetColorSurface(exe::PostEffectPass_GetRaw08(self->postEffectPass_21C), 0), 7);
    float x9 = float(result8);
    if (result8 < 0) x9 += 4.2949673e+09f;
    const s32 result9 = callVirtual<s32>(exe::FrameTargets_GetColorSurface(exe::PostEffectPass_GetRaw08(self->postEffectPass_21C), 0), 8);
    float x10 = float(result9);
    if (result9 < 0) x10 += 4.2949673e+09f;
    const float x11 = 0.5f / x10;
    const float x12 = 0.5f / x9;
    auto* object7 = object2;
    s32 value5 = 2;
    s32 value6{};
    for (;;) {
        at<float>(object7, -8) += x12;
        at<float>(object7, -4) = x11 + at<float>(object7, -4);
        object7->field_0 += 0.0f;
        object7->field_4 += 0.0f;
        object7->field_8 = x12 + object7->field_8;
        object7->field_C = x11 + object7->field_C;
        object7->field_10 += 0.0f;
        object7->field_14 += 0.0f;
        object7->field_18 += x12;
        object7->field_1C = x11 + object7->field_1C;
        object7->field_20 += 0.0f;
        object7->field_24 += 0.0f;
        object7->field_28 = x12 + object7->field_28;
        object7->field_2C += x11;
        object7->field_30 += 0.0f;
        object7->field_34 += 0.0f;
        auto* object8 = advance(object7, 128);
        value6 = value5 - 1;
        at<float>(object8, -72) = object7->field_38 + x12;
        at<float>(object8, -68) += x11;
        at<float>(object8, -64) += 0.0f;
        at<float>(object8, -60) += 0.0f;
        at<float>(object8, -56) = x12 + at<float>(object8, -56);
        at<float>(object8, -52) = x11 + at<float>(object8, -52);
        at<float>(object8, -48) += 0.0f;
        at<float>(object8, -44) += 0.0f;
        at<float>(object8, -40) += x12;
        at<float>(object8, -36) = x11 + at<float>(object8, -36);
        at<float>(object8, -32) += 0.0f;
        at<float>(object8, -28) += 0.0f;
        at<float>(object8, -24) = x12 + at<float>(object8, -24);
        at<float>(object8, -20) += x11;
        at<float>(object8, -16) += 0.0f;
        at<float>(object8, -12) += 0.0f;
        if (value5 == 1) break;
        object7 = object8;
        value5 = value6;
    }
    exe::PostEffect_DrawFullscreenPrimitive(self->postEffectPass_21C, value6);
    auto* texture5 = exe::ShadowTextureHolder_GetTexture(self->shadowTextureHolder_22C);
    auto* texture6 = exe::ShadowTextureHolder_GetTexture(self->shadowTextureHolder_22C);
    const s32 result10 = callVirtual<s32>(texture5, 16);
    exe::PostEffect_SampleOffsetsDownScale4x4(callVirtual<s32>(texture6, 15), result10, p);
    const s32 result11 = callVirtual<s32>(exe::FrameTargets_GetColorSurface(exe::PostEffectPass_GetRaw08(self->postEffectPass_220), 0), 7);
    float x13 = float(result11);
    if (result11 < 0) x13 += 4.2949673e+09f;
    const u32 value7 = bitsOf(x13);
    const s32 result12 = callVirtual<s32>(exe::FrameTargets_GetColorSurface(exe::PostEffectPass_GetRaw08(self->postEffectPass_220), 0), 8);
    float x14 = float(result12);
    if (result12 < 0) x14 += 4.2949673e+09f;
    const float x15 = 0.5f / x14;
    const float x16 = 0.5f / floatOf(value7);
    s32 value8 = 2;
    s32 value9{};
    for (;;) {
        at<float>(object2, -8) += x16;
        at<float>(object2, -4) += x15;
        object2->field_0 += 0.0f;
        object2->field_4 += 0.0f;
        object2->field_8 = x16 + object2->field_8;
        object2->field_C += x15;
        object2->field_10 += 0.0f;
        object2->field_14 += 0.0f;
        object2->field_18 += x16;
        object2->field_1C = x15 + object2->field_1C;
        object2->field_20 += 0.0f;
        object2->field_24 += 0.0f;
        object2->field_28 = x16 + object2->field_28;
        object2->field_2C = x15 + object2->field_2C;
        object2->field_30 += 0.0f;
        object2->field_34 += 0.0f;
        auto* object9 = advance(object2, 128);
        value9 = value8 - 1;
        at<float>(object9, -72) = object2->field_38 + x16;
        at<float>(object9, -68) += x15;
        at<float>(object9, -64) += 0.0f;
        at<float>(object9, -60) += 0.0f;
        at<float>(object9, -56) = x16 + at<float>(object9, -56);
        at<float>(object9, -52) += x15;
        at<float>(object9, -48) += 0.0f;
        at<float>(object9, -44) += 0.0f;
        at<float>(object9, -40) += x16;
        at<float>(object9, -36) = x15 + at<float>(object9, -36);
        at<float>(object9, -32) += 0.0f;
        at<float>(object9, -28) += 0.0f;
        at<float>(object9, -24) = x16 + at<float>(object9, -24);
        at<float>(object9, -20) = x15 + at<float>(object9, -20);
        at<float>(object9, -16) += 0.0f;
        at<float>(object9, -12) += 0.0f;
        if (value8 == 1) break;
        object2 = object9;
        value8 = value9;
    }
    exe::PostEffect_DrawFullscreenPrimitive(self->postEffectPass_220, value9);
    if (self->field_24C != 0) {
        exe::Camera_SetClearFlags(exe::function_B4CBB0(self->postEffect_210), 1);
        const s32 value10 = (((((((value7 & 0xFF00FFFFu) | 0xFF0000u) & 0xFFFF00FFu) | 0xFF00u) & 0xFFFFFF00u) | 0xFFu) & 0xFFFFFFu) | 0xFF000000u;
        exe::Camera_SetClearColorWord(exe::function_B4CBB0(self->postEffect_210), value10);
        const s32 primarySurface = exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->renderTextureSurfaceOwner_23C);
        exe::PostEffect_SetColor0Surface(self->postEffect_210, primarySurface);
        exe::PostEffect_DrawFullscreenPrimitive(self->postEffect_210, 0);
        const s32 primarySurface2 = exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->renderTextureSurfaceOwner_238);
        exe::PostEffect_SetColor0Surface(self->postEffect_210, primarySurface2);
        exe::PostEffect_DrawFullscreenPrimitive(self->postEffect_210, 0);
        self->field_24C = 0;
    }
    auto* renderTextureSurfaceOwner_238 = self->renderTextureSurfaceOwner_238.get();
    self->renderTextureSurfaceOwner_238.address = self->renderTextureSurfaceOwner_23C.address;
    self->renderTextureSurfaceOwner_23C.address = addressOf(renderTextureSurfaceOwner_238);
    const s32 primarySurface3 = exe::RenderTextureSurfaceOwner_GetPrimarySurface(renderTextureSurfaceOwner_238);
    exe::PostEffect_SetColor0Surface(self->postEffect_224, primarySurface3);
    auto* texture7 = exe::ShadowTextureHolder_GetTexture(self->renderTextureSurfaceOwner_238);
    exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->postEffect_224), 0, texture7);
    auto* texture8 = exe::ShadowTextureHolder_GetTexture(self->shadowTextureHolder_228);
    exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->postEffect_224), 1, texture8);
    exe::PostEffect_DrawFullscreenPrimitive(self->postEffect_224, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::measure), "auto_render", "LuminanceOwner_MeasureAndAdapt", GAME_MEMBER(LuminanceOwner_MeasureAndAdapt)},
};
extern "C" const x32::Fn k3a_00B50050 = GAME_MEMBER(LuminanceOwner_MeasureAndAdapt); extern "C" void k3_00B50050(x32::Cpu& c) { k3a_00B50050(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
