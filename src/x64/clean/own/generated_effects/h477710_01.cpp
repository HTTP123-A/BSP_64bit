// by hand: fix_scene, 15.12.2026; the judge: weak
#include "h477710_calls.h"
#include "own/scene/property_or_zero.h"

namespace game::h477710 {
namespace {
// memreview: a cloud need not have every colour, and a colour not every part: what is missing counts as 0
Object_10* colourPart(ScenePropertyBag* colour, s32 key) {
    return ::scene::orZero(colour ? exe::ScenePropertyBag_Find(colour, key) : nullptr, "a part of a colour");
}

// 477710
// to polish: long
CloudInstance* CloudEntity_ApplySceneProperties(CloudEntity* self) {
    exe::ClassEntity37_SEntityInitBase(self);
    auto* child_188 = self->field_188.get();
    auto* cloudInstance_34 = child_188->cloudInstance_34.get();
    if (!cloudInstance_34 && self->cloudInstance_1A4.get() == cloudInstance_34) return cloudInstance_34;
    auto* child_C0 = self->field_C0.get();
    if (child_C0) {
        const s32 value_4 = child_C0->field_4;
        const s32 value = u8(value_4 - 1);
        if (value_4 == 1 && self->field_1A8 == u8(value)) {
            auto* cloudInstance_342 = child_188->cloudInstance_34.get();
            if (!cloudInstance_342) {
                auto* result = ::scene::orZero(exe::ScenePropertyBag_FindByCString_B(child_C0->scenePropertyBag_8, kText_InsideColor), "InsideColor");
                auto* scenePropertyBag_C = result->scenePropertyBag_C.get();
                auto* find = colourPart(scenePropertyBag_C, s32(game::exe::var::rdata::rdata_CE60EC));
                const float x = find->field_4 != 0 ? find->field_C : float(s32(bitsOf(find->field_C)));
                auto* find2 = colourPart(scenePropertyBag_C, s32(game::exe::var::rdata::rdata_CE60E8));
                const float x2 = find2->field_4 != 0 ? find2->field_C : float(s32(bitsOf(find2->field_C)));
                auto* find3 = colourPart(scenePropertyBag_C, s32(game::exe::var::rdata::rdata_CE60E4));
                const float x3 = find3->field_4 != 0 ? find3->field_C : float(s32(bitsOf(find3->field_C)));
                exe::CloudInstance_SetInsideColor(x, x2, x3, 1.0f);
                auto* result2 = ::scene::orZero(exe::ScenePropertyBag_FindByCString_B(self->field_C0->scenePropertyBag_8, kText_Ambient), "Ambient");
                auto* scenePropertyBag_C2 = result2->scenePropertyBag_C.get();
                auto* find4 = colourPart(scenePropertyBag_C2, s32(game::exe::var::rdata::rdata_CE60EC));
                const float x4 = find4->field_4 != 0 ? find4->field_C : float(s32(bitsOf(find4->field_C)));
                auto* find5 = colourPart(scenePropertyBag_C2, s32(game::exe::var::rdata::rdata_CE60E8));
                const float x5 = find5->field_4 != 0 ? find5->field_C : float(s32(bitsOf(find5->field_C)));
                auto* find6 = colourPart(scenePropertyBag_C2, s32(game::exe::var::rdata::rdata_CE60E4));
                const float x6 = find6->field_4 != 0 ? find6->field_C : float(s32(bitsOf(find6->field_C)));
                exe::CloudInstance_SetAmbientColor(x4, x5, x6, 1.0f);
                auto* result3 = ::scene::orZero(exe::ScenePropertyBag_FindByCString_B(self->field_C0->scenePropertyBag_8, kText_Diffuse), "Diffuse");
                auto* scenePropertyBag_C3 = result3->scenePropertyBag_C.get();
                auto* find7 = colourPart(scenePropertyBag_C3, s32(game::exe::var::rdata::rdata_CE60EC));
                const float x7 = find7->field_4 != 0 ? find7->field_C : float(s32(bitsOf(find7->field_C)));
                auto* find8 = colourPart(scenePropertyBag_C3, s32(game::exe::var::rdata::rdata_CE60E8));
                const float x8 = find8->field_4 != 0 ? find8->field_C : float(s32(bitsOf(find8->field_C)));
                auto* find9 = colourPart(scenePropertyBag_C3, s32(game::exe::var::rdata::rdata_CE60E4));
                const float x9 = find9->field_4 != 0 ? find9->field_C : float(s32(bitsOf(find9->field_C)));
                exe::CloudInstance_SetDiffuseColor(x7, x8, x9, 1.0f);
                auto* result4 = ::scene::orZero(exe::ScenePropertyBag_FindByCString_B(self->field_C0->scenePropertyBag_8, kText_Specular), "Specular");
                auto* scenePropertyBag_C4 = result4->scenePropertyBag_C.get();
                auto* find10 = colourPart(scenePropertyBag_C4, s32(game::exe::var::rdata::rdata_CE60EC));
                const float x10 = find10->field_4 != 0 ? find10->field_C : float(s32(bitsOf(find10->field_C)));
                auto* find11 = colourPart(scenePropertyBag_C4, s32(game::exe::var::rdata::rdata_CE60E8));
                const float x11 = find11->field_4 != 0 ? find11->field_C : float(s32(bitsOf(find11->field_C)));
                auto* find12 = colourPart(scenePropertyBag_C4, s32(game::exe::var::rdata::rdata_CE60E4));
                const float x12 = find12->field_4 != 0 ? find12->field_C : float(s32(bitsOf(find12->field_C)));
                exe::CloudInstance_SetSpecularColor(x10, x11, x12, 1.0f);
                auto* find13 = ::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_Density), "Density");
                const float x13 = find13->field_4 != 0 ? find13->field_C : float(s32(bitsOf(find13->field_C)));
                exe::CloudInstance_SetDensity(x13);
                auto* find14 = ::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_BlurRadius), "BlurRadius");
                const float x14 = find14->field_4 != 0 ? find14->field_C : float(s32(bitsOf(find14->field_C)));
                exe::CloudInstance_SetBlurRadius(x14);
                if (exe::ScenePropertyBag_FindByCString_A(self->field_C0->scenePropertyBag_8, kText_Scale) != 0) {
                    auto* find15 = ::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_Scale), "Scale");
                    const float x15 = find15->field_4 != 0 ? find15->field_C : float(s32(bitsOf(find15->field_C)));
                    exe::CloudInstance_SetScale(self->cloudInstance_1A4, x15);
                }
                if (exe::ScenePropertyBag_FindByCString_A(self->field_C0->scenePropertyBag_8, kText_Alpha) != 0) {
                    auto* find16 = ::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_Alpha), "Alpha");
                    const float x16 = find16->field_4 != 0 ? find16->field_C : float(s32(bitsOf(find16->field_C)));
                    exe::CloudInstance_SetAlpha(self->cloudInstance_1A4, x16);
                }
                if (exe::ScenePropertyBag_FindByCString_A(self->field_C0->scenePropertyBag_8, kText_AffectedByWind) != 0) {
                    auto* find17 = ::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_AffectedByWind), "AffectedByWind");
                    s32 value2{};
                    if (find17->field_4 == 3) {
                        auto* find18 = ::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_AffectedByWind), "AffectedByWind");
                        value2 = part<u8>(find18->field_C, 0);
                    }
                    else {
                        value2 = 0;
                    }
                    exe::CloudInstance_SetAffectedByWind(self->cloudInstance_1A4, value2);
                }
                auto* cloudManager = exe::Atmosphere_GetCloudManager(g_E188A8->atmosphere_19E8);
                exe::SceneNode_SetVisibilityFactor(self->cloudInstance_1A4, float(cloudManager->field_98), 0);
                auto* cloudInstance_1A4 = self->cloudInstance_1A4.get();
                exe::CloudManager_RegisterNode(exe::Atmosphere_GetCloudManager(g_E188A8->atmosphere_19E8), cloudInstance_1A4);
            }
            else {
                struct { Object_3 part; u8 rest[4]; } local_{};
                Object_3& local = local_.part;
                if (cloudInstance_342 == pointer<CloudInstance>(0x1)) {
                    float x17{};
                    if (exe::ScenePropertyBag_FindByCString_A(child_C0->scenePropertyBag_8, kText_xBaseCol) == 0) {
                        g_E186C4 = 1.0f;
                        g_E186C8 = 1.0f;
                        g_E186CC = 1.0f;
                        x17 = 1.0f;
                    }
                    else {
                        auto* result5 = ::scene::orZero(exe::ScenePropertyBag_FindByCString_B(self->field_C0->scenePropertyBag_8, kText_xBaseCol), "xBaseCol");
                        auto* scenePropertyBag_C5 = result5->scenePropertyBag_C.get();
                        auto* find19 = colourPart(scenePropertyBag_C5, s32(game::exe::var::rdata::rdata_CE60EC));
                        const float x18 = find19->field_4 != 0 ? find19->field_C : float(s32(bitsOf(find19->field_C)));
                        g_E186C4 = x18;
                        auto* find20 = colourPart(scenePropertyBag_C5, s32(game::exe::var::rdata::rdata_CE60E8));
                        const float x19 = find20->field_4 != 0 ? find20->field_C : float(s32(bitsOf(find20->field_C)));
                        g_E186C8 = x19;
                        auto* find21 = colourPart(scenePropertyBag_C5, s32(game::exe::var::rdata::rdata_CE60E4));
                        const float x20 = find21->field_4 != 0 ? find21->field_C : float(s32(bitsOf(find21->field_C)));
                        g_E186CC = x20;
                        auto* find22 = colourPart(scenePropertyBag_C5, s32(game::exe::var::rdata::rdata_CE608C));
                        x17 = find22->field_4 != 0 ? find22->field_C : float(s32(bitsOf(find22->field_C)));
                    }
                    g_E186D0 = x17;
                    float x21{};
                    if (exe::ScenePropertyBag_FindByCString_A(self->field_C0->scenePropertyBag_8, kText_xSkyCol) == 0) {
                        g_E186AC = 1.0f;
                        g_E186B0 = 1.0f;
                        x21 = 1.0f;
                    }
                    else {
                        auto* result6 = ::scene::orZero(exe::ScenePropertyBag_FindByCString_B(self->field_C0->scenePropertyBag_8, kText_xSkyCol), "xSkyCol");
                        auto* scenePropertyBag_C6 = result6->scenePropertyBag_C.get();
                        auto* find23 = colourPart(scenePropertyBag_C6, s32(game::exe::var::rdata::rdata_CE60EC));
                        const float x22 = find23->field_4 != 0 ? find23->field_C : float(s32(bitsOf(find23->field_C)));
                        g_E186AC = x22;
                        auto* find24 = colourPart(scenePropertyBag_C6, s32(game::exe::var::rdata::rdata_CE60E8));
                        const float x23 = find24->field_4 != 0 ? find24->field_C : float(s32(bitsOf(find24->field_C)));
                        g_E186B0 = x23;
                        auto* find25 = colourPart(scenePropertyBag_C6, s32(game::exe::var::rdata::rdata_CE60E4));
                        x21 = find25->field_4 != 0 ? find25->field_C : float(s32(bitsOf(find25->field_C)));
                    }
                    g_E186B4 = x21;
                    float x24{};
                    if (exe::ScenePropertyBag_FindByCString_A(self->field_C0->scenePropertyBag_8, kText_xSunCol) == 0) {
                        g_E186B8 = 1.0f;
                        g_E186BC = 1.0f;
                        x24 = 1.0f;
                    }
                    else {
                        auto* result7 = ::scene::orZero(exe::ScenePropertyBag_FindByCString_B(self->field_C0->scenePropertyBag_8, kText_xSunCol), "xSunCol");
                        auto* scenePropertyBag_C7 = result7->scenePropertyBag_C.get();
                        auto* find26 = colourPart(scenePropertyBag_C7, s32(game::exe::var::rdata::rdata_CE60EC));
                        const float x25 = find26->field_4 != 0 ? find26->field_C : float(s32(bitsOf(find26->field_C)));
                        g_E186B8 = x25;
                        auto* find27 = colourPart(scenePropertyBag_C7, s32(game::exe::var::rdata::rdata_CE60E8));
                        const float x26 = find27->field_4 != 0 ? find27->field_C : float(s32(bitsOf(find27->field_C)));
                        g_E186BC = x26;
                        auto* find28 = colourPart(scenePropertyBag_C7, s32(game::exe::var::rdata::rdata_CE60E4));
                        x24 = find28->field_4 != 0 ? find28->field_C : float(s32(bitsOf(find28->field_C)));
                    }
                    g_E186C0 = x24;
                    float x27{};
                    if (exe::ScenePropertyBag_FindByCString_A(self->field_C0->scenePropertyBag_8, kText_xScale) == 0) {
                        x27 = 1.0f;
                    }
                    else {
                        auto* find29 = ::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_xScale), "xScale");
                        x27 = find29->field_4 != 0 ? find29->field_C : float(s32(bitsOf(find29->field_C)));
                    }
                    float x28{};
                    if (exe::ScenePropertyBag_FindByCString_A(self->field_C0->scenePropertyBag_8, kText_xRimPower) == 0) {
                        x28 = 1.0f;
                    }
                    else {
                        auto* find30 = ::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_xRimPower), "xRimPower");
                        x28 = find30->field_4 != 0 ? find30->field_C : float(s32(bitsOf(find30->field_C)));
                    }
                    u32 value3 = bitsOf(x28);
                    float x29{};
                    if (exe::ScenePropertyBag_FindByCString_A(self->field_C0->scenePropertyBag_8, kText_xBackPower) == 0) {
                        x29 = 1.0f;
                    }
                    else {
                        auto* find31 = ::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_xBackPower), "xBackPower");
                        x29 = find31->field_4 != 0 ? find31->field_C : float(s32(bitsOf(find31->field_C)));
                    }
                    callVirtual(self->field_178->field_160->generatedModel_C.get(), 17 /* CopyVector8 */, {advance(&local, 68)});
                    const float x_50 = local.field_50;
                    auto* child_178 = self->field_178.get();
                    local.field_50 *= x27;
                    auto* generatedModel_C = child_178->field_160->generatedModel_C.get();
                    local.field_10 = x_50;
                    exe::GeneratedModel_SetLocalBounds(generatedModel_C, advance(&local, 68));
                    exe::RenderableBounds_Reset_Provisional(exe::GeneratedModel_GetGeometry(self->field_178->field_160->generatedModel_C, 0));
                    g_E186D4 = floatOf(value3);
                    g_E186D8 = x29;
                    self->field_18C = local.field_10;
                    self->field_190 = x27;
                    const u32 count58 = exe::MeshObject_GetCount58(exe::GeneratedModel_GetGeometry(self->field_178->field_160->generatedModel_C, 0));
                    for (u32 i = 0u; i < count58; ++i) {
                        auto* element = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self->field_178->field_160->generatedModel_C, 0), i);
                        auto* material_20 = element->material_20.get();
                        exe::NativeString_Assign(&local.field_1C, kText_cBaseColor);
                        exe::Material_RegisterFloat4ArrayParameter(material_20, &local.field_1C, &g_E186C4, 1);
                        local.field_1C.destroy();
                        exe::NativeString_Assign(&local.field_2C, kText_cSkyColor);
                        exe::Material_RegisterFloat3Parameter(material_20, &local.field_2C, game::exe::var::data::data_E186AC);
                        local.field_2C.destroy();
                        exe::NativeString_Assign(&local.field_14, kText_cSunColor);
                        exe::Material_RegisterFloat3Parameter(material_20, &local.field_14, game::exe::var::data::data_E186B8);
                        local.field_14.destroy();
                        exe::NativeString_Assign(&local.field_24, kText_cRim_Back);
                        exe::Material_RegisterFloat2Parameter(material_20, &local.field_24, &g_E186D4);
                        local.field_24.destroy();
                        exe::NativeString_Assign(&local.field_34, kText_cBrad_Scale);
                        exe::Material_RegisterFloat2Parameter(material_20, &local.field_34, &self->field_18C);
                        local.field_34.destroy();
                        exe::Material_SetTextureSlot(material_20, 3, exe::NativeShadowTextureOwner_GetMapTexture(g_F8D39C));
                        exe::Material_SetTextureSlot(material_20, 4, exe::ShadowTextureOwner_GetTexture(g_F8D39C));
                    }
                    CloudParticleArray cloudParticleArray{};
                    cloudParticleArray.data.address = 0;
                    cloudParticleArray.size = 0;
                    cloudParticleArray.capacity = 0;
                    cloudParticleArray.field_C = 0u;
                    u32 local2{};
                    u32 local3{};
                    u32 local4[4]{};
                    if (count58 != 0u) {
                        Object_19* colour{};
                        float x30{};
                        float x31{};
                        float x_C{};
                        s32 value4{};
                        float x_8{};
                        float x33{};
                        float x_4{};
                        s32 value5{};
                        float x34{};
                        float x_0{};
                        s32 value_1{};
                        u32 value6{};
                        s32 value7{};
                        float x35{};
                        Object_20* data{};
                        u32 value8{};
                        float x36{};
                        s32 value_0{};
                        u32 value9{};
                        s32 value10{};
                        s32 value11{};
                        Object_19* colour2{};
                        float x_10{};
                        float x37{};
                        s32 value_3{};
                        Vec3* position{};
                        bool leave{};
                        Object_22* object{};
                        s32 value12{};
                        u32 value13{};
                        Object_20* object2{};
                        bool leave2{};
                        s32 value_34{};
                        bool leave3{};
                        float x_64{};
                        u32 j{};
                        float x_102{};
                        do {
                            auto* geometry = exe::GeneratedModel_GetGeometry(self->field_178->field_160->generatedModel_C, 0);
                            auto* element2 = exe::MeshObject_GetElement(geometry, cloudParticleArray.field_C);
                            auto* logicalVertexStream_3C = element2->logicalVertexStream_3C.get();
                            const u32 result8 = callVirtual<u32>(logicalVertexStream_3C, 8);
                            cloudParticleArray.field_14 = result8;
                            callVirtual(logicalVertexStream_3C, 4, {result8, 0, 0});
                            auto* data2 = cloudParticleArray.data.get();
                            s32 size = cloudParticleArray.size;
                            if (result8 != 0u) {
                                u32 value14 = 0u;
                                do {
                                    colour2 = exe::LogicalVertexStream_ReadColour(logicalVertexStream_3C, &local2, value14);
                                    x30 = float(colour2->field_2) / 255.0f;
                                    x34 = float(colour2->field_1) / 255.0f;
                                    x36 = float(colour2->field_0) / 255.0f;
                                    x37 = float(colour2->field_3) / 255.0f;
                                    position = exe::LogicalVertexStream_ReadPosition(logicalVertexStream_3C, local4, value14);
                                    local.field_64 = position->x;
                                    local.field_68 = position->y;
                                    local.field_6C = position->z;
                                    if (x30 != 1.0f || x34 != 1.0f || x36 != 1.0f || x37 != 1.0f) {
                                        leave = false;
                                        value6 = addressOf(advance(data2, size * 32));
                                        if (addressOf(data2) < value6) {
                                            object2 = data2;
                                            leave3 = false;
                                            while (x30 != object2->field_0 || x34 != object2->field_4 || x36 != object2->field_8 || x37 != object2->field_C) {
                                                object2 = advance(object2, 32);
                                                if (addressOf(object2) >= value6) {
                                                    leave3 = true;
                                                    break;
                                                }
                                            }
                                            if (!leave3) {
                                                object2->field_10 = local.field_64 + object2->field_10;
                                                object2->field_14 = local.field_68 + object2->field_14;
                                                object2->field_18.field_0 += local.field_6C;
                                                ++object2->field_18.field_4;
                                                leave = true;
                                            }
                                        }
                                        if (!leave) {
                                            if (size == cloudParticleArray.capacity) {
                                                value7 = cloudParticleArray.capacity * 2;
                                                if (value7 <= 1) value7 = 1;
                                                exe::CloudParticleArray_Reserve(&cloudParticleArray, value7);
                                                size = cloudParticleArray.size;
                                                data2 = cloudParticleArray.data.get();
                                            }
                                            object = as<Object_22>(advance(data2, size * 32));
                                            if (object) {
                                                x_64 = local.field_64;
                                                object->field_0 = x30;
                                                object->field_4 = x34;
                                                object->field_8 = x36;
                                                object->field_C = x37;
                                                object->field_10 = x_64;
                                                object->field_14 = local.field_68;
                                                object->field_18 = local.field_6C;
                                                object->field_1C = 1;
                                            }
                                            ++size;
                                            cloudParticleArray.size = size;
                                        }
                                    }
                                    ++value14;
                                } while (value14 < cloudParticleArray.field_14);
                            }
                            auto* object3 = as<Object_22>(advance(data2, size * 32));
                            if (addressOf(data2) < addressOf(object3)) {
                                auto* object4 = &data2->field_18;
                                s32 value15 = (u32(s32(addressOf(object3) - addressOf(data2)) - 1) >> 5) + 1;
                                for (;;) {
                                    x33 = float(object4->field_4);
                                    if (object4->field_4 < 0) x33 += 4.2949673e+09f;
                                    object4 = advance(object4, 32);
                                    value10 = value15 - 1;
                                    at<float>(object4, -40) /= x33;
                                    at<float>(object4, -36) /= x33;
                                    at<float>(object4, -32) /= x33;
                                    if (value15 == 1) break;
                                    value15 = value10;
                                }
                            }
                            for (j = 0u; j < cloudParticleArray.field_14; ++j) {
                                colour = exe::LogicalVertexStream_ReadColour(logicalVertexStream_3C, &local3, j);
                                value_1 = colour->field_1;
                                value_0 = colour->field_0;
                                value_3 = colour->field_3;
                                local.field_0 = float(colour->field_2) / 255.0f;
                                data = cloudParticleArray.data.get();
                                local.field_4 = float(value_1) / 255.0f;
                                local.field_8 = float(value_0) / 255.0f;
                                local.field_C = float(value_3) / 255.0f;
                                if (addressOf(data) < addressOf(object3)) {
                                    x_C = local.field_C;
                                    x_8 = local.field_8;
                                    x_4 = local.field_4;
                                    x_0 = local.field_0;
                                    leave2 = false;
                                    while (x_0 != data->field_0 || x_4 != data->field_4 || x_8 != data->field_8 || x_C != data->field_C) {
                                        data = advance(data, 32);
                                        if (addressOf(data) >= addressOf(object3)) {
                                            leave2 = true;
                                            break;
                                        }
                                    }
                                    if (!leave2) {
                                        x_102 = local.field_10;
                                        x31 = data->field_10 + x_102;
                                        cloudParticleArray.field_18 = data->field_14 + x_102;
                                        x35 = data->field_18.field_0 + x_102;
                                        cloudParticleArray.field_10 = x_102 + x_102;
                                        x_10 = cloudParticleArray.field_10;
                                        cloudParticleArray.field_10 = x31 / x_10;
                                        cloudParticleArray.field_18 /= x_10;
                                        value11 = u8(s32(cloudParticleArray.field_10 * 255.0f));
                                        value5 = u8(s32(cloudParticleArray.field_18 * 255.0f));
                                        value8 = u8(value5) * 256;
                                        value9 = (((((value3 & 0xFFFFFFu) | 0x1000000u) & 0xFF00FFFFu) | u8(value11) * 65536) & 0xFFFF00FFu) | value8;
                                        value_34 = logicalVertexStream_3C->field_34;
                                        value4 = u8(s32(x35 / x_10 * 255.0f));
                                        value3 = (value9 & 0xFFFFFF00u) | u8(value4);
                                        if (value_34 < 0) {
                                            value12 = logicalVertexStream_3C->field_C * s32(j) + logicalVertexStream_3C->mapped;
                                            at<float>(logicalVertexStream_3C->field_38, value12) = float(u8(value11)) / 255.0f;
                                            at<float>(logicalVertexStream_3C->field_3C, value12) = float(u8(value5)) / 255.0f;
                                            at<float>(logicalVertexStream_3C->field_40, value12) = float(u8(value4)) / 255.0f;
                                            at<float>(logicalVertexStream_3C->field_44, value12) = 0.003921569f;
                                        }
                                        else {
                                            at<s32>(pointer<u8>(logicalVertexStream_3C->field_C * s32(j)), logicalVertexStream_3C->mapped + value_34) = value3;
                                        }
                                    }
                                }
                            }
                            callVirtual(logicalVertexStream_3C, 5);
                            value13 = cloudParticleArray.field_C + 1;
                            cloudParticleArray.field_C = value13;
                        } while (value13 < count58);
                    }
                    auto* cloudManager2 = exe::Atmosphere_GetCloudManager(g_E188A8->atmosphere_19E8);
                    const float x38 = float(cloudManager2->field_98);
                    exe::SceneNode_SetVisibilityFactor(self->field_178->field_160->generatedModel_C, x38, 0);
                    auto* generatedModel_C2 = self->field_178->field_160->generatedModel_C.get();
                    exe::CloudManager_RegisterNode(exe::Atmosphere_GetCloudManager(g_E188A8->atmosphere_19E8), generatedModel_C2);
                    exe::CloudParticleArray_Clear(&cloudParticleArray);
                }
                else if (cloudInstance_342 == pointer<CloudInstance>(0x2)) {
                    auto* result9 = ::scene::orZero(exe::ScenePropertyBag_FindByCString_B(child_C0->scenePropertyBag_8, kText_Diffuse), "Diffuse");
                    auto* scenePropertyBag_C8 = result9->scenePropertyBag_C.get();
                    auto* find32 = colourPart(scenePropertyBag_C8, s32(game::exe::var::rdata::rdata_CE60EC));
                    const float x39 = find32->field_4 != 0 ? find32->field_C : float(s32(bitsOf(find32->field_C)));
                    auto* p = &self->field_194;
                    *p = x39;
                    auto* find33 = colourPart(scenePropertyBag_C8, s32(game::exe::var::rdata::rdata_CE60E8));
                    const float x40 = find33->field_4 != 0 ? find33->field_C : float(s32(bitsOf(find33->field_C)));
                    self->field_198 = x40;
                    auto* find34 = colourPart(scenePropertyBag_C8, s32(game::exe::var::rdata::rdata_CE60E4));
                    const float x41 = find34->field_4 != 0 ? find34->field_C : float(s32(bitsOf(find34->field_C)));
                    self->field_19C = x41;
                    auto* find35 = ::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_Scale), "Scale");
                    const float x42 = find35->field_4 != 0 ? find35->field_C : float(s32(bitsOf(find35->field_C)));
                    self->field_1A0 = x42;
                    callVirtual(self->field_178->field_160->generatedModel_C.get(), 17 /* CopyVector8 */, {&local});
                    auto* child_1782 = self->field_178.get();
                    local.field_C *= self->field_1A0;
                    exe::GeneratedModel_SetLocalBounds(child_1782->field_160->generatedModel_C, &local);
                    exe::RenderableBounds_Reset_Provisional(exe::GeneratedModel_GetGeometry(self->field_178->field_160->generatedModel_C, 0));
                    auto* element3 = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self->field_178->field_160->generatedModel_C, 0), 0);
                    auto* material_202 = element3->material_20.get();
                    exe::NativeString_Assign(&local.field_3C, kText_cDiffuseColor_BaranyScale);
                    exe::Material_RegisterFloat4ArrayParameter(material_202, &local.field_3C, p, 1);
                    exe::NativeString_DestroyStorage(&local.field_3C);
                }
            }
        }
    }
    auto* result10 = callVirtual<CloudInstance*>(self, 54);
    return result10;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::CloudEntity_ApplySceneProperties), "auto_effects", "CloudEntity_ApplySceneProperties", GAME_MEMBER(CloudEntity_ApplySceneProperties)},
};
const bool installed = install(rows);
}  // namespace
}
