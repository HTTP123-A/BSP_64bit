// xeffects4ba870e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffects4ba870e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffects4ba870e {
namespace {
// 4BA870
// to polish: 21 places without a name
void SceneRecord_ScatterClouds(SceneRecord* self) {
    auto* object = as<Object_2>(self->items_C88);
    Object_4 local{};
    s32 value{};
    float x{};
    s32 value2{};
    float uniformFloatRange{};
    s32 value3{};
    Object_5* entityByName{};
    float x2{};
    float uniformFloatRange2{};
    Object_3* object2{};
    float x3{};
    float x4{};
    s32 i{};
    float x5{};
    float uniformFloatRange3{};
    float x6{};
    Object_6* object3{};
    float uniformFloatRange4{};
    s32 value4{};
    for (s32 j = 0; j < self->field_C84; ++j) {
        const s32 value5 = at<s32>(object, j * 40 + 24);
        const float x7 = object->items_1C[j].field_0 + 0.0f + at<float>(&object->items_1C[j].field_4, 0) + at<float>(&object->items_1C[j], 8);
        const s32 new_ = exe::operator_new((highProductUnsigned(u32(value5), 12u) != 0u ? -1 : 0) | value5 * 12);
        const s32 value6 = at<s32>(object, j * 40 + 24);
        float* new_2 = pointer<float>(exe::operator_new((highProductUnsigned(u32(value6), 4u) != 0u ? -1 : 0) | value6 * 4));
        Object_7* object4 = pointer<Object_7>(new_ + 8);
        for (i = 0; i < at<s32>(object, j * 40 + 24); ++i) {
            uniformFloatRange3 = exe::Random_UniformFloatRange(1, 0, x7);
            object2 = &object->items_1C[j];
            value3 = 0;
            do {
                uniformFloatRange3 -= object2->field_0;
                if (0.0f >= uniformFloatRange3) break;
                ++value3;
                object2 = advance(object2, 4);
            } while (value3 < 3);
            value = 0;
            do {
                uniformFloatRange2 = exe::Random_UniformFloatRange(1, at<s32>(object, j * 40), at<s32>(object, j * 40 + 12));
                uniformFloatRange4 = exe::Random_UniformFloatRange(1, at<s32>(object, j * 40 + 4), at<s32>(object, j * 40 + 16));
                uniformFloatRange = exe::Random_UniformFloatRange(1, at<s32>(object, j * 40 + 8), at<s32>(object, j * 40 + 20));
                if (i <= 0) {
                    value2 = 0;
                }
                else {
                    x4 = at<float>(game::exe::var::data::data_E081DC, value3 * 24);
                    object3 = pointer<Object_6>(new_ + 8);
                    value2 = 0;
                    do {
                        x3 = uniformFloatRange2 - at<float>(object3, -8);
                        x5 = uniformFloatRange4 - at<float>(object3, -4);
                        x6 = uniformFloatRange - object3->field_0;
                        x = x3 * x3 + x5 * x5 + x6 * x6;
                        x2 = !(x > 1e-10) ? 0.0f : std::sqrt(x);
                        if (new_2[value2] + x4 > x2) break;
                        ++value2;
                        object3 = advance(object3, 12);
                    } while (value2 < i);
                }
                if (value2 == i) break;
                ++value;
            } while (value < 1000);
            at<float>(object4, i * 12 + -8) = uniformFloatRange2;
            at<float>(object4, i * 12 + -4) = uniformFloatRange4;
            value4 = value3 * 12;
            at<float>(object4, i * 12) = uniformFloatRange;
            new_2[i] = at<float>(game::exe::var::data::data_E081DC, value4 * 2);
            exe::Random_UniformFloatRange(1, -0x3FB6F025, 0x40490fdb);
            entityByName = exe::SceneDatabase_CreateEntityByName(g_E18680, i, value4 * 2 + kText_CloudSmall, kText_Cloud, 0);
            local.field_4 = 0.0f;
            local.field_8 = 0.0f;
            local.field_C = 0.0f;
            local.field_10 = 0.0f;
            local.field_18 = 0.0f;
            local.field_1C = 0.0f;
            local.field_20 = 0.0f;
            local.field_24 = 0.0f;
            local.field_2C = 0.0f;
            local.field_30 = uniformFloatRange2;
            local.field_34 = uniformFloatRange4;
            local.field_0 = 1.0f;
            local.field_14 = 1.0f;
            local.field_28 = 1.0f;
            local.field_38 = uniformFloatRange;
            local.field_3C = 1.0f;
            callVirtual(entityByName, 34, {&local});
            callVirtual(entityByName, 54);
        }
        exe::free(new_2);
        exe::free(new_);
    }
}

// 4BCA50
s32 Game_GetEffectiveGameMode(Game* self) {
    const s32 gameMode = self->gameMode;
    if (self->oneSlotAlways == 0 && self->sessionMode == 0 && gameMode != 9 && gameMode != 8) return 8;
    return gameMode;
}

// 4C9550
void LiveEffectReferences_Resize(LiveEffectReferences* self, s32 size) {
    if (size > self->field_8) exe::LiveEffectReferences_Reserve(self, size);
    for (s32 i = self->field_4; i < size; ++i) {
        auto* p = as<s32>(self->field_0.get() + i);
        if (p) *p = 0;
    }
    while (size < self->field_4) {
        --self->field_4;
        const s32 value_4 = self->field_4;
        auto* child_0 = self->field_0.get();
        auto* child_02 = child_0[value_4].get();
        auto* p2 = as<s32>(child_0 + value_4);
        if (child_02) {
            letGo(child_02);
            *p2 = 0;
        }
    }
    self->field_4 = size;
}

// 4CAF50
void EffectHandleVector_PushBack(EffectHandleVector* self, Ref<Object_12>* to) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::EffectHandleVector_Reserve(self, value);
    }
    auto* p = as<Ref<Object_12>>(self->field_0.get() + self->field_4);
    if (p) {
        (*p).address = 0;
        auto* to2 = (*to).get();
        if (to2) {
            (*p).address = addressOf(to2);
            hold(to2);
        }
    }
    ++self->field_4;
}

// 4CB160
void EffectHandleVector_Resize(EffectHandleVector* self, s32 arg1) {
    if (arg1 > self->field_8) exe::EffectHandleVector_Reserve(self, arg1);
    for (s32 i = self->field_4; i < arg1; ++i) {
        auto* p = as<s32>(self->field_0.get() + i);
        if (p) *p = 0;
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        const s32 value_4 = self->field_4;
        auto* child_0 = self->field_0.get();
        auto* child_02 = child_0[value_4].get();
        auto* p2 = as<s32>(child_0 + value_4);
        if (child_02) {
            letGo(child_02);
            *p2 = 0;
        }
    }
    self->field_4 = arg1;
}

// 4CF700
EffectManager* EffectManager_Construct(EffectManager* self) {
    auto* object = &self->toDelete;
    self->originalVtableIdentity00 = kTable_EffectManager;
    object->field_4 = exe::EffectDeletionList_CreateSentinel();
    object->field_8 = 0;
    self->effects = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->jobs = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    return self;
}

// 4DC410
void ParticleRecordArray_Resize(ParticleRecordArray* self, s32 arg1) {
    if (arg1 > self->field_8) exe::NativeResourceRecordVector_Reserve(self, arg1);
    for (s32 i = self->field_4; i < arg1; ++i) {
        auto* object = as<Object_18>(advance(self->field_0.get(), i * 44));
        if (object) {
            object->field_0 = 0;
            object->field_4 = 0;
            auto* object2 = &object->field_8;
            object2->field_4 = exe::PooledStringList_AllocateSentinel();
            object2->field_8 = 0;
            object->field_24 = 0;
            object->field_20 = 0;
            object->field_1C = 0;
            object->field_18 = 0;
            object->field_14 = 0;
        }
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        exe::StringAliasRecord_Destroy(advance(self->field_0.get(), self->field_4 * 44));
    }
    self->field_4 = arg1;
}

// 4DDA40
// to polish: 3 places without a name
void ParticleRecordContainer_ReleaseAll(ParticleRecordContainer* self) {
    while (self->field_4.field_4 != 0) {
        const s32 value = at<s32>(self->field_4.field_0, self->field_4.field_4 * 44 + -4);
        callVirtual(self, 4 /* ReleaseSink */, {value});
        const s32 value_4 = self->field_4.field_4;
        if (value_4 != 0) {
            exe::StringAliasRecord_Destroy(advance(self->field_4.field_0.get(), value_4 * 44 + -44));
            --self->field_4.field_4;
        }
    }
    exe::ParticleRecordArray_Resize(&self->field_4, 0);
}

// 4DDB40
void ParticleRecordContainer_ReleaseSink(Object_21* object) {
    letGo(object);
}

// 4DE290
void ParticleRecordContainer_Destroy(ParticleRecordContainer* self) {
    self->table = kTable_ParticleRecordContainer;
    exe::ParticleRecordContainer_ReleaseAll(self);
    auto* particleRecordArray = &self->field_4;
    exe::ParticleRecordArray_Resize(particleRecordArray, 0);
    exe::free(particleRecordArray->field_0);
}

// 4E7220
void SceneRecord_LoadCloudAreas(SceneRecord* self, SceneRecord* sceneRecord) {
    sceneRecord->field_C84 = 0;
    s32 value = 0;
    u32 local[16]{};
    for (;;) {
        exe::FormatString64(local, kText_Area_02d, value);
        auto* find = exe::ScenePropertyBag_Find(self, local);
        if (find && find->type == 6) {
            const s32 value_C = find->field_C;
            if (value_C != 0) {
                auto* find2 = exe::ScenePropertyBag_Find(value_C, kText_Num);
                if (find2->field_C != 0) {
                    const s32 value_C84 = sceneRecord->field_C84;
                    auto* object = as<Object_23>(advance(sceneRecord, value_C84 * 40 + 3208));
                    sceneRecord->field_C84 = value_C84 + 1;
                    auto* find3 = exe::ScenePropertyBag_Find(value_C, kText_BoxMinX);
                    const float x = find3->type != 0 ? floatOf(find3->field_C) : float(find3->field_C);
                    object->field_0 = x;
                    auto* find4 = exe::ScenePropertyBag_Find(value_C, kText_BoxMinY);
                    const float x2 = find4->type != 0 ? floatOf(find4->field_C) : float(find4->field_C);
                    object->field_4 = x2;
                    auto* find5 = exe::ScenePropertyBag_Find(value_C, kText_BoxMinZ);
                    const float x3 = find5->type != 0 ? floatOf(find5->field_C) : float(find5->field_C);
                    object->field_8 = x3;
                    auto* find6 = exe::ScenePropertyBag_Find(value_C, kText_BoxMaxX);
                    const float x4 = find6->type != 0 ? floatOf(find6->field_C) : float(find6->field_C);
                    object->field_C = x4;
                    auto* find7 = exe::ScenePropertyBag_Find(value_C, kText_BoxMaxY);
                    const float x5 = find7->type != 0 ? floatOf(find7->field_C) : float(find7->field_C);
                    object->field_10 = x5;
                    auto* find8 = exe::ScenePropertyBag_Find(value_C, kText_BoxMaxZ);
                    const float x6 = find8->type != 0 ? floatOf(find8->field_C) : float(find8->field_C);
                    object->field_14 = x6;
                    auto* find9 = exe::ScenePropertyBag_Find(value_C, kText_Num);
                    object->field_18 = find9->field_C;
                    auto* find10 = exe::ScenePropertyBag_Find(value_C, kText_SmallWeight);
                    const float x7 = find10->type != 0 ? floatOf(find10->field_C) : float(find10->field_C);
                    object->field_1C = x7;
                    auto* find11 = exe::ScenePropertyBag_Find(value_C, kText_MediumWeight);
                    const float x8 = find11->type != 0 ? floatOf(find11->field_C) : float(find11->field_C);
                    object->field_20 = x8;
                    auto* find12 = exe::ScenePropertyBag_Find(value_C, kText_BigWeight);
                    const float x9 = find12->type != 0 ? floatOf(find12->field_C) : float(find12->field_C);
                    object->field_24 = x9;
                }
            }
        }
        ++value;
        if (value >= 5) {
            exe::SceneRecord_ScatterClouds(sceneRecord);
            return;
        }
    }
}

// 4E8510
// to polish: long
void SceneRecord_ApplyPostEffectProperties(SceneRecord* self, s32 extra) {
    auto* find = exe::ScenePropertyBag_Find(self, kText_HDR);
    Object_24 local{};
    if (find->type == 6) {
        auto* find2 = exe::ScenePropertyBag_Find(self, kText_HDR);
        const s32 value_C = find2->field_C;
        local.field_0 = 0.2f;
        local.field_4 = 0.8f;
        local.field_14 = 0.0f;
        local.field_8 = 0.18f;
        local.field_18 = 1e+03f;
        local.field_C = 0.98f;
        local.field_1C = 3.0f;
        local.field_10 = 1.0f;
        local.field_20 = 1e+01f;
        local.field_24 = 0;
        local.field_28 = 1.0f;
        auto* find3 = exe::ScenePropertyBag_Find(value_C, kText_BrightPassTreshold);
        const float x = find3->type != 0 ? floatOf(find3->field_C) : float(find3->field_C);
        local.field_0 = x;
        auto* find4 = exe::ScenePropertyBag_Find(value_C, kText_BrightPassOffset);
        const float x2 = find4->type != 0 ? floatOf(find4->field_C) : float(find4->field_C);
        local.field_4 = x2;
        auto* find5 = exe::ScenePropertyBag_Find(value_C, kText_MiddleGray);
        const float x3 = find5->type != 0 ? floatOf(find5->field_C) : float(find5->field_C);
        local.field_8 = x3;
        auto* find6 = exe::ScenePropertyBag_Find(value_C, kText_AdaptationPercent);
        const float x4 = find6->type != 0 ? floatOf(find6->field_C) : float(find6->field_C);
        local.field_C = 1.0f - x4 / 1e+02f;
        auto* find7 = exe::ScenePropertyBag_Find(value_C, kText_BloomScale);
        const float x5 = find7->type != 0 ? floatOf(find7->field_C) : float(find7->field_C);
        local.field_10 = x5;
        auto* find8 = exe::ScenePropertyBag_Find(value_C, kText_MinLuminance);
        const float x6 = find8->type != 0 ? floatOf(find8->field_C) : float(find8->field_C);
        local.field_14 = x6;
        auto* find9 = exe::ScenePropertyBag_Find(value_C, kText_MaxLuminance);
        const float x7 = find9->type != 0 ? floatOf(find9->field_C) : float(find9->field_C);
        local.field_18 = x7;
        auto* find10 = exe::ScenePropertyBag_Find(value_C, kText_NewHDRParam1);
        const float x8 = find10->type != 0 ? floatOf(find10->field_C) : float(find10->field_C);
        auto* find11 = exe::ScenePropertyBag_Find(value_C, kText_NewHDRParam0);
        const float x9 = find11->type != 0 ? floatOf(find11->field_C) : float(find11->field_C);
        local.field_1C = x9;
        local.field_20 = x8;
        auto* find12 = exe::ScenePropertyBag_Find(value_C, kText_AntiBandingON);
        local.field_24 = part<u8>(find12->field_C, 0);
        auto* find13 = exe::ScenePropertyBag_Find(value_C, kText_ParticleLuminanceMul);
        const float x10 = find13->type != 0 ? floatOf(find13->field_C) : float(find13->field_C);
        local.field_28 = x10;
        exe::SceneRenderer_SetHdrParams(g_F8D39C, &local);
    }
    auto* find14 = exe::ScenePropertyBag_Find(self, kText_MotionBlur);
    if (find14->type == 6) {
        auto* find15 = exe::ScenePropertyBag_Find(self, kText_MotionBlur);
        const s32 value_C2 = find15->field_C;
        local.field_0 = 1.0f;
        local.field_4 = 0.5f;
        local.field_8 = 1e+02f;
        local.field_10 = 1e+02f;
        local.field_C = 6e+02f;
        local.field_14 = 0.0f;
        local.field_18 = 0.0f;
        local.field_1C = 0.0f;
        auto* find16 = exe::ScenePropertyBag_Find(value_C2, kText_MaxVelocity);
        const float x11 = find16->type != 0 ? floatOf(find16->field_C) : float(find16->field_C);
        local.field_0 = x11;
        auto* find17 = exe::ScenePropertyBag_Find(value_C2, kText_VelocityScale);
        const float x12 = find17->type != 0 ? floatOf(find17->field_C) : float(find17->field_C);
        local.field_4 = x12;
        auto* find18 = exe::ScenePropertyBag_Find(value_C2, kText_MinSpeed);
        const float x13 = find18->type != 0 ? floatOf(find18->field_C) : float(find18->field_C);
        local.field_8 = x13;
        auto* find19 = exe::ScenePropertyBag_Find(value_C2, kText_MaxBlur);
        const float x14 = find19->type != 0 ? floatOf(find19->field_C) : float(find19->field_C);
        local.field_10 = x14;
        auto* find20 = exe::ScenePropertyBag_Find(value_C2, kText_Divider);
        const float x15 = find20->type != 0 ? floatOf(find20->field_C) : float(find20->field_C);
        local.field_C = x15;
        exe::SceneRenderer_SetMotionBlurParams(g_F8D39C, &local);
    }
    auto* find21 = exe::ScenePropertyBag_Find(self, kText_UnderWaterWave);
    if (find21->type == 6) {
        auto* find22 = exe::ScenePropertyBag_Find(self, kText_UnderWaterWave);
        const s32 value_C3 = find22->field_C;
        local.field_0 = 4.0f;
        local.field_4 = 25.0f;
        local.field_10 = 2.7f;
        local.field_8 = 0.0f;
        local.field_14 = 22.0f;
        local.field_C = 0.01f;
        local.field_18 = 0.6f;
        local.field_1C = 0.01f;
        auto* find23 = exe::ScenePropertyBag_Find(value_C3, kText_HorizSpeed);
        const float x16 = find23->type != 0 ? floatOf(find23->field_C) : float(find23->field_C);
        local.field_0 = x16;
        auto* find24 = exe::ScenePropertyBag_Find(value_C3, kText_HorizScale);
        const float x17 = find24->type != 0 ? floatOf(find24->field_C) : float(find24->field_C);
        local.field_4 = x17;
        auto* find25 = exe::ScenePropertyBag_Find(value_C3, kText_HorizPhase);
        const float x18 = find25->type != 0 ? floatOf(find25->field_C) : float(find25->field_C);
        local.field_8 = x18;
        auto* find26 = exe::ScenePropertyBag_Find(value_C3, kText_HorizAmplitude);
        const float x19 = find26->type != 0 ? floatOf(find26->field_C) : float(find26->field_C);
        local.field_C = x19 / 1e+03f;
        auto* find27 = exe::ScenePropertyBag_Find(value_C3, kText_VertSpeed);
        const float x20 = find27->type != 0 ? floatOf(find27->field_C) : float(find27->field_C);
        local.field_10 = x20;
        auto* find28 = exe::ScenePropertyBag_Find(value_C3, kText_VertScale);
        const float x21 = find28->type != 0 ? floatOf(find28->field_C) : float(find28->field_C);
        local.field_14 = x21;
        auto* find29 = exe::ScenePropertyBag_Find(value_C3, kText_VertPhase);
        const float x22 = find29->type != 0 ? floatOf(find29->field_C) : float(find29->field_C);
        local.field_18 = x22;
        auto* find30 = exe::ScenePropertyBag_Find(value_C3, kText_VertAmplitude);
        const float x23 = find30->type != 0 ? floatOf(find30->field_C) : float(find30->field_C);
        local.field_1C = x23 / 1e+03f;
        exe::SceneRenderer_SetUnderwaterWaveParams(g_F8D39C, &local);
    }
    auto* find31 = exe::ScenePropertyBag_Find(self, kText_Colorize);
    if (find31->type == 6) {
        auto* find32 = exe::ScenePropertyBag_Find(self, kText_Colorize);
        const s32 value_C4 = find32->field_C;
        const s32 stringValue = exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(value_C4, kText_TextureName));
        String* string = pointer<String>(extra + 3108);
        s32 value{};
        if (stringValue == 0) {
            value = 0;
        }
        else {
            value = s32(std::strlen(as<char>(pointer<void>(stringValue))));
        }
        exe::NativeString_Resize(string, value, 0);
        auto* characters = string->characters.get();
        if (characters) std::memcpy(characters, pointer<void>(stringValue), u32(string->length));
        const s32 stringValue2 = exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(value_C4, kText_TextureNameUW));
        String* string2 = pointer<String>(extra + 3116);
        s32 value2{};
        if (stringValue2 == 0) {
            value2 = 0;
        }
        else {
            value2 = s32(std::strlen(as<char>(pointer<void>(stringValue2))));
        }
        exe::NativeString_Resize(string2, value2, 0);
        auto* characters2 = string2->characters.get();
        if (characters2) std::memcpy(characters2, pointer<void>(stringValue2), u32(string2->length));
        const s32 stringValue3 = exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(value_C4, kText_TextureNameOldFilm));
        String* string3 = pointer<String>(extra + 3124);
        s32 value3{};
        if (stringValue3 == 0) {
            value3 = 0;
        }
        else {
            value3 = s32(std::strlen(as<char>(pointer<void>(stringValue3))));
        }
        exe::NativeString_Resize(string3, value3, 0);
        auto* characters3 = string3->characters.get();
        if (characters3) std::memcpy(characters3, pointer<void>(stringValue3), u32(string3->length));
        const s32 stringValue4 = exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(value_C4, kText_TextureNameOldFilmUW));
        String* string4 = pointer<String>(extra + 3132);
        s32 value4{};
        if (stringValue4 == 0) {
            value4 = 0;
        }
        else {
            value4 = s32(std::strlen(as<char>(pointer<void>(stringValue4))));
        }
        exe::NativeString_Resize(string4, value4, 0);
        auto* characters4 = string4->characters.get();
        if (characters4) std::memcpy(characters4, pointer<void>(stringValue4), u32(string4->length));
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::BSP_SceneRecord_ScatterClouds), "auto_effects", "SceneRecord_ScatterClouds", GAME_MEMBER(SceneRecord_ScatterClouds)},
    {EXE_ROW(fn::session::gameMode), "auto_effects", "Game_GetEffectiveGameMode", GAME_MEMBER(Game_GetEffectiveGameMode)},
    {EXE_ROW(fn::other::BSP_LiveEffectReferences_Resize), "auto_effects", "LiveEffectReferences_Resize", GAME_MEMBER(LiveEffectReferences_Resize)},
    {EXE_ROW(fn::other::BSP_EffectHandleVector_PushBack), "auto_effects", "EffectHandleVector_PushBack", GAME_MEMBER(EffectHandleVector_PushBack)},
    {EXE_ROW(fn::other::BSP_EffectHandleVector_Resize), "auto_effects", "EffectHandleVector_Resize", GAME_MEMBER(EffectHandleVector_Resize)},
    {EXE_ROW(fn::effects::EffectManager_Construct), "auto_effects", "EffectManager_Construct", GAME_MEMBER(EffectManager_Construct)},
    {EXE_ROW(fn::effects::BSP_ParticleRecordArray_Resize), "auto_effects", "ParticleRecordArray_Resize", GAME_MEMBER(ParticleRecordArray_Resize)},
    {EXE_ROW(fn::effects::BSP_ParticleRecordContainer_ReleaseAll), "auto_effects", "ParticleRecordContainer_ReleaseAll", GAME_MEMBER(ParticleRecordContainer_ReleaseAll)},
    {EXE_ROW(fn::effects::ParticleRecordContainer_ReleaseSink), "auto_effects", "ParticleRecordContainer_ReleaseSink", GAME_STDCALL(ParticleRecordContainer_ReleaseSink)},
    {EXE_ROW(fn::effects::BSP_ParticleRecordContainer_Destroy), "auto_effects", "ParticleRecordContainer_Destroy", GAME_MEMBER(ParticleRecordContainer_Destroy)},
    {EXE_ROW(fn::ocean::BSP_SceneRecord_LoadCloudAreas), "auto_effects", "SceneRecord_LoadCloudAreas", GAME_REGISTERS(SceneRecord_LoadCloudAreas)},
    {EXE_ROW(fn::other::BSP_SceneRecord_ApplyPostEffectProperties), "auto_effects", "SceneRecord_ApplyPostEffectProperties", GAME_REGISTERS(SceneRecord_ApplyPostEffectProperties)},
};
extern "C" const x32::Fn k3a_004E7220 = GAME_REGISTERS(SceneRecord_LoadCloudAreas); extern "C" void k3_004E7220(x32::Cpu& c) { k3a_004E7220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004E8510 = GAME_REGISTERS(SceneRecord_ApplyPostEffectProperties); extern "C" void k3_004E8510(x32::Cpu& c) { k3a_004E8510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BA870 = GAME_MEMBER(SceneRecord_ScatterClouds); extern "C" void k3_004BA870(x32::Cpu& c) { k3a_004BA870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C9550 = GAME_MEMBER(LiveEffectReferences_Resize); extern "C" void k3_004C9550(x32::Cpu& c) { k3a_004C9550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CAF50 = GAME_MEMBER(EffectHandleVector_PushBack); extern "C" void k3_004CAF50(x32::Cpu& c) { k3a_004CAF50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CB160 = GAME_MEMBER(EffectHandleVector_Resize); extern "C" void k3_004CB160(x32::Cpu& c) { k3a_004CB160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004DC410 = GAME_MEMBER(ParticleRecordArray_Resize); extern "C" void k3_004DC410(x32::Cpu& c) { k3a_004DC410(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004DDA40 = GAME_MEMBER(ParticleRecordContainer_ReleaseAll); extern "C" void k3_004DDA40(x32::Cpu& c) { k3a_004DDA40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BCA50 = GAME_MEMBER(Game_GetEffectiveGameMode); extern "C" void k3_004BCA50(x32::Cpu& c) { k3a_004BCA50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
