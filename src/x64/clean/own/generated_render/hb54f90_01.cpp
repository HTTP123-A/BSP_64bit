// by hand: fix_network, 15.12.2026; the judge: weak
#include "hb54f90_calls.h"

namespace game::hb54f90 {
namespace {
// B54F90
// to polish: 3 places without a name
void BloomOwner_Initialize_D62150(BloomOwner* self, ShadowTextureHolder* shadowTextureHolder, s32 arg2, s32 arg3, s32 arg4, float x5) {
    self->field_438 = x5;
    self->field_10 = callVirtual<s32>(exe::ShadowTextureHolder_GetTexture(shadowTextureHolder), 15);
    const s32 result = callVirtual<s32>(exe::ShadowTextureHolder_GetTexture(shadowTextureHolder), 16);
    auto* object = &self->field_18;
    self->field_14 = result;
    auto* object2 = object;
    s32 value = 3;
    for (;;) {
        auto* allocate2 = as<RenderTextureSurfaceOwner>(allocate(24u));
        ShadowTextureHolder* result2{};
        if (!allocate2) {
            result2 = nullptr;
        }
        else {
            result2 = exe::RenderTextureSurfaceOwner_Construct_D61EB8(allocate2, arg2, arg3, arg4, 0, 0, 0);
        }
        object2->shadowTextureHolder_0.address = addressOf(result2);
        object2 = advance(object2, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* texture = exe::ShadowTextureHolder_GetTexture(object->shadowTextureHolder_0);
    const s32 result3 = callVirtual<s32>(exe::ShadowTextureHolder_GetTexture(object->shadowTextureHolder_0), 15);
    float x = float(result3);
    if (result3 < 0) x += 4.2949673e+09f;
    const float x2 = 0.5f / x;
    const s32 result4 = callVirtual<s32>(texture, 16);
    float x3 = float(result4);
    if (result4 < 0) x3 += 4.2949673e+09f;
    self->field_428.field_0 = x2;
    self->field_428.field_4 = 0.5f / x3;
    float x4 = float(self->field_10);
    if (self->field_10 < 0) x4 += 4.2949673e+09f;
    const float x6 = 0.5f / x4;
    float x7 = float(self->field_14);
    if (self->field_14 < 0) x7 += 4.2949673e+09f;
    auto* object3 = &self->field_430;
    object3->field_0 = x6;
    object3->field_4 = 0.5f / x7;
    auto* allocate3 = as<PostEffect20h>(allocate(32u));
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    RenderChild* construct{};
    u32 value3{};
    if (!allocate3) {
        value3 = 0u;
        construct = nullptr;
    }
    else {
        string.construct(pointer<char>(kText_blur5x5_mshd));
        construct = exe::PostEffect20h_Construct(allocate3, &string, 3, 0);
        value3 = 1u;
    }
    self->renderChild_24.address = addressOf(construct);
    if (value3 & 1) {
        auto* characters = string.characters.get();
        value3 &= 0xFEu;
        if (characters) {
            const s32 value4 = string.length + 1;
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters), characters, value4, 1);
        }
    }
    string.construct(pointer<char>(kText_cSampleOffsets));
    exe::Material_RegisterFloat4ArrayParameter(exe::RenderChild_GetMaterial14(self->renderChild_24), &string, &self->field_228, 16);
    string.destroy();
    string.construct(pointer<char>(kText_cSampleWeights));
    exe::Material_RegisterFloat4ArrayParameter(exe::RenderChild_GetMaterial14(self->renderChild_24), &string, &self->field_328, 16);
    string.destroy();
    string.construct(pointer<char>(kText_cTextureOffset));
    exe::Material_RegisterFloat4ArrayParameter(exe::RenderChild_GetMaterial14(self->renderChild_24), &string, object3, 1);
    string.destroy();
    auto* texture2 = exe::ShadowTextureHolder_GetTexture(shadowTextureHolder);
    exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_24), 0, texture2);
    auto* allocate4 = as<PostEffect20h>(allocate(32u));
    RenderChild* construct2{};
    if (!allocate4) {
        construct2 = nullptr;
    }
    else {
        string.construct(pointer<char>(kText_bloom_mshd));
        value3 = u8(value3 | 2);
        construct2 = exe::PostEffect20h_Construct(allocate4, &string, 3, 0);
    }
    self->renderChild_8.address = addressOf(construct2);
    if (value3 & 2) string.destroy();
    string.construct(pointer<char>(kText_cSampleOffsets));
    exe::Material_RegisterFloat4ArrayParameter(exe::RenderChild_GetMaterial14(self->renderChild_8), &string, &self->field_28, 16);
    string.destroy();
    string.construct(pointer<char>(kText_cSampleWeights));
    exe::Material_RegisterFloat4ArrayParameter(exe::RenderChild_GetMaterial14(self->renderChild_8), &string, &self->field_128, 16);
    string.destroy();
    advance(&string, 8)->construct(pointer<char>(kText_cTextureOffset));
    exe::Material_RegisterFloat4ArrayParameter(exe::RenderChild_GetMaterial14(self->renderChild_8), advance(&string, 8), &self->field_428, 1);
    advance(&string, 8)->destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_BloomOwner_Initialize_D62150), "auto_render", "BloomOwner_Initialize_D62150", GAME_MEMBER(BloomOwner_Initialize_D62150)},
};
const bool installed = install(rows);
}  // namespace
}
