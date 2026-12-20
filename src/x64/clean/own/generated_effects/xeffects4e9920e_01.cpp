// xeffects4e9920e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xeffects4e9920e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffects4e9920e {
namespace {
// 4E9920
void SceneCloud_RegisterClass(SceneCloud* self) {
    auto* find = exe::ScenePropertyBag_Find(self, kText_CloudType);
    if (find) {
        const s32 type = find->type;
        if (type == 4 || type == 2) {
            String string{};
            exe::NativeString_Assign(&string, exe::SceneProperty_GetStringValue(find));
            exe::CloudClass_GetOrCreate(&string);
            string.destroy();
        }
    }
}

// 4E9E40
SceneEntity* SceneCloud_Instantiate(s32 extra, s32 arg1, s32 arg2, s32 arg3, u32) {
    auto* find = exe::ScenePropertyBag_Find(arg3, kText_CloudType);
    if (find) {
        const s32 type = find->type;
        if (type == 4 || type == 2) {
            String string{};
            exe::NativeString_Assign(&string, exe::SceneProperty_GetStringValue(find));
            exe::CloudClass_GetOrCreate(&string);
            string.destroy();
            String string2{};
            exe::NativeString_Assign(&string2, exe::SceneProperty_GetStringValue(find));
            auto* result = exe::function_47BBA0(exe::CloudClass_GetOrCreate(&string2));
            string2.destroy();
            callVirtual(result, 38, {arg1, g_E188A8->field_19CC, arg2});
            exe::SceneEntity_SetName(result, extra);
            return result;
        }
    }
    return nullptr;
}

// 4ECA30
// to polish: long
void SceneRecord_ReadWeatherFogAndCloudLights(SceneRecord* self, Object_7* record) {
    auto* find = exe::ScenePropertyBag_Find(self, kText_CloudsAffectedByWind);
    if (find->type == 3) {
        auto* find2 = exe::ScenePropertyBag_Find(self, kText_CloudsAffectedByWind);
        record->field_BEC = part<u8>(find2->field_C, 0);
    }
    if (exe::ScenePropertyBag_Find(self, kText_Rain)) {
        auto* find3 = exe::ScenePropertyBag_Find(self, kText_Rain);
        const s32 value_C = find3->field_C;
        if (value_C != 0) {
            auto* find4 = exe::ScenePropertyBag_Find(value_C, kText_IsRain);
            const s32 value = part<u8>(find4->field_C, 0);
            record->field_9F0 = u8(value);
            g_109FF08 = u8(value);
            auto* find5 = exe::ScenePropertyBag_Find(value_C, kText_RainDropNum);
            record->field_9F4 = find5->field_C;
            auto* find6 = exe::ScenePropertyBag_Find(value_C, kText_RainSpeed);
            const s32 value_C2 = find6->field_C;
            if (value_C2 != 0) {
                auto* find7 = exe::ScenePropertyBag_Find(value_C2, s32(game::exe::var::rdata::passName));
                const float x = find7->type != 0 ? floatOf(find7->field_C) : float(find7->field_C);
                record->field_9F8 = x;
                auto* find8 = exe::ScenePropertyBag_Find(value_C2, s32(game::exe::var::rdata::rdata_CE9A34));
                const float x2 = find8->type != 0 ? floatOf(find8->field_C) : float(find8->field_C);
                record->field_9FC = x2;
                auto* find9 = exe::ScenePropertyBag_Find(value_C2, s32(game::exe::var::rdata::rdata_CE9A30));
                const float x3 = find9->type != 0 ? floatOf(find9->field_C) : float(find9->field_C);
                record->field_A00 = x3;
            }
            if (exe::ScenePropertyBag_FindByCString_A(value_C, kText_RainColor) != 0) {
                auto* result = exe::ScenePropertyBag_FindByCString_B(value_C, kText_RainColor);
                const s32 value_C3 = result->field_C;
                auto* find10 = exe::ScenePropertyBag_Find(value_C3, s32(game::exe::var::rdata::rdata_CE60EC));
                record->field_A06 = part<u8>(find10->field_C, 0);
                auto* find11 = exe::ScenePropertyBag_Find(value_C3, s32(game::exe::var::rdata::rdata_CE60E8));
                record->field_A05 = part<u8>(find11->field_C, 0);
                auto* find12 = exe::ScenePropertyBag_Find(value_C3, s32(game::exe::var::rdata::rdata_CE60E4));
                record->field_A04 = part<u8>(find12->field_C, 0);
                auto* find13 = exe::ScenePropertyBag_Find(value_C3, s32(game::exe::var::rdata::rdata_CE608C));
                record->field_A07 = part<u8>(find13->field_C, 0);
            }
            if (exe::ScenePropertyBag_Find(value_C, kText_RainDropLengthMin)) {
                auto* find14 = exe::ScenePropertyBag_Find(value_C, kText_RainDropLengthMin);
                const float x4 = find14->type != 0 ? floatOf(find14->field_C) : float(find14->field_C);
                record->field_A08 = x4;
            }
            if (exe::ScenePropertyBag_Find(value_C, kText_RainDropLengthMax)) {
                auto* find15 = exe::ScenePropertyBag_Find(value_C, kText_RainDropLengthMax);
                const float x5 = find15->type != 0 ? floatOf(find15->field_C) : float(find15->field_C);
                record->field_A0C = x5;
            }
        }
    }
    if (exe::ScenePropertyBag_Find(self, kText_Fog)) {
        auto* find16 = exe::ScenePropertyBag_Find(self, kText_Fog);
        const s32 value_C4 = find16->field_C;
        if (value_C4 != 0) {
            auto* find17 = exe::ScenePropertyBag_Find(value_C4, kText_LinFogDistDensity);
            const float x6 = find17->type != 0 ? floatOf(find17->field_C) : float(find17->field_C);
            record->field_A60 = x6;
            auto* find18 = exe::ScenePropertyBag_Find(value_C4, kText_LinFogHeightDensity);
            const float x7 = find18->type != 0 ? floatOf(find18->field_C) : float(find18->field_C);
            record->field_A6C = x7;
            auto* find19 = exe::ScenePropertyBag_Find(value_C4, kText_LinFogDistStart);
            const float x8 = find19->type != 0 ? floatOf(find19->field_C) : float(find19->field_C);
            record->field_A64 = x8;
            auto* find20 = exe::ScenePropertyBag_Find(value_C4, kText_LinFogDistEnd);
            const float x9 = find20->type != 0 ? floatOf(find20->field_C) : float(find20->field_C);
            record->field_A68 = x9;
            auto* find21 = exe::ScenePropertyBag_Find(value_C4, kText_LinFogHeightEnd);
            const float x10 = find21->type != 0 ? floatOf(find21->field_C) : float(find21->field_C);
            record->field_A70 = x10;
            auto* find22 = exe::ScenePropertyBag_Find(value_C4, kText_LinFogUWHeightEnd);
            const float x11 = find22->type != 0 ? floatOf(find22->field_C) : float(find22->field_C);
            record->field_A74 = x11;
            if (exe::ScenePropertyBag_Find(value_C4, kText_ObjectRenderClip)) {
                auto* find23 = exe::ScenePropertyBag_Find(value_C4, kText_ObjectRenderClip);
                const float x12 = find23->type != 0 ? floatOf(find23->field_C) : float(find23->field_C);
                record->field_A78 = x12;
            }
            if (exe::ScenePropertyBag_Find(value_C4, kText_ReflectRenderClip)) {
                auto* find24 = exe::ScenePropertyBag_Find(value_C4, kText_ReflectRenderClip);
                const float x13 = find24->type != 0 ? floatOf(find24->field_C) : float(find24->field_C);
                record->field_A7C = x13;
            }
            if (exe::ScenePropertyBag_Find(value_C4, kText_ShadowRenderClip)) {
                auto* find25 = exe::ScenePropertyBag_Find(value_C4, kText_ShadowRenderClip);
                const float x14 = find25->type != 0 ? floatOf(find25->field_C) : float(find25->field_C);
                record->field_A84 = x14;
            }
            if (exe::ScenePropertyBag_Find(value_C4, kText_RefractRenderClip)) {
                auto* find26 = exe::ScenePropertyBag_Find(value_C4, kText_RefractRenderClip);
                const float x15 = find26->type != 0 ? floatOf(find26->field_C) : float(find26->field_C);
                record->field_A80 = x15;
            }
            if (exe::ScenePropertyBag_Find(value_C4, kText_xFoliageRenderClip)) {
                auto* find27 = exe::ScenePropertyBag_Find(value_C4, kText_xFoliageRenderClip);
                const float x16 = find27->type != 0 ? floatOf(find27->field_C) : float(find27->field_C);
                record->field_A88 = x16;
            }
            if (exe::ScenePropertyBag_Find(value_C4, kText_xFoliageLowResDist)) {
                auto* find28 = exe::ScenePropertyBag_Find(value_C4, kText_xFoliageLowResDist);
                const float x17 = find28->type != 0 ? floatOf(find28->field_C) : float(find28->field_C);
                record->field_A8C = x17;
            }
            auto* result2 = exe::ScenePropertyBag_FindByCString_B(value_C4, kText_FogColor);
            const s32 value_C5 = result2->field_C;
            if (value_C5 != 0) {
                auto* find29 = exe::ScenePropertyBag_Find(value_C5, s32(game::exe::var::rdata::rdata_CE60EC));
                const float x18 = find29->type != 0 ? floatOf(find29->field_C) : float(find29->field_C);
                auto* color = &record->field_A10;
                color->field_0 = x18;
                auto* find30 = exe::ScenePropertyBag_Find(value_C5, s32(game::exe::var::rdata::rdata_CE60E8));
                const float x19 = find30->type != 0 ? floatOf(find30->field_C) : float(find30->field_C);
                record->field_A10.field_4 = x19;
                auto* find31 = exe::ScenePropertyBag_Find(value_C5, s32(game::exe::var::rdata::rdata_CE60E4));
                const float x20 = find31->type != 0 ? floatOf(find31->field_C) : float(find31->field_C);
                record->field_A10.field_8 = x20;
                auto* find32 = exe::ScenePropertyBag_Find(value_C5, s32(game::exe::var::rdata::rdata_CE9304));
                const float x21 = find32->type != 0 ? floatOf(find32->field_C) : float(find32->field_C);
                color->field_0 *= x21;
                color->field_4 = x21 * color->field_4;
                color->field_8 *= x21;
                color->field_C = x21 * color->field_C;
                auto* find33 = exe::ScenePropertyBag_Find(value_C5, s32(game::exe::var::rdata::rdata_CE9304));
                const float x22 = find33->type != 0 ? floatOf(find33->field_C) : float(find33->field_C);
                record->field_A10.field_C = x22;
                if (g_F88A0C != 0) exe::Color_LinearizeRgbGamma22(color);
            }
            auto* result3 = exe::ScenePropertyBag_FindByCString_B(value_C4, kText_DirFogColor);
            const s32 value_C6 = result3->field_C;
            if (value_C6 != 0) {
                auto* result4 = exe::ScenePropertyBag_FindByCString_B(value_C6, kText_Right);
                Object_10 local{};
                local.items_0[0] = result4->field_C;
                auto* result5 = exe::ScenePropertyBag_FindByCString_B(value_C6, kText_Left);
                local.items_0[1] = result5->field_C;
                auto* result6 = exe::ScenePropertyBag_FindByCString_B(value_C6, kText_Front);
                local.items_0[2] = result6->field_C;
                auto* result7 = exe::ScenePropertyBag_FindByCString_B(value_C6, kText_Back);
                local.items_0[3] = result7->field_C;
                auto* object = &record->field_A28;
                s32 value2 = 0;
                for (;;) {
                    const s32 value_0 = local.items_0[value2];
                    auto* find34 = exe::ScenePropertyBag_Find(value_0, s32(game::exe::var::rdata::rdata_CE60EC));
                    const float x23 = find34->type != 0 ? floatOf(find34->field_C) : float(find34->field_C);
                    at<float>(object, -8) = x23;
                    auto* find35 = exe::ScenePropertyBag_Find(value_0, s32(game::exe::var::rdata::rdata_CE60E8));
                    const float x24 = find35->type != 0 ? floatOf(find35->field_C) : float(find35->field_C);
                    at<float>(object, -4) = x24;
                    auto* find36 = exe::ScenePropertyBag_Find(value_0, s32(game::exe::var::rdata::rdata_CE60E4));
                    const float x25 = find36->type != 0 ? floatOf(find36->field_C) : float(find36->field_C);
                    object->field_0 = x25;
                    auto* find37 = exe::ScenePropertyBag_Find(value_0, s32(game::exe::var::rdata::rdata_CE9304));
                    const float x26 = find37->type != 0 ? floatOf(find37->field_C) : float(find37->field_C);
                    ++value2;
                    auto* object2 = advance(object, 16);
                    at<float>(object2, -24) = x26 * at<float>(object, -8);
                    at<float>(object2, -20) = x26 * at<float>(object2, -20);
                    at<float>(object2, -16) = x26 * at<float>(object2, -16);
                    at<float>(object2, -12) = x26 * at<float>(object2, -12);
                    at<float>(object2, -12) = 1.0f;
                    if (value2 >= 4) break;
                    object = object2;
                }
            }
        }
    }
    if (exe::ScenePropertyBag_Find(self, kText_CloudLights)) {
        auto* find38 = exe::ScenePropertyBag_Find(self, kText_CloudLights);
        const s32 value_C7 = find38->field_C;
        if (value_C7 != 0) {
            auto* result8 = exe::ScenePropertyBag_FindByCString_B(value_C7, kText_Ambient);
            const s32 value_C8 = result8->field_C;
            if (value_C8 != 0) {
                auto* find39 = exe::ScenePropertyBag_Find(value_C8, s32(game::exe::var::rdata::rdata_CE60EC));
                const float x27 = find39->type != 0 ? floatOf(find39->field_C) : float(find39->field_C);
                auto* color2 = &record->field_1014;
                color2->field_0 = x27;
                auto* find40 = exe::ScenePropertyBag_Find(value_C8, s32(game::exe::var::rdata::rdata_CE60E8));
                const float x28 = find40->type != 0 ? floatOf(find40->field_C) : float(find40->field_C);
                record->field_1014.field_4 = x28;
                auto* find41 = exe::ScenePropertyBag_Find(value_C8, s32(game::exe::var::rdata::rdata_CE60E4));
                const float x29 = find41->type != 0 ? floatOf(find41->field_C) : float(find41->field_C);
                record->field_1014.field_8 = x29;
                if (g_F88A0C != 0) exe::Color_LinearizeRgbGamma22(color2);
            }
            auto* result9 = exe::ScenePropertyBag_FindByCString_B(value_C7, kText_Sun);
            const s32 value_C9 = result9->field_C;
            if (value_C9 != 0) {
                auto* find42 = exe::ScenePropertyBag_Find(value_C9, s32(game::exe::var::rdata::rdata_CE60EC));
                const float x30 = find42->type != 0 ? floatOf(find42->field_C) : float(find42->field_C);
                auto* color3 = &record->field_1024;
                color3->field_0 = x30;
                auto* find43 = exe::ScenePropertyBag_Find(value_C9, s32(game::exe::var::rdata::rdata_CE60E8));
                const float x31 = find43->type != 0 ? floatOf(find43->field_C) : float(find43->field_C);
                record->field_1024.field_4 = x31;
                auto* find44 = exe::ScenePropertyBag_Find(value_C9, s32(game::exe::var::rdata::rdata_CE60E4));
                const float x33 = find44->type != 0 ? floatOf(find44->field_C) : float(find44->field_C);
                record->field_1024.field_8 = x33;
                if (g_F88A0C != 0) exe::Color_LinearizeRgbGamma22(color3);
            }
            auto* result10 = exe::ScenePropertyBag_FindByCString_B(value_C7, kText_Bottom);
            const s32 value_C10 = result10->field_C;
            if (value_C10 != 0) {
                auto* find45 = exe::ScenePropertyBag_Find(value_C10, s32(game::exe::var::rdata::rdata_CE60EC));
                const float x34 = find45->type != 0 ? floatOf(find45->field_C) : float(find45->field_C);
                auto* color4 = &record->field_1034;
                color4->field_0 = x34;
                auto* find46 = exe::ScenePropertyBag_Find(value_C10, s32(game::exe::var::rdata::rdata_CE60E8));
                const float x35 = find46->type != 0 ? floatOf(find46->field_C) : float(find46->field_C);
                record->field_1034.field_4 = x35;
                auto* find47 = exe::ScenePropertyBag_Find(value_C10, s32(game::exe::var::rdata::rdata_CE60E4));
                const float x36 = find47->type != 0 ? floatOf(find47->field_C) : float(find47->field_C);
                record->field_1034.field_8 = x36;
                if (g_F88A0C != 0) exe::Color_LinearizeRgbGamma22(color4);
            }
        }
    }
}

// 4F0CC0
SceneUnit* Wreck_CreateFromScene(s32 extra, s32 arg1, s32 arg2, s32 arg3, u32) {
    auto* find = exe::ScenePropertyBag_Find(arg3, kText_WreckType);
    if (find) {
        const s32 type = find->type;
        if (type == 4 || type == 2) {
            String string{};
            exe::NativeString_Assign(&string, exe::SceneProperty_GetStringValue(find));
            auto* result = exe::function_47BB70(exe::WreckClass_GetOrCreateActivated(&string), 0);
            string.destroy();
            exe::SceneUnit_PlaceOrDefer(result, arg3, arg1, arg2);
            exe::SceneEntity_SetName(result, extra);
            return result;
        }
    }
    return nullptr;
}

// 53D300
Object_15* function_53D300(Object_13* self, s32 index) {
    checked::checkIndex<48>(self, index);
    return as<Object_15>(advance(self->inputManager_4.get(), s32(u32(index) * 48)));
}

// 53DC70
FreeCameraEffectEntry* FreeCameraEffectEntry_Construct(FreeCameraEffectEntry* self) {
    self->field_0 = kTable_FreeCameraEffectEntry;
    self->field_28 = 0.0f;
    self->field_2C.effect_0.address = 0;
    self->field_30 = 0;
    self->field_1C = g_F87574;
    self->field_20 = g_F87578;
    self->field_24 = g_F8757C;
    self->field_10 = self->field_1C;
    self->field_14 = self->field_20;
    self->field_18 = self->field_24;
    self->field_4 = self->field_10;
    self->field_8 = self->field_14;
    self->field_C = self->field_18;
    return self;
}

// 53E030
FreeCameraEffectEntry* FreeCameraEffectEntry_CopyConstruct(FreeCameraEffectEntry* self, FreeCameraEffectEntry* freeCameraEffectEntry) {
    self->field_0 = kTable_FreeCameraEffectEntry;
    self->field_4 = freeCameraEffectEntry->field_4;
    self->field_8 = freeCameraEffectEntry->field_8;
    self->field_C = freeCameraEffectEntry->field_C;
    self->field_10 = freeCameraEffectEntry->field_10;
    self->field_14 = freeCameraEffectEntry->field_14;
    self->field_18 = freeCameraEffectEntry->field_18;
    self->field_1C = freeCameraEffectEntry->field_1C;
    self->field_20 = freeCameraEffectEntry->field_20;
    self->field_24 = freeCameraEffectEntry->field_24;
    self->field_28 = freeCameraEffectEntry->field_28;
    self->field_2C.effect_0.address = 0;
    auto* effect_0 = freeCameraEffectEntry->field_2C.effect_0.get();
    if (effect_0) {
        self->field_2C.effect_0.address = addressOf(effect_0);
        hold(effect_0);
    }
    self->field_30 = freeCameraEffectEntry->field_30;
    return self;
}

// 53E0E0
void HudFreeCameraScreen_AcquireTestEffects(HudFreeCameraScreen* self) {
    String string{};
    string.construct(pointer<char>(kText__5InchExplosionArmour));
    EffectHandle effectHandle{};
    auto* acquireByName = exe::EffectHandle_AcquireByName(&effectHandle, &string, 1);
    auto* acquireByName2 = (*acquireByName).get();
    auto* child_28 = self->field_28.get();
    if (child_28 != acquireByName2) {
        self->field_28.address = addressOf(acquireByName2);
        hold(acquireByName2);
        if (child_28 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_28->field_4}) == 0) callVirtual(child_28, 0);
    }
    auto* child_0 = effectHandle.field_0.get();
    if (child_0) {
        letGo(child_0);
        effectHandle.field_0.address = 0;
    }
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText__5InchBulletTracer));
    EffectHandle effectHandle2{};
    auto* acquireByName3 = exe::EffectHandle_AcquireByName(&effectHandle2, &string2, 1);
    auto* acquireByName32 = (*acquireByName3).get();
    auto* child_24 = self->field_24.get();
    if (child_24 != acquireByName32) {
        self->field_24.address = addressOf(acquireByName32);
        hold(acquireByName32);
        if (child_24 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_24->field_4}) == 0) callVirtual(child_24, 0);
    }
    auto* child_02 = effectHandle2.field_0.get();
    if (child_02) {
        letGo(child_02);
        effectHandle2.field_0.address = 0;
    }
    string2.destroy();
    self->field_4 = 0.0f;
    self->field_C = 4.0f;
    self->field_8 = 0.1f;
    self->field_0 = 1e+03f;
    self->field_10 = 3e+02f;
    self->field_18 = 0;
    self->field_14 = 3e+01f;
}

// 53E850
void TMPL_List_Clear(Object_23* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::FreeCameraEffectEntry_Destruct(&child_0->field_8);
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
}

// 53E890
Object_25* function_53E890(Object_25* object, Object_25* object2, FreeCameraEffectEntry* freeCameraEffectEntry) {
    auto* allocate2 = as<Object_25>(allocate(60u));
    if (allocate2) allocate2->field_0.address = addressOf(object);
    auto* p = &allocate2->field_4;
    if (p) (*p).address = addressOf(object2);
    auto* freeCameraEffectEntry2 = &allocate2->field_8;
    if (freeCameraEffectEntry2) exe::FreeCameraEffectEntry_CopyConstruct(freeCameraEffectEntry2, freeCameraEffectEntry);
    return allocate2;
}

// 53EB10
Object_27* function_53EB10(Object_26* self, Object_27* object, s32 arg2, Object_28* object2) {
    checked::checkIteratorNode(arg2, addressOf(object2));
    auto* child_0 = object2->field_0.get();
    if (object2 != self->field_4.get()) {
        (*object2->field_4.get()).address = addressOf(child_0);
        object2->field_0->field_4.address = object2->field_4.address;
        exe::FreeCameraEffectEntry_Destruct(&object2->field_8);
        exe::free(object2);
        --self->field_8;
    }
    object->field_4.address = addressOf(child_0);
    object->field_0 = arg2;
    return object;
}

// 53EE00
void FreeCameraEffect_Update(FreeCameraEffect* self, float x1, Object_32* object) {
    if (self->field_28 > 0.0f) {
        const s32 value_20 = self->field_20;
        checked::checkIndex<48>(&self->field_4, value_20);
        exe::GuiText_SetLocalisedSource(self->guiText_0, 0, advance(self->field_4.inputManager_4.get(), s32(u32(value_20) * 48 + 28)), 1);
        callVirtual(self->guiText_0.get(), 13 /* SetVisible */, {1});
        self->field_28 -= x1;
    }
    else {
        callVirtual(self->guiText_0.get(), 13 /* SetVisible */, {0});
    }
    if (exe::InputAction_WasPressedThisFrame(101)) {
        if (self->field_28 > 0.0f) {
            auto* inputManager_42 = self->field_4.inputManager_4.get();
            u32 value{};
            if (!inputManager_42) {
                value = 0u;
            }
            else {
                const u32 value2 = (self->field_C - s32(addressOf(inputManager_42))) / 48;
                value = value2;
            }
            self->field_20 = u32(self->field_20 + 1) % value;
        }
        self->field_28 = 1.0f;
    }
    const s32 value_202 = self->field_20;
    checked::checkIndex<48>(&self->field_4, value_202);
    auto* object2 = &self->field_4;
    auto* inputManager_44 = object2->inputManager_4.get();
    s32 wasPressedThisFrame{};
    if (at<u8>(inputManager_44, s32(u32(value_202) * 48 + 24)) == 0) {
        auto* singleton = exe::InputManager_GetSingleton(inputManager_44);
        Object_37* object3 = pointer<Object_37>(singleton->field_4 + 4800);
        wasPressedThisFrame = object3->field_28 != 0 && object3->field_24 > 0.0f;
    }
    else {
        wasPressedThisFrame = exe::InputAction_WasPressedThisFrame(100);
    }
    const float x_24 = self->field_24;
    PointEffect pointEffect{};
    pointEffect.field_0 = x_24;
    if (x_24 > 0.0f) self->field_24 = pointEffect.field_0 - x1;
    if (u8(wasPressedThisFrame) == 0 || !(0.0f >= self->field_24)) return;
    auto* result = exe::function_53D300(object2, self->field_20);
    self->field_24 = result->field_8;
    FreeCameraEffectEntry freeCameraEffectEntry{};
    exe::FreeCameraEffectEntry_Construct(&freeCameraEffectEntry);
    const s32 value_203 = self->field_20;
    pointEffect.field_0 = object->field_30 - object->field_10;
    freeCameraEffectEntry.field_30 = value_203;
    pointEffect.field_4 = object->field_34 - object->field_14;
    pointEffect.field_8 = object->field_38 - object->field_18;
    const float x_0 = pointEffect.field_0;
    freeCameraEffectEntry.field_10 = x_0;
    const float x_4 = pointEffect.field_4;
    freeCameraEffectEntry.field_14 = x_4;
    const float x_8 = pointEffect.field_8;
    freeCameraEffectEntry.field_18 = x_8;
    freeCameraEffectEntry.field_C = x_8;
    freeCameraEffectEntry.field_4 = x_0;
    freeCameraEffectEntry.field_8 = x_4;
    auto* result2 = exe::function_53D300(object2, value_203);
    const s32 value_204 = self->field_20;
    pointEffect.field_8 = result2->field_0;
    const float x_82 = pointEffect.field_8;
    pointEffect.field_8 = object->field_20 * x_82;
    pointEffect.field_4 = object->field_24 * x_82;
    pointEffect.field_0 = x_82 * object->field_28;
    freeCameraEffectEntry.field_1C = pointEffect.field_8;
    freeCameraEffectEntry.field_20 = pointEffect.field_4;
    freeCameraEffectEntry.field_24 = pointEffect.field_0;
    auto* result3 = exe::function_53D300(object2, value_204);
    const s32 value_205 = self->field_20;
    freeCameraEffectEntry.field_28 = result3->field_C;
    auto* result4 = exe::function_53D300(object2, value_205);
    if (result4->field_24) {
        Matrix matrix{};
        matrix.field_4 = 0.0f;
        matrix.field_8 = 0.0f;
        matrix.w0 = 0.0f;
        matrix.up = 0.0f;
        matrix.field_18 = 0.0f;
        matrix.w1 = 0.0f;
        matrix.w2 = 0.0f;
        matrix.place = 0.0f;
        matrix.field_34 = 0.0f;
        matrix.field_38 = 0.0f;
        matrix.forward = object->field_20;
        matrix.field_24 = object->field_24;
        const float x_28 = object->field_28;
        matrix.row = 1.0f;
        matrix.field_14 = 1.0f;
        matrix.one = 1.0f;
        matrix.field_28 = x_28;
        exe::Matrix_OrthonormalizeBasisRows(&matrix);
        const s32 value_206 = self->field_20;
        matrix.place = freeCameraEffectEntry.field_10;
        matrix.field_34 = freeCameraEffectEntry.field_14;
        matrix.field_38 = freeCameraEffectEntry.field_18;
        const s32 value_19EC = g_E188A8->field_19EC;
        auto* result5 = exe::function_53D300(object2, value_206);
        Object_33 local{};
        local.field_0.address = 0;
        auto* child_24 = result5->field_24.get();
        if (child_24) {
            local.field_0.address = addressOf(child_24);
            hold(child_24);
        }
        exe::RetainedReference_Assign(&freeCameraEffectEntry.field_2C, exe::PointEffect_CreateFromMatrix(&pointEffect, value_19EC, local.field_0, local.field_4, local.field_8, 0));
        const s32 value_0 = bitsOf(pointEffect.field_0);
        if (value_0 != 0) {
            letGo(pointer<void>(value_0));
            pointEffect.field_0 = 0.0f;
        }
        auto* effect_0 = freeCameraEffectEntry.field_2C.effect_0.get();
        if (effect_0) exe::Effect_UpdateChildren(effect_0, 0, g_E188A8->field_19FC);
    }
    auto* child_18 = self->field_18.get();
    auto* result6 = exe::function_53E890(child_18, child_18->field_4, &freeCameraEffectEntry);
    exe::function_53E930(&self->field_14, 1);
    child_18->field_4.address = addressOf(result6);
    result6->field_4->field_0.address = addressOf(result6);
    exe::FreeCameraEffectEntry_Destruct(&freeCameraEffectEntry);
}

// ---- functions whose arguments come in registers
void enter_4E9E40(Cpu& c) { enterPrivate(c, 4, [&] { return SceneCloud_Instantiate(incoming<s32>(c.edx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<s32>(c, 2), incomingArgument<u32>(c, 3)); }); }
void enter_4F0CC0(Cpu& c) { enterPrivate(c, 4, [&] { return Wreck_CreateFromScene(incoming<s32>(c.edx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<s32>(c, 2), incomingArgument<u32>(c, 3)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::BSP_SceneCloud_RegisterClass), "auto_effects", "SceneCloud_RegisterClass", GAME_MEMBER(SceneCloud_RegisterClass)},
    {s32(game::exe::fn::ocean::BSP_SceneCloud_Instantiate), "auto_effects", "SceneCloud_Instantiate", enter_4E9E40},
    {EXE_ROW(fn::render::BSP_SceneRecord_ReadWeatherFogAndCloudLights), "auto_effects", "SceneRecord_ReadWeatherFogAndCloudLights", GAME_REGISTERS(SceneRecord_ReadWeatherFogAndCloudLights)},
    {s32(game::exe::fn::other::BSP_Wreck_CreateFromScene), "auto_effects", "Wreck_CreateFromScene", enter_4F0CC0},
    {EXE_ROW(fn::effects::fn_53D300), "auto_effects", "function_53D300", GAME_MEMBER(function_53D300)},
    {EXE_ROW(fn::camera::BSP_FreeCameraEffectEntry_Construct), "auto_effects", "FreeCameraEffectEntry_Construct", GAME_MEMBER(FreeCameraEffectEntry_Construct)},
    {EXE_ROW(fn::camera::BSP_FreeCameraEffectEntry_CopyConstruct), "auto_effects", "FreeCameraEffectEntry_CopyConstruct", GAME_MEMBER(FreeCameraEffectEntry_CopyConstruct)},
    {EXE_ROW(fn::camera::BSP_HudFreeCameraScreen_AcquireTestEffects), "auto_effects", "HudFreeCameraScreen_AcquireTestEffects", GAME_MEMBER(HudFreeCameraScreen_AcquireTestEffects)},
    {EXE_ROW(fn::other::TMPL_List_Clear_0053e850), "auto_effects", "TMPL_List_Clear", GAME_MEMBER(TMPL_List_Clear)},
    {EXE_ROW(fn::effects::fn_53E890), "auto_effects", "function_53E890", GAME_STDCALL(function_53E890)},
    {EXE_ROW(fn::effects::fn_53EB10), "auto_effects", "function_53EB10", GAME_MEMBER(function_53EB10)},
    {EXE_ROW(fn::camera::BSP_FreeCameraEffect_Update), "auto_effects", "FreeCameraEffect_Update", GAME_MEMBER(FreeCameraEffect_Update)},
};
extern "C" const x32::Fn k3a_004ECA30 = GAME_REGISTERS(SceneRecord_ReadWeatherFogAndCloudLights); extern "C" void k3_004ECA30(x32::Cpu& c) { k3a_004ECA30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0053EE00 = GAME_MEMBER(FreeCameraEffect_Update); extern "C" void k3_0053EE00(x32::Cpu& c) { k3a_0053EE00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0053D300 = GAME_MEMBER(function_53D300); extern "C" void k3_0053D300(x32::Cpu& c) { k3a_0053D300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0053E030 = GAME_MEMBER(FreeCameraEffectEntry_CopyConstruct); extern "C" void k3_0053E030(x32::Cpu& c) { k3a_0053E030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0053E0E0 = GAME_MEMBER(HudFreeCameraScreen_AcquireTestEffects); extern "C" void k3_0053E0E0(x32::Cpu& c) { k3a_0053E0E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0053E850 = GAME_MEMBER(TMPL_List_Clear); extern "C" void k3_0053E850(x32::Cpu& c) { k3a_0053E850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0053E890 = GAME_STDCALL(function_53E890); extern "C" void k3_0053E890(x32::Cpu& c) { k3a_0053E890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0053EB10 = GAME_MEMBER(function_53EB10); extern "C" void k3_0053EB10(x32::Cpu& c) { k3a_0053EB10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0053DC70 = GAME_MEMBER(FreeCameraEffectEntry_Construct); extern "C" void k3_0053DC70(x32::Cpu& c) { k3a_0053DC70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
