// xrender4d2660e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrender4d2660e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrender4d2660e {
namespace {
// 4D2660
void RenderAliasList_AppendCopiedString(RenderAliasList* self, s32 arg1) {
    auto* child_4 = self->field_4.get();
    auto* allocateCopy = exe::NativeRenderResourceAliasNode_AllocateCopy(child_4, child_4->field_4, arg1);
    exe::NativeAliasList_GrowCount(self, 1);
    child_4->field_4.address = addressOf(allocateCopy);
    (*allocateCopy->field_4.get()).address = addressOf(allocateCopy);
}

// 4EA870
// to polish: long
void SceneRecord_ReadSunLightProperties(SceneRecord* self, Object_5* object) {
    auto* find = exe::ScenePropertyBag_Find(self, kText_WaterTracerColor);
    if (find) {
        const s32 value_C = find->field_C;
        auto* find2 = exe::ScenePropertyBag_Find(value_C, s32(game::exe::var::rdata::rdata_CE60EC));
        const float x = find2->type != 0 ? floatOf(find2->field_C) : float(find2->field_C);
        auto* color = as<Color>(advance(object, 3140));
        color->field_0 = x;
        auto* find3 = exe::ScenePropertyBag_Find(value_C, s32(game::exe::var::rdata::rdata_CE60E8));
        const float x2 = find3->type != 0 ? floatOf(find3->field_C) : float(find3->field_C);
        object->field_C48 = x2;
        auto* find4 = exe::ScenePropertyBag_Find(value_C, s32(game::exe::var::rdata::rdata_CE60E4));
        const float x3 = find4->type != 0 ? floatOf(find4->field_C) : float(find4->field_C);
        object->field_C4C = x3;
        auto* find5 = exe::ScenePropertyBag_Find(value_C, s32(game::exe::var::rdata::rdata_CE608C));
        const float x4 = find5->type != 0 ? floatOf(find5->field_C) : float(find5->field_C);
        object->field_C50 = x4;
        if (g_F88A0C != 0) exe::Color_LinearizeRgbGamma22(color);
    }
    auto* find6 = exe::ScenePropertyBag_Find(self, kText_ParticleMultiplier);
    const float x5 = find6->type != 0 ? floatOf(find6->field_C) : float(find6->field_C);
    object->field_1054 = x5;
    auto* find7 = exe::ScenePropertyBag_Find(self, kText_BushShadowAllowed);
    object->field_A90 = part<u8>(find7->field_C, 0);
    auto* find8 = exe::ScenePropertyBag_Find(self, kText_AmbientLumScale);
    const float x6 = find8->type != 0 ? floatOf(find8->field_C) : float(find8->field_C);
    auto* find9 = exe::ScenePropertyBag_Find(self, kText_AmbientLumOffset);
    const float x7 = find9->type != 0 ? floatOf(find9->field_C) : float(find9->field_C);
    auto* find10 = exe::ScenePropertyBag_Find(self, kText_BushDiffuseFactor);
    const float x8 = find10->type != 0 ? floatOf(find10->field_C) : float(find10->field_C);
    String string2{};
    exe::NativeString_Assign(&string2, exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(self, kText_BushTextureName)));
    auto* find11 = exe::ScenePropertyBag_Find(self, kText_BushNormalAllowed);
    s32 value_C2 = part<u8>(find11->field_C, 0);
    exe::FoliageSystem_SetBushDiffuseFactor(g_F8C210, x8);
    String string{};
    string.length = 0;
    string.characters.address = 0;
    SceneFile* length2 = pointer<SceneFile>(string2.length);
    if (&string != &string2) {
        exe::NativeString_Resize(&string, length2, 1);
        if (length2) std::memcpy(string.characters.get(), string2.characters.get(), u32(string.length));
    }
    exe::FoliageSystem_SetBushTextureName(g_F8C210, string.length, string.characters);
    exe::FoliageSystem_SetBushNormalAllowed(g_F8C210, value_C2);
    auto* result2 = exe::ScenePropertyBag_FindByCString_B(self, kText_Ambient);
    const s32 value_C3 = result2->field_C;
    auto* find12 = exe::ScenePropertyBag_Find(value_C3, s32(game::exe::var::rdata::rdata_CE60EC));
    const float x9 = find12->type != 0 ? floatOf(find12->field_C) : float(find12->field_C);
    auto* color2 = &object->field_F48;
    color2->field_0 = x9;
    auto* find13 = exe::ScenePropertyBag_Find(value_C3, s32(game::exe::var::rdata::rdata_CE60E8));
    const float x10 = find13->type != 0 ? floatOf(find13->field_C) : float(find13->field_C);
    object->field_F48.field_4 = x10;
    auto* find14 = exe::ScenePropertyBag_Find(value_C3, s32(game::exe::var::rdata::rdata_CE60E4));
    const float x11 = find14->type != 0 ? floatOf(find14->field_C) : float(find14->field_C);
    object->field_F48.field_8 = x11;
    auto* find15 = exe::ScenePropertyBag_Find(value_C3, s32(game::exe::var::rdata::rdata_CE9304));
    const float x12 = find15->type != 0 ? floatOf(find15->field_C) : float(find15->field_C);
    object->field_F48.field_C = x12 * x6 + x7;
    if (g_F88A0C != 0) exe::Color_LinearizeRgbGamma22(color2);
    auto* result3 = exe::ScenePropertyBag_FindByCString_B(self, kText_UWAmbient);
    const s32 value_C4 = result3->field_C;
    auto* find16 = exe::ScenePropertyBag_Find(value_C4, s32(game::exe::var::rdata::rdata_CE60EC));
    const float x13 = find16->type != 0 ? floatOf(find16->field_C) : float(find16->field_C);
    auto* color3 = &object->field_F58;
    color3->field_0 = x13;
    auto* find17 = exe::ScenePropertyBag_Find(value_C4, s32(game::exe::var::rdata::rdata_CE60E8));
    const float x14 = find17->type != 0 ? floatOf(find17->field_C) : float(find17->field_C);
    object->field_F58.field_4 = x14;
    auto* find18 = exe::ScenePropertyBag_Find(value_C4, s32(game::exe::var::rdata::rdata_CE60E4));
    const float x15 = find18->type != 0 ? floatOf(find18->field_C) : float(find18->field_C);
    object->field_F58.field_8 = x15;
    auto* find19 = exe::ScenePropertyBag_Find(value_C4, s32(game::exe::var::rdata::rdata_CE9304));
    const float x16 = find19->type != 0 ? floatOf(find19->field_C) : float(find19->field_C);
    color3->field_0 *= x16;
    color3->field_4 = x16 * color3->field_4;
    color3->field_8 = x16 * color3->field_8;
    color3->field_C = x16 * color3->field_C;
    object->field_F58.field_C = 1.0f;
    if (g_F88A0C != 0) exe::Color_LinearizeRgbGamma22(color3);
    auto* result4 = exe::ScenePropertyBag_FindByCString_B(self, kText_AmbientCube);
    auto* result5 = exe::ScenePropertyBag_FindByCString_B(result4->field_C, kText_HDR);
    const s32 value_C5 = result5->field_C;
    auto* result6 = exe::ScenePropertyBag_FindByCString_B(value_C5, kText_Left);
    Object_9 local{};
    local.items_0[0] = result6->field_C;
    auto* result7 = exe::ScenePropertyBag_FindByCString_B(value_C5, kText_Right);
    local.items_0[1] = result7->field_C;
    auto* result8 = exe::ScenePropertyBag_FindByCString_B(value_C5, kText_Top);
    local.items_0[2] = result8->field_C;
    auto* result9 = exe::ScenePropertyBag_FindByCString_B(value_C5, kText_Bottom);
    local.items_0[3] = result9->field_C;
    auto* result10 = exe::ScenePropertyBag_FindByCString_B(value_C5, kText_Front);
    local.items_0[4] = result10->field_C;
    auto* result11 = exe::ScenePropertyBag_FindByCString_B(value_C5, kText_Back);
    local.items_0[5] = result11->field_C;
    auto* object2 = &object->field_F70;
    s32 value = 0;
    do {
        const s32 value_0 = local.items_0[value];
        auto* find20 = exe::ScenePropertyBag_Find(value_0, s32(game::exe::var::rdata::rdata_CE60EC));
        const float x17 = find20->type != 0 ? floatOf(find20->field_C) : float(find20->field_C);
        at<float>(object2, -8) = x17;
        auto* find21 = exe::ScenePropertyBag_Find(value_0, s32(game::exe::var::rdata::rdata_CE60E8));
        const float x18 = find21->type != 0 ? floatOf(find21->field_C) : float(find21->field_C);
        at<float>(object2, -4) = x18;
        auto* find22 = exe::ScenePropertyBag_Find(value_0, s32(game::exe::var::rdata::rdata_CE60E4));
        const float x19 = find22->type != 0 ? floatOf(find22->field_C) : float(find22->field_C);
        at<float>(object2, 0) = x19;
        auto* find23 = exe::ScenePropertyBag_Find(value_0, s32(game::exe::var::rdata::rdata_CE9304));
        const float x20 = find23->type != 0 ? floatOf(find23->field_C) : float(find23->field_C);
        at<float>(object2, 4) = x20 * x6 + x7;
        if (g_F88A0C != 0) exe::Color_LinearizeRgbGamma22(advance(object2, -8));
        ++value;
        object2 = advance(object2, 16);
    } while (value < 6);
    auto* result12 = exe::ScenePropertyBag_FindByCString_B(self, kText_Diffuse);
    const s32 value_C6 = result12->field_C;
    auto* find24 = exe::ScenePropertyBag_Find(value_C6, s32(game::exe::var::rdata::rdata_CE60EC));
    const float x21 = find24->type != 0 ? floatOf(find24->field_C) : float(find24->field_C);
    auto* color4 = &object->field_FC8;
    color4->field_0 = x21;
    auto* find25 = exe::ScenePropertyBag_Find(value_C6, s32(game::exe::var::rdata::rdata_CE60E8));
    const float x22 = find25->type != 0 ? floatOf(find25->field_C) : float(find25->field_C);
    object->field_FC8.field_4 = x22;
    auto* find26 = exe::ScenePropertyBag_Find(value_C6, s32(game::exe::var::rdata::rdata_CE60E4));
    const float x23 = find26->type != 0 ? floatOf(find26->field_C) : float(find26->field_C);
    object->field_FC8.field_8 = x23;
    object->field_FC8.field_C = 1.0f;
    if (g_F88A0C != 0) exe::Color_LinearizeRgbGamma22(color4);
    object->field_FFC = 1.0f;
    if (exe::ScenePropertyBag_Find(value_C6, kText_Luminance) && g_F88A0C != 0) {
        auto* find27 = exe::ScenePropertyBag_Find(value_C6, kText_Luminance);
        const float x24 = find27->type != 0 ? floatOf(find27->field_C) : float(find27->field_C);
        object->field_FFC = x24;
    }
    auto* result13 = exe::ScenePropertyBag_FindByCString_B(self, kText_UWDiffuse);
    const s32 value_C7 = result13->field_C;
    auto* find28 = exe::ScenePropertyBag_Find(value_C7, s32(game::exe::var::rdata::rdata_CE60EC));
    const float x25 = find28->type != 0 ? floatOf(find28->field_C) : float(find28->field_C);
    auto* color5 = &object->field_FD8;
    color5->field_0 = x25;
    auto* find29 = exe::ScenePropertyBag_Find(value_C7, s32(game::exe::var::rdata::rdata_CE60E8));
    const float x26 = find29->type != 0 ? floatOf(find29->field_C) : float(find29->field_C);
    object->field_FD8.field_4 = x26;
    auto* find30 = exe::ScenePropertyBag_Find(value_C7, s32(game::exe::var::rdata::rdata_CE60E4));
    const float x27 = find30->type != 0 ? floatOf(find30->field_C) : float(find30->field_C);
    object->field_FD8.field_8 = x27;
    auto* find31 = exe::ScenePropertyBag_Find(value_C7, s32(game::exe::var::rdata::rdata_CE9304));
    const float x28 = find31->type != 0 ? floatOf(find31->field_C) : float(find31->field_C);
    color5->field_0 = x28 * color5->field_0;
    color5->field_4 = x28 * color5->field_4;
    color5->field_8 = x28 * color5->field_8;
    color5->field_C = x28 * color5->field_C;
    object->field_FD8.field_C = 1.0f;
    if (g_F88A0C != 0) exe::Color_LinearizeRgbGamma22(color5);
    auto* result = exe::ScenePropertyBag_FindByCString_A(self, kText_Specular);
    if (!result) {
        object->field_FE8.field_0 = 0.6f;
        object->field_FE8.field_4 = 0.6f;
        object->field_FE8.field_8 = 0.6f;
    }
    else {
        value_C2 = result->field_C;
        auto* find32 = exe::ScenePropertyBag_Find(value_C2, s32(game::exe::var::rdata::rdata_CE60EC));
        const float x29 = find32->type != 0 ? floatOf(find32->field_C) : float(find32->field_C);
        auto* color6 = &object->field_FE8;
        color6->field_0 = x29;
        auto* find33 = exe::ScenePropertyBag_Find(value_C2, s32(game::exe::var::rdata::rdata_CE60E8));
        const float x30 = find33->type != 0 ? floatOf(find33->field_C) : float(find33->field_C);
        object->field_FE8.field_4 = x30;
        auto* find34 = exe::ScenePropertyBag_Find(value_C2, s32(game::exe::var::rdata::rdata_CE60E4));
        const float x31 = find34->type != 0 ? floatOf(find34->field_C) : float(find34->field_C);
        object->field_FE8.field_8 = x31;
        if (g_F88A0C != 0) exe::Color_LinearizeRgbGamma22(color6);
    }
    object->field_FE8.field_C = 1.0f;
    object->field_1000 = 1.0f;
    if (exe::ScenePropertyBag_Find(value_C2, kText_Luminance) && g_F88A0C != 0) {
        auto* find35 = exe::ScenePropertyBag_Find(value_C2, kText_Luminance);
        const float x33 = find35->type != 0 ? floatOf(find35->field_C) : float(find35->field_C);
        object->field_1000 = x33;
    }
    auto* find36 = exe::ScenePropertyBag_Find(self, kText_Angles);
    const s32 value_C8 = find36->field_C;
    auto* find37 = exe::ScenePropertyBag_Find(value_C8, kText_HorizontalAngle);
    const float x34 = find37->type != 0 ? floatOf(find37->field_C) : float(find37->field_C);
    object->field_1004 = x34 * 3.1415927f / 1.8e+02f;
    auto* find38 = exe::ScenePropertyBag_Find(value_C8, kText_VerticalAngle);
    const float x35 = find38->type != 0 ? floatOf(find38->field_C) : float(find38->field_C);
    auto* characters = string2.characters.get();
    const float x36 = x35 * 3.1415927f / 1.8e+02f;
    object->field_1008 = x36;
    object->field_100C = object->field_1004;
    object->field_1010 = x36;
    if (characters) {
        Object_12* object3 = pointer<Object_12>(string2.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object3, 1);
    }
}

// 4EB180
void SceneRecord_ReadAnimatedTextureFrames(SceneRecord* self, Object_17* object) {
    auto* find = exe::ScenePropertyBag_Find(self, kText_NumParticles);
    object->field_C18->field_0 = find->field_C;
    auto* find2 = exe::ScenePropertyBag_Find(self, kText_Speed);
    const float x = find2->type != 0 ? floatOf(find2->field_C) : float(find2->field_C);
    object->field_C18->field_4 = x;
    const s32 stringValue = exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(self, kText_TextureFile));
    auto* string = &object->field_C18->field_8;
    SceneFile* sceneFile{};
    if (stringValue == 0) {
        sceneFile = nullptr;
    }
    else {
        sceneFile = pointer<SceneFile>(s32(std::strlen(as<char>(pointer<void>(stringValue)))));
    }
    exe::NativeString_Resize(string, sceneFile, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(stringValue), u32(string->length));
    auto* result = exe::ScenePropertyBag_FindByCString_B(self, kText_Color);
    const s32 value_C = result->field_C;
    auto* find3 = exe::ScenePropertyBag_Find(value_C, s32(game::exe::var::rdata::rdata_CE60EC));
    const float x2 = find3->type != 0 ? floatOf(find3->field_C) : float(find3->field_C);
    object->field_C18->field_10.field_0 = x2;
    auto* find4 = exe::ScenePropertyBag_Find(value_C, s32(game::exe::var::rdata::rdata_CE60E8));
    const float x3 = find4->type != 0 ? floatOf(find4->field_C) : float(find4->field_C);
    object->field_C18->field_10.field_4 = x3;
    auto* find5 = exe::ScenePropertyBag_Find(value_C, s32(game::exe::var::rdata::rdata_CE60E4));
    const float x4 = find5->type != 0 ? floatOf(find5->field_C) : float(find5->field_C);
    object->field_C18->field_10.field_8 = x4;
    auto* find6 = exe::ScenePropertyBag_Find(value_C, s32(game::exe::var::rdata::rdata_CE608C));
    const float x5 = find6->type != 0 ? floatOf(find6->field_C) : float(find6->field_C);
    object->field_C18->field_10.field_C = x5;
    if (g_F88A0C != 0) exe::Color_LinearizeRgbGamma22(&object->field_C18->field_10);
    auto* find7 = exe::ScenePropertyBag_Find(self, kText_Tex00);
    const float x6 = find7->type != 0 ? floatOf(find7->field_C) : float(find7->field_C);
    object->field_C18->field_20 = x6;
    auto* find8 = exe::ScenePropertyBag_Find(self, kText_Tex01);
    const float x7 = find8->type != 0 ? floatOf(find8->field_C) : float(find8->field_C);
    object->field_C18->field_24 = x7;
    auto* find9 = exe::ScenePropertyBag_Find(self, kText_Tex02);
    const float x8 = find9->type != 0 ? floatOf(find9->field_C) : float(find9->field_C);
    object->field_C18->field_28 = x8;
    auto* find10 = exe::ScenePropertyBag_Find(self, kText_Tex03);
    const float x9 = find10->type != 0 ? floatOf(find10->field_C) : float(find10->field_C);
    object->field_C18->field_2C = x9;
    auto* find11 = exe::ScenePropertyBag_Find(self, kText_Tex04);
    const float x10 = find11->type != 0 ? floatOf(find11->field_C) : float(find11->field_C);
    object->field_C18->field_30 = x10 * 0.5f;
    auto* find12 = exe::ScenePropertyBag_Find(self, kText_Tex05);
    const float x11 = find12->type != 0 ? floatOf(find12->field_C) : float(find12->field_C);
    object->field_C18->field_34 = x11;
    auto* find13 = exe::ScenePropertyBag_Find(self, kText_Tex06);
    const float x12 = find13->type != 0 ? floatOf(find13->field_C) : float(find13->field_C);
    object->field_C18->field_38 = x12;
    auto* find14 = exe::ScenePropertyBag_Find(self, kText_Tex07);
    const float x13 = find14->type != 0 ? floatOf(find14->field_C) : float(find14->field_C);
    object->field_C18->field_3C = x13;
    auto* find15 = exe::ScenePropertyBag_Find(self, kText_Tex08);
    const float x14 = find15->type != 0 ? floatOf(find15->field_C) : float(find15->field_C);
    object->field_C18->field_40 = x14;
    auto* find16 = exe::ScenePropertyBag_Find(self, kText_Tex09);
    const float x15 = find16->type != 0 ? floatOf(find16->field_C) : float(find16->field_C);
    object->field_C18->field_44 = x15;
    auto* find17 = exe::ScenePropertyBag_Find(self, kText_Tex10);
    const float x16 = find17->type != 0 ? floatOf(find17->field_C) : float(find17->field_C);
    object->field_C18->field_48 = x16;
    auto* find18 = exe::ScenePropertyBag_Find(self, kText_Tex11);
    const float x17 = find18->type != 0 ? floatOf(find18->field_C) : float(find18->field_C);
    object->field_C18->field_4C = x17;
    auto* find19 = exe::ScenePropertyBag_Find(self, kText_Tex12);
    const float x18 = find19->type != 0 ? floatOf(find19->field_C) : float(find19->field_C);
    object->field_C18->field_50 = x18;
    auto* find20 = exe::ScenePropertyBag_Find(self, kText_Tex13);
    const float x19 = find20->type != 0 ? floatOf(find20->field_C) : float(find20->field_C);
    object->field_C18->field_54 = x19;
    auto* find21 = exe::ScenePropertyBag_Find(self, kText_Tex14);
    const float x20 = find21->type != 0 ? floatOf(find21->field_C) : float(find21->field_C);
    object->field_C18->field_58 = x20;
    auto* find22 = exe::ScenePropertyBag_Find(self, kText_Tex15);
    if (find22->type != 0) {
        object->field_C18->field_5C = floatOf(find22->field_C);
        return;
    }
    object->field_C18->field_5C = float(find22->field_C);
}

// 4ED910
void SceneFile_ApplyTerrainTextureHeader(SceneFile* self) {
    String string4{};
    string4.length = addressOf(self);
    String string{};
    string.construct(pointer<char>(kText_ReflectionCubeMap));
    exe::WorldParameterTable_SetString(g_F8D434, &string, &self->field_B98);
    string.destroy();
    string.construct(pointer<char>(kText_CloudShadowMap));
    exe::WorldParameterTable_SetString(g_F8D434, &string, &self->field_BA8);
    string.destroy();
    string.construct(pointer<char>(kText_DiffAtlas_A));
    void* p = &self->field_BC4;
    exe::WorldParameterTable_SetString(g_F8D434, &string, p);
    string.destroy();
    string.construct(pointer<char>(kText_DiffAtlas_B));
    exe::WorldParameterTable_SetString(g_F8D434, &string, p);
    string.destroy();
    string.construct(pointer<char>(kText_NormAtlas));
    exe::WorldParameterTable_SetString(g_F8D434, &string, &self->field_BCC);
    string.destroy();
    string.construct(pointer<char>(kText_MaskTexture));
    exe::WorldParameterTable_SetString(g_F8D434, &string, &self->field_BD4);
    string.destroy();
    string.construct(pointer<char>(kText_NoiseTexture));
    exe::WorldParameterTable_SetString(g_F8D434, &string, &self->field_BDC);
    string.destroy();
    string.construct(pointer<char>(kText_TerrainLUT));
    exe::WorldParameterTable_SetString(g_F8D434, &string, game::exe::var::data::data_E18990);
    string.destroy();
    string.construct(pointer<char>(kText_StaticShadowTexture));
    exe::WorldParameterTable_SetString(g_F8D434, &string, &self->field_BE4);
    string.destroy();
    callVirtual(g_F8D394.get(), 72);
    auto* object = &self->field_D5C;
    s32 value = 0;
    do {
        if (!object->field_0) {
            auto* p2 = &object->field_4;
            if (object->field_4 != 0) {
                auto* acquireByName = exe::SoundSampleCache_AcquireByName(g_F8BBE8, &string, p2);
                auto* acquireByName2 = (*acquireByName).get();
                auto* child_0 = object->field_0.get();
                if (child_0 != acquireByName2) {
                    object->field_0.address = addressOf(acquireByName2);
                    hold(acquireByName2);
                    if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
                }
                SceneFile* length2 = pointer<SceneFile>(string.length);
                if (length2) {
                    letGo(length2);
                    string.length = 0;
                }
                exe::SoundSystem_SetRetainedChannel(g_F8BBD8, object, value);
                self = pointer<SceneFile>(string4.length);
            }
        }
        ++value;
        object = advance(object, 20);
    } while (value < 3);
    exe::VFS_ClearAliases(g_109CEEC);
    string4.length = 0;
    string4.characters.address = 0;
    exe::NativeString_Resize(&string4, 0, 1);
    auto* characters = string4.characters.get();
    SceneFile* length3 = pointer<SceneFile>(string4.length);
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), addressOf(as<Object_12>(length3->items_1)));
    auto* object2 = &self->field_918;
    s32 stricmp{};
    if (object2->field_0 == 0) {
        stricmp = length3 ? -1 : 0;
    }
    else if (!length3) {
        stricmp = 1;
    }
    else {
        stricmp = exe::stricmp(object2->field_4, characters);
    }
    const bool yes = stricmp != 0;
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, as<Object_12>(length3->items_1), 1);
    }
    if (yes) {
        struct { LuaStateOwner part; u8 rest[1224]; } luaStateOwner_{};
        LuaStateOwner& luaStateOwner = luaStateOwner_.part;
        exe::LuaStateOwner_Construct(&luaStateOwner);
        exe::LuaStateOwner_Open(&luaStateOwner, 1);
        exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, object2, 0);
        char local2[20]{};
        char local4[17]{};
        exe::LuaObject_Destruct(local4, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, local4), local2, kText_Files));
        char local[20]{};
        const bool isNil = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(local2, local, 1));
        auto* destruct = exe::LuaObject_Destruct(local, isNil);
        String string2{};
        String string3{};
        char local3[20]{};
        char local5[20]{};
        if (!isNil) {
            s32 value2 = 1;
            bool isNil2{};
            do {
                exe::LuaObject_GetByIndex(local2, local3, value2);
                const s32 string5 = exe::LuaObject_GetString(exe::LuaObject_GetByName(local3, local, kText_name));
                string3.construct(pointer<char>(string5));
                auto* characters2 = string3.characters.get();
                exe::LuaObject_Destruct(local, characters2);
                const s32 string6 = exe::LuaObject_GetString(exe::LuaObject_GetByName(local3, local5, kText_newname));
                string2.construct(pointer<char>(string6));
                auto* characters3 = string2.characters.get();
                exe::LuaObject_Destruct(local5, characters3);
                auto* addAlias = exe::VFS_AddAlias(g_109CEEC, &string3, &string2);
                string2.destroy();
                string3.destroy();
                exe::LuaObject_Destruct(local3, addAlias);
                ++value2;
                isNil2 = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(local2, local, value2));
                destruct = exe::LuaObject_Destruct(local, isNil2);
            } while (!isNil2);
        }
        exe::LuaObject_Destruct(local2, destruct);
        exe::LuaStateOwner_Close(&luaStateOwner);
    }
    exe::FoliageSystem_RefreshBushTextures(g_F8C210);
}

// 4EE450
void SceneRecord_ReadSkyAndLights(SceneRecord* self, Object_5* record) {
    exe::SceneRecord_LoadCloudAreas(self, record);
    auto* find = exe::ScenePropertyBag_Find(self, kText_Lights);
    if (find && find->type == 6) {
        exe::SceneRecord_ReadSunLightProperties(find->field_C, record, self);
    }
    else {
        struct { LightingConfiguration part; u8 rest[192]; } lightingConfiguration_{};
        LightingConfiguration& lightingConfiguration = lightingConfiguration_.part;
        exe::LightingConfiguration_ConstructDefault(&lightingConfiguration);
        std::memcpy(&record->field_F48, &lightingConfiguration, 196u);
    }
    auto* result = exe::ScenePropertyBag_FindByCString_A(self, kText_Skybox);
    if (result && result->type == 2) exe::NativeString_AssignCString(&record->field_C54, exe::SceneProperty_GetStringValue(result));
    String string{};
    String string2{};
    if (g_F88A0C != 0) {
        auto* assign = exe::NativeString_Assign(&string2, kText_HDR_);
        auto* string8 = &record->field_C54;
        auto* concat = exe::NativeString_Concat(assign, &string, string8);
        string8->assign(*concat);
        string.destroy();
        string2.destroy();
    }
    auto* find2 = exe::ScenePropertyBag_Find(self, kText_SkyboxRotate);
    if (find2 && find2->type == 1) record->field_C5C = floatOf(find2->field_C);
    auto* find3 = exe::ScenePropertyBag_Find(self, kText_SkyboxLuminance);
    if (find3 && find3->type == 1) record->field_C60 = floatOf(find3->field_C);
    String string3{};
    String string4{};
    String string5{};
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_ReflCubemap)) {
        String string6{};
        exe::NativeString_Assign(&string6, exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(self, kText_ReflCubemap)));
        auto* string9 = &record->field_B98;
        SceneFile* length2 = pointer<SceneFile>(string6.length);
        if (string9 != &string6) {
            exe::NativeString_Resize(string9, length2, 1);
            if (length2) std::memcpy(string9->characters.get(), string6.characters.get(), u32(string9->length));
        }
        exe::NativeString_Assign(&string, kText_dds);
        exe::NativeString_Assign(&string2, kText_ocean);
        auto* concat2 = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Substring(&string6, &string4, 0, advance(length2, -4)), &string3, &string2), &string5, &string);
        auto* string10 = &record->field_BA0;
        string10->assign(*concat2);
        string5.destroy();
        string3.destroy();
        string4.destroy();
        string2.destroy();
        string.destroy();
        auto* characters = string6.characters.get();
        if (characters) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, as<Object_12>(length2->items_1), 1);
        }
    }
    if (g_F88A0C != 0) {
        auto* assign2 = exe::NativeString_Assign(&string3, kText_HDR_);
        auto* string11 = &record->field_B98;
        auto* concat3 = exe::NativeString_Concat(assign2, &string4, string11);
        string11->assign(*concat3);
        string4.destroy();
        string3.destroy();
        String string7{};
        auto* assign3 = exe::NativeString_Assign(&string7, kText_HDR_);
        auto* string12 = &record->field_BA0;
        auto* concat4 = exe::NativeString_Concat(assign3, &string5, string12);
        string12->assign(*concat4);
        string5.destroy();
        string7.destroy();
    }
    auto* find4 = exe::ScenePropertyBag_Find(self, kText_Sun);
    if (find4 && find4->type == 2) exe::NativeString_AssignCString(&record->field_1044, exe::SceneProperty_GetStringValue(find4));
    auto* find5 = exe::ScenePropertyBag_Find(self, kText_ThunderStorm);
    if (find5 && find5->type == 2) exe::NativeString_AssignCString(&record->field_104C, exe::SceneProperty_GetStringValue(find5));
}

// 535430
void InterfaceView_DrawTargetOrtho(InterfaceView* self, s32 extra) {
    if (self->field_4 == 0) return;
    auto* child_138 = self->field_138.get();
    auto* entityPose_14 = child_138->entityPose_14.get();
    if (entityPose_14->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_14, child_138);
    auto* object = &entityPose_14->world;
    self->field_17C = object->field_30;
    if (entityPose_14->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_14, object);
    auto* child_178 = self->field_178.get();
    const float x_38 = object->field_38;
    struct { Object_24 part; u8 rest[60]; } local_{};
    Object_24& local = local_.part;
    local.field_0 = self->field_17C;
    self->field_180 = x_38;
    local.field_4 = self->field_18C;
    local.field_8 = x_38;
    callVirtual(child_178, 12, {&local});
    auto* child_174 = self->field_174.get();
    local.field_0 = self->field_17C;
    local.field_4 = self->field_188;
    local.field_8 = self->field_180;
    auto* result = callVirtual<Object_26*>(child_174, 12, {&local});
    if (entityPose_14->worldValid == 0) result = exe::EntityPose_RefreshWorld(entityPose_14, result);
    if (entityPose_14->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_14, result);
    const s32 value_20 = object->field_20;
    const s32 value_24 = object->field_24;
    const s32 value_28 = object->field_28;
    const float x_30 = object->field_30;
    local.field_0 = x_30;
    local.field_4 = 0.0f;
    const float x_382 = object->field_38;
    local.field_C.x = x_30;
    local.field_8 = x_382;
    local.field_C.y = 1e+04f;
    local.field_C.z = x_382;
    const s32 buildLookAt = exe::Matrix_BuildLookAt(&local.field_18, &local.field_C, &local, value_20, value_24, value_28);
    exe::Camera_SetViewMatrix(self->camera_10, buildLookAt);
    const float x_34 = self->field_34;
    const float x_302 = self->field_30;
    exe::Camera_SetGuiOrthoProjection(self->camera_10, 0.5f * -x_302, x_302 * 0.5f, -x_34 * 0.5f, x_34 * 0.5f, 1.0f, s32(floatBits(1.5e+04f)));
    exe::Simple3dScene_SubmitRender(&self->field_8, extra);
}

// 59D7B0
void InterfaceView_DrawGroundOrtho(InterfaceView* self, s32 extra) {
    const float x_54C = self->field_54C;
    Object_24 local{};
    local.field_0 = x_54C;
    local.field_4 = 0.0f;
    const float x_550 = self->field_550;
    Vec3 place{};
    place.x = x_54C;
    local.field_8 = x_550;
    place.y = 1e+04f;
    place.z = x_550;
    struct { Matrix part; u8 rest[60]; } matrix_{};
    Matrix& matrix = matrix_.part;
    const s32 buildLookAt = exe::Matrix_BuildLookAt(&matrix, &place, &local, 0, 0, 1.0f);
    exe::Camera_SetViewMatrix(self->camera_10, buildLookAt);
    const float x_34 = self->field_34;
    const float x_30 = self->field_30;
    exe::Camera_SetGuiOrthoProjection(self->camera_10, 0.5f * -x_30, x_30 * 0.5f, -x_34 * 0.5f, x_34 * 0.5f, 1.0f, s32(floatBits(1.5e+04f)));
    const float x_302 = self->field_30;
    place.y = 4.5e+03f;
    const float x = x_302 * 0.5f * 2.0f;
    const float x_54C2 = self->field_54C;
    place.x = x_54C2 + x;
    const float x2 = 2.0f * 0.5f * self->field_34;
    const float x_5502 = self->field_550;
    auto* camera_10 = self->camera_10.get();
    auto* light_18 = self->light_18.get();
    place.z = x_5502 + x2;
    local.field_4 = 0.0f;
    local.field_0 = x_54C2 - x;
    local.field_8 = x_5502 - x2;
    exe::DirectionalShadowOwner_RenderGroundOrthoView(exe::Light_GetShadowMapOwner(light_18), extra, camera_10, &local, &place);
    exe::Simple3dScene_SubmitRender(&self->field_8, extra);
}

// 5D36B0
void PromptResult_Surrender(PromptResult* self) {
    if (self == pointer<PromptResult>(0x1)) {
        auto* game2 = g_E188A8.get();
        exe::Session_RequestPlayerSurrender(advance(game2, 7920), game2->localSlot, self);
        exe::Game_TogglePauseMenu(g_E188A8);
    }
}

// 68A0D0
void Game_SubmitMainSceneRender() {
    auto* game2 = g_E188A8.get();
    exe::Environment_ApplyToCamera(game2->sea, game2->camera, g_F876A4);
    auto* game3 = g_E188A8.get();
    exe::SceneRenderer_SubmitSceneRender(g_F8D39C, game3->effects, game3->camera);
    auto* game4 = g_E188A8.get();
    auto* child_0 = game4->field_716C.field_4->field_0.get();
    auto* object = &game4->field_716C;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (child_0 == child_4) return;
        callVirtual(child_0->field_8.get(), 1);
        child_0 = child_0->field_0.get();
    }
}

// 6F0800
bool fog_chunk_all_slots_free(BSP* self) {
    return self->field_32C == 2;
}

// 708120
// to polish: 25 places without a name, long
void FishSchoolModel_Render(FishSchoolModel* self, Object_39* object, s32 arg2, u32, s32 arg4) {
    auto* transform_8 = object->transform_8.get();
    if (transform_8->field_198 != 0) {
        exe::FishSchoolModel_UpdateCameraFade(self->fishSchoolModel_184, g_E188A8->frameSeconds);
        if (self->field_AC != 0.0f) {
            auto* vertexStream = exe::Geometry_GetVertexStream(exe::GeneratedModel_GetGeometry(self, 0), 0);
            callVirtual(vertexStream, 4, {0, 0, 0});
            auto* fishSchoolModel_184 = self->fishSchoolModel_184.get();
            s32 value_4 = fishSchoolModel_184->field_4;
            auto* child_64 = fishSchoolModel_184->field_64.get();
            const float x_2C = fishSchoolModel_184->field_2C;
            const float x_34 = fishSchoolModel_184->field_34;
            Vector3f vector3f{};
            Vector3f vector3f2{};
            Vector3f vector3f3{};
            Vector3f vector3f4{};
            if (value_4 > 0) {
                vector3f3.field_0 = 0.0f;
                vector3f3.field_4 = 1.0f;
                vector3f3.field_8 = 0.0f;
                s32 value = 0;
                s32 value2 = value_4;
                for (;;) {
                    vector3f2.field_0 = child_64->field_18 * x_2C;
                    vector3f2.field_4 = child_64->field_1C * x_2C;
                    vector3f2.field_8 = x_2C * child_64->field_20.field_0;
                    exe::Vector3f_Cross(&vector3f4, &vector3f3, &vector3f2);
                    exe::Vector3f_Cross(&vector3f, &vector3f2, &vector3f4);
                    exe::Geometry_NormalizeVectorWithFloor(&vector3f);
                    const s32 value3 = vertexStream->field_C * value;
                    vector3f.field_0 *= x_34;
                    const s32 value4 = value3 + vertexStream->field_10;
                    vector3f.field_4 *= x_34;
                    const s32 value5 = value + 1;
                    Vec3* p = pointer<Vec3>(value4 + vertexStream->field_8);
                    vector3f.field_8 = x_34 * vector3f.field_8;
                    p->x = child_64->field_0;
                    p->y = child_64->field_4;
                    p->z = child_64->field_8;
                    const s32 value6 = vertexStream->field_C * value5;
                    const float x_0 = vector3f2.field_0;
                    vector3f2.field_C = child_64->field_0 + x_0;
                    const float x_4 = vector3f2.field_4;
                    Vec3* p2 = pointer<Vec3>(value6 + vertexStream->field_10 + vertexStream->field_8);
                    vector3f2.field_10 = child_64->field_4 + x_4;
                    const s32 value7 = value5 + 1;
                    const float x_8 = vector3f2.field_8;
                    vector3f2.field_14 = child_64->field_8 + x_8;
                    p2->x = vector3f2.field_C;
                    p2->y = vector3f2.field_10;
                    p2->z = vector3f2.field_14;
                    vector3f2.field_18 = x_0 + child_64->field_0;
                    vector3f2.field_1C = x_4 + child_64->field_4;
                    vector3f2.field_20 = x_8 + child_64->field_8;
                    const float x_02 = vector3f.field_0;
                    const s32 value8 = vertexStream->field_C * value7;
                    vector3f2.field_24 = vector3f2.field_18 + x_02;
                    const float x_42 = vector3f.field_4;
                    const s32 value9 = value7 + 1;
                    Vec3* p3 = pointer<Vec3>(value8 + vertexStream->field_10 + vertexStream->field_8);
                    vector3f2.field_28 = vector3f2.field_1C + x_42;
                    child_64 = advance(child_64, 40);
                    const float x_82 = vector3f.field_8;
                    vector3f2.field_2C = vector3f2.field_20 + x_82;
                    p3->x = vector3f2.field_24;
                    p3->y = vector3f2.field_28;
                    p3->z = vector3f2.field_2C;
                    const s32 value10 = vertexStream->field_C * value9;
                    vector3f2.field_30 = x_02 + at<float>(child_64, -40);
                    const s32 value11 = value10 + vertexStream->field_10;
                    vector3f2.field_34 = x_42 + at<float>(child_64, -36);
                    value = value9 + 1;
                    Vec3* p4 = pointer<Vec3>(value11 + vertexStream->field_8);
                    const s32 value12 = value2 - 1;
                    vector3f2.field_38 = x_82 + at<float>(child_64, -32);
                    p4->x = vector3f2.field_30;
                    p4->y = vector3f2.field_34;
                    p4->z = vector3f2.field_38;
                    if (value2 == 1) break;
                    value2 = value12;
                }
            }
            if (!(transform_8->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_8);
            auto* child_642 = self->fishSchoolModel_184->field_64.get();
            if (value_4 > 0) {
                u32 value13 = (value_4 & 0xFFFFFFu) | 0xFF000000u;
                auto* object2 = &child_642->field_20;
                s32 value14 = 0;
                s32 value15 = -0x1000000;
                s32 value16 = -0x1000000;
                s32 value17 = -0x1000000;
                for (;;) {
                    const s32 value_34 = vertexStream->field_34;
                    const float x = transform_8->field_118 * object2->field_0;
                    Object_46* object3 = pointer<Object_46>(vertexStream->field_C * value14 + vertexStream->field_8);
                    const float x2 = at<float>(object2, -4) * transform_8->field_114 + at<float>(object2, -8) * transform_8->field_110 + x;
                    const s32 value18 = u8(s32(255.0f - x2 * x2 * 127.0f));
                    const s32 value19 = u8(value18);
                    const u32 value20 = (((value15 & 0xFF00FFFFu) | u8(value18) * 65536) & 0xFFFF00FFu) | u8(value18) * 256;
                    value15 = (value20 & 0xFFFFFF00u) | u8(value19);
                    if (value_34 < 0) {
                        at<float>(vertexStream->field_38, s32(addressOf(object3))) = float(u8(value18)) / 255.0f;
                        at<float>(vertexStream->field_3C, s32(addressOf(object3))) = float(u8(u32(value15) >> 8)) / 255.0f;
                        at<float>(vertexStream->field_40, s32(addressOf(object3))) = float(u8(value19)) / 255.0f;
                        at<float>(vertexStream->field_44, s32(addressOf(object3))) = 1.0f;
                    }
                    else {
                        at<s32>(object3, value_34) = value15;
                    }
                    const s32 value_342 = vertexStream->field_34;
                    const s32 value21 = value14 + 1;
                    Object_51* object4 = pointer<Object_51>(vertexStream->field_C * value21 + vertexStream->field_8);
                    const s32 value22 = u8(value18);
                    const u32 value23 = (((value16 & 0xFF00FFFFu) | u8(value18) * 65536) & 0xFFFF00FFu) | u8(value18) * 256;
                    value16 = (value23 & 0xFFFFFF00u) | u8(value22);
                    if (value_342 < 0) {
                        at<float>(vertexStream->field_38, s32(addressOf(object4))) = float(u8(value18)) / 255.0f;
                        at<float>(vertexStream->field_3C, s32(addressOf(object4))) = float(u8(u32(value16) >> 8)) / 255.0f;
                        at<float>(vertexStream->field_40, s32(addressOf(object4))) = float(u8(value22)) / 255.0f;
                        at<float>(vertexStream->field_44, s32(addressOf(object4))) = 1.0f;
                    }
                    else {
                        at<s32>(object4, value_342) = value16;
                    }
                    const s32 value_343 = vertexStream->field_34;
                    const s32 value24 = value21 + 1;
                    Object_52* object5 = pointer<Object_52>(vertexStream->field_C * value24 + vertexStream->field_8);
                    const s32 value25 = u8(value18);
                    const u32 value26 = (((value17 & 0xFF00FFFFu) | u8(value18) * 65536) & 0xFFFF00FFu) | u8(value18) * 256;
                    value17 = (value26 & 0xFFFFFF00u) | u8(value25);
                    if (value_343 < 0) {
                        at<float>(vertexStream->field_38, s32(addressOf(object5))) = float(u8(value18)) / 255.0f;
                        at<float>(vertexStream->field_3C, s32(addressOf(object5))) = float(u8(u32(value17) >> 8)) / 255.0f;
                        at<float>(vertexStream->field_40, s32(addressOf(object5))) = float(u8(value25)) / 255.0f;
                        at<float>(vertexStream->field_44, s32(addressOf(object5))) = 1.0f;
                    }
                    else {
                        at<s32>(object5, value_343) = value17;
                    }
                    const s32 value_344 = vertexStream->field_34;
                    const s32 value27 = value24 + 1;
                    const s32 value28 = u8(value18);
                    const u32 value29 = (((value13 & 0xFF00FFFFu) | u8(value18) * 65536) & 0xFFFF00FFu) | u8(value28) * 256;
                    value13 = (value29 & 0xFFFFFF00u) | u8(value18);
                    if (value_344 < 0) {
                        const s32 value30 = vertexStream->field_C * value27 + vertexStream->field_8;
                        at<float>(vertexStream->field_38, value30) = float(u8(value18)) / 255.0f;
                        at<float>(vertexStream->field_3C, value30) = float(u8(value28)) / 255.0f;
                        at<float>(vertexStream->field_40, value30) = float(u8(value13)) / 255.0f;
                        at<float>(vertexStream->field_44, value30) = 1.0f;
                    }
                    else {
                        at<s32>(pointer<u8>(vertexStream->field_C * value27), vertexStream->field_8 + value_344) = value13;
                    }
                    value14 = value27 + 1;
                    object2 = advance(object2, 40);
                    const s32 value31 = value_4 - 1;
                    if (value_4 == 1) break;
                    value_4 = value31;
                }
            }
            callVirtual(vertexStream, 5);
            float x3 = float(arg4);
            if (arg4 < 0) x3 += 4.2949673e+09f;
            exe::NativeGeneratedModel_Render(self, object, arg2, x3, 0);
        }
    }
}

// 70AC00
void FlagModel_Render(FlagModel* self, Object_39* object, float x2, float x3, s32 arg4) {
    auto* child_30 = self->field_30.get();
    if (child_30) {
        auto* child_34 = self->field_34.get();
        const s32 value_48 = child_30->field_48;
        self->field_48 = value_48;
        while (child_34) {
            exe::NativeNode_SetHierarchyMask(child_34, value_48);
            child_34 = child_34->field_3C.get();
        }
    }
    if (!(x2 > 0.5f)) {
        const float x = !(0.4f > x2) ? x2 : 0.4f;
        exe::NativeGeneratedModel_Render(self, object, x2, (0.5f - x) / 0.1f * x3, arg4);
    }
}

// ---- functions whose arguments come in registers
void enter_535430(Cpu& c) { enterPrivate(c, 0, [&] { return InterfaceView_DrawTargetOrtho(incoming<InterfaceView*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_59D7B0(Cpu& c) { enterPrivate(c, 0, [&] { return InterfaceView_DrawGroundOrtho(incoming<InterfaceView*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_RenderAliasList_AppendCopiedString), "auto_render", "RenderAliasList_AppendCopiedString", GAME_MEMBER(RenderAliasList_AppendCopiedString)},
    {EXE_ROW(fn::render::BSP_SceneRecord_ReadSunLightProperties), "auto_render", "SceneRecord_ReadSunLightProperties", GAME_REGISTERS(SceneRecord_ReadSunLightProperties)},
    {EXE_ROW(fn::render::BSP_SceneRecord_ReadAnimatedTextureFrames), "auto_render", "SceneRecord_ReadAnimatedTextureFrames", GAME_REGISTERS(SceneRecord_ReadAnimatedTextureFrames)},
    {EXE_ROW(fn::render::SceneFile_ApplyTerrainTextureHeader), "auto_render", "SceneFile_ApplyTerrainTextureHeader", GAME_MEMBER(SceneFile_ApplyTerrainTextureHeader)},
    {EXE_ROW(fn::render::BSP_SceneRecord_ReadSkyAndLights), "auto_render", "SceneRecord_ReadSkyAndLights", GAME_REGISTERS(SceneRecord_ReadSkyAndLights)},
    {s32(game::exe::fn::render::BSP_InterfaceView_DrawTargetOrtho), "auto_render", "InterfaceView_DrawTargetOrtho", enter_535430},
    {s32(game::exe::fn::render::BSP_InterfaceView_DrawGroundOrtho), "auto_render", "InterfaceView_DrawGroundOrtho", enter_59D7B0},
    {EXE_ROW(fn::render::BSP_PromptResult_Surrender), "auto_render", "PromptResult_Surrender", GAME_MEMBER(PromptResult_Surrender)},
    {EXE_ROW(fn::render::BSP_Game_SubmitMainSceneRender), "auto_render", "Game_SubmitMainSceneRender", GAME_STDCALL(Game_SubmitMainSceneRender)},
    {EXE_ROW(fn::render::fog_chunk_all_slots_free), "auto_render", "fog_chunk_all_slots_free", GAME_MEMBER(fog_chunk_all_slots_free)},
    {EXE_ROW(fn::render::FishSchoolModel_Render), "auto_render", "FishSchoolModel_Render", GAME_MEMBER(FishSchoolModel_Render)},
    {EXE_ROW(fn::render::FlagModel_Render), "auto_render", "FlagModel_Render", GAME_MEMBER(FlagModel_Render)},
};
extern "C" const x32::Fn k3a_0068A0D0 = GAME_STDCALL(Game_SubmitMainSceneRender); extern "C" void k3_0068A0D0(x32::Cpu& c) { k3a_0068A0D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D2660 = GAME_MEMBER(RenderAliasList_AppendCopiedString); extern "C" void k3_004D2660(x32::Cpu& c) { k3a_004D2660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004EB180 = GAME_REGISTERS(SceneRecord_ReadAnimatedTextureFrames); extern "C" void k3_004EB180(x32::Cpu& c) { k3a_004EB180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004EE450 = GAME_REGISTERS(SceneRecord_ReadSkyAndLights); extern "C" void k3_004EE450(x32::Cpu& c) { k3a_004EE450(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00535430 = &::game::xrender4d2660e::enter_535430; extern "C" void k3_00535430(x32::Cpu& c) { k3a_00535430(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0059D7B0 = &::game::xrender4d2660e::enter_59D7B0; extern "C" void k3_0059D7B0(x32::Cpu& c) { k3a_0059D7B0(c); }   // K3 direct target (batch 6: adapter of this module)
