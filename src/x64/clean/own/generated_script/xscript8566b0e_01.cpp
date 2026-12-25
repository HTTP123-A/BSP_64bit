// xscript8566b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8566b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript8566b0e {
namespace {
// 8566B0
s32 TorpedoClass_ReadLuaFields(TorpedoClass* self, LuaObject* luaObject) {
    EffectHandle effectHandle{};
    effectHandle.luaObject_0.address = addressOf(luaObject);
    auto* luaObject_0 = effectHandle.luaObject_0.get();
    exe::BombClass_ReadLuaFields(self, luaObject_0);
    struct { LuaObject part; u8 rest[12]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    self->axisY = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject_0, &luaObject2, kText_MaxWaterHitVel));
    exe::LuaObject_Destruct(&luaObject2, 0);
    self->field_E0 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject_0, &luaObject2, kText_MaxFall));
    exe::LuaObject_Destruct(&luaObject2, 0);
    self->field_E4 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject_0, &luaObject2, kText_WaterTravelSpeed));
    exe::LuaObject_Destruct(&luaObject2, 0);
    self->field_E8 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject_0, &luaObject2, kText_HeadingTurn));
    exe::LuaObject_Destruct(&luaObject2, 0);
    auto* acquire = exe::EffectHandle_Acquire(&effectHandle, exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject_0, &luaObject2, kText_WaterSplashEfx), 0), 1);
    auto* acquire2 = (*acquire).get();
    auto* child_D8 = self->field_D8.get();
    if (child_D8 != acquire2) {
        self->field_D8.address = addressOf(acquire2);
        hold(acquire2);
        if (child_D8 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_D8->field_4}) == 0) callVirtual(child_D8, 0);
    }
    auto* luaObject_02 = effectHandle.luaObject_0.get();
    LuaObject* result{};
    if (!luaObject_02) {
        result = luaObject_02;
    }
    else {
        result = call<LuaObject*>(imported(kImport_InterlockedDecrement), 0, {&luaObject_02->kind});
        if (!result) result = callVirtual<LuaObject*>(luaObject_02, 0);
        effectHandle.luaObject_0.address = 0;
    }
    exe::LuaObject_Destruct(&luaObject2, result);
    self->field_F0 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, &luaObject2, kText_HomingHorzTurnSpeed), 0);
    exe::LuaObject_Destruct(&luaObject2, 0);
    struct { LuaObject part; u8 rest[12]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    self->field_F4 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, &luaObject3, kText_HomingVertTurnSpeed), 0);
    return exe::LuaObject_Destruct(&luaObject3, 0);
}

// 858700
// to polish: 178 places without a name, block left with break, long
s32 EffectTraceLine_ReadLua(EffectTracer* self, LuaObject* luaObject) {
    struct { String part; u8 rest[612]; } string_{};
    String& string = string_.part;
    ParticleTexture* particleTexture{};
    do {
        exe::EffectComponent_ReadLuaBase(self, luaObject);
        at<float>(self, -108) = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 420), kText_Width), 0) * 0.5f;
        exe::LuaObject_Destruct(advance(&string, 420), 0);
        at<float>(self, -104) = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 100), kText_WidthSpeed), 0);
        exe::LuaObject_Destruct(advance(&string, 100), 0);
        at<float>(self, -100) = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 540), kText_WidthSpeedEnd), 0);
        exe::LuaObject_Destruct(advance(&string, 540), 0);
        auto* integerOrDefault = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 140), kText_MaxSegmentNum), 10);
        at<s32>(self, -96) = addressOf(integerOrDefault);
        exe::LuaObject_Destruct(advance(&string, 140), integerOrDefault);
        at<float>(self, -92) = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 380), kText_MinSegmentLength), 1.0f);
        exe::LuaObject_Destruct(advance(&string, 380), 0);
        at<float>(self, -88) = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 180), kText_SegmentLifeTime), 1.0f);
        exe::LuaObject_Destruct(advance(&string, 180), 0);
        auto* packedBgra = exe::LuaObject_ReadPackedBgra(exe::LuaObject_GetByName(luaObject, advance(&string, 500), kText_OuterColor), advance(&string, 32));
        at<s32>(self, -80) = packedBgra->table;
        exe::LuaObject_Destruct(advance(&string, 500), packedBgra);
        const bool booleanOrDefault = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 220), kText_AnimOnOff), 0);
        at<u8>(self, -124) = booleanOrDefault;
        exe::LuaObject_Destruct(advance(&string, 220), booleanOrDefault);
        const bool booleanOrDefault2 = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 60), kText_AnimLoop), 0);
        at<u8>(self, -123) = booleanOrDefault2;
        exe::LuaObject_Destruct(advance(&string, 60), booleanOrDefault2);
        auto* integerOrDefault2 = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 260), kText_AnimStartFrame), 0);
        at<s32>(self, -120) = addressOf(integerOrDefault2);
        exe::LuaObject_Destruct(advance(&string, 260), integerOrDefault2);
        auto* byName = exe::LuaObject_GetByName(luaObject, advance(&string, 580), kText_AnimEndFrame);
        auto* integerOrDefault3 = exe::LuaReference_GetIntegerOrDefault(byName, at<s32>(self, -120));
        at<s32>(self, -116) = addressOf(integerOrDefault3);
        exe::LuaObject_Destruct(advance(&string, 580), integerOrDefault3);
        at<float>(self, -112) = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 300), kText_AnimPlaySpeed), 0);
        exe::LuaObject_Destruct(advance(&string, 300), 0);
        const bool isString = exe::LuaObject_IsString(exe::LuaObject_GetByName(luaObject, advance(&string, 460), kText_TextureName));
        exe::LuaObject_Destruct(advance(&string, 460), isString);
        if (!isString) {
            auto* item = exe::TextureAtlas_FindItem(g_F8C26C, kText_cloud_snake_dds);
            const u32 value = at<s32>(self, -44);
            if (at<s32>(self, -48) == s32(value)) {
                const u32 value2 = value * 2 + 2;
                if (value2 > u32(at<s32>(self, -44))) {
                    at<s32>(self, -44) = value2;
                    auto* new_ = exe::operator_new((highProductUnsigned(value2, 4u) != 0u ? -1 : 0) | value2 * 4);
                    if (at<s32>(self, -52) != 0) {
                        for (u32 i = 0u; i < u32(at<s32>(self, -48)); ++i) new_[i].address = at<s32>(pointer<u8>(at<s32>(self, -52)), s32(i) * 4);
                        exe::free(at<s32>(self, -52));
                    }
                    at<s32>(self, -52) = addressOf(new_);
                }
            }
            at<s32>(pointer<u8>(at<s32>(self, -52)), at<s32>(self, -48) * 4) = addressOf(item);
            ++at<s32>(self, -48);
        }
        else {
            exe::LuaObject_Destruct(advance(&string, 340), exe::NativeString_Assign(advance(&string, 20), exe::LuaObject_GetString(exe::LuaObject_GetByName(luaObject, advance(&string, 340), kText_TextureName))));
            particleTexture = pointer<ParticleTexture>(at<s32>(&string, 24));
            if (!particleTexture) particleTexture = pointer<ParticleTexture>(game::exe::var::data::data_F87570);
            const s32 countFrames = exe::ParticleTexture_CountFrames(particleTexture, particleTexture);
            ParticleTexture* particleTexture2{};
            if (countFrames == 0) {
                auto* item2 = exe::TextureAtlas_FindItem(g_F8C26C, particleTexture);
                if (!item2) {
                    particleTexture2 = pointer<ParticleTexture>(at<s32>(&string, 24));
                    if (!particleTexture2) break;
                }
                else {
                    const u32 value3 = at<s32>(self, -44);
                    if (at<s32>(self, -48) == s32(value3)) {
                        const u32 value4 = value3 * 2 + 2;
                        if (value4 > u32(at<s32>(self, -44))) {
                            at<s32>(self, -44) = value4;
                            auto* new_2 = exe::operator_new((highProductUnsigned(value4, 4u) != 0u ? -1 : 0) | value4 * 4);
                            if (at<s32>(self, -52) != 0) {
                                for (u32 j = 0u; j < u32(at<s32>(self, -48)); ++j) new_2[j].address = at<s32>(pointer<u8>(at<s32>(self, -52)), s32(j) * 4);
                                exe::free(at<s32>(self, -52));
                            }
                            at<s32>(self, -52) = addressOf(new_2);
                        }
                    }
                    at<s32>(pointer<u8>(at<s32>(self, -52)), at<s32>(self, -48) * 4) = addressOf(item2);
                    ++at<s32>(self, -48);
                    particleTexture2 = pointer<ParticleTexture>(at<s32>(&string, 24));
                    if (!particleTexture2) break;
                }
            }
            else if (countFrames <= 0) {
                particleTexture2 = pointer<ParticleTexture>(at<s32>(&string, 24));
                if (!particleTexture2) break;
            }
            else {
                s32 value5 = 0;
                bool leave = false;
                u32 k{};
                do {
                    exe::ParticleTexture_ConstructFrameName(advance(&string, 8), particleTexture, value5);
                    ParticleTexture* particleTexture3 = pointer<ParticleTexture>(at<s32>(&string, 12));
                    if (!particleTexture3) particleTexture3 = pointer<ParticleTexture>(game::exe::var::data::data_F87570);
                    auto* item3 = exe::TextureAtlas_FindItem(g_F8C26C, particleTexture3);
                    at<s32>(&string, 16) = addressOf(item3);
                    if (!item3) {
                        leave = true;
                        break;
                    }
                    const u32 value6 = at<s32>(self, -44);
                    if (at<s32>(self, -48) == s32(value6)) {
                        const u32 value7 = value6 * 2 + 2;
                        if (value7 > u32(at<s32>(self, -44))) {
                            at<s32>(self, -44) = value7;
                            auto* new_3 = exe::operator_new((highProductUnsigned(value7, 4u) != 0u ? -1 : 0) | value7 * 4);
                            if (at<s32>(self, -52) != 0) {
                                for (k = 0u; k < u32(at<s32>(self, -48)); ++k) new_3[k].address = at<s32>(pointer<u8>(at<s32>(self, -52)), s32(k) * 4);
                                exe::free(at<s32>(self, -52));
                            }
                            item3 = pointer<LuaObject>(at<s32>(&string, 16));
                            at<s32>(self, -52) = addressOf(new_3);
                        }
                    }
                    at<s32>(pointer<u8>(at<s32>(self, -52)), at<s32>(self, -48) * 4) = addressOf(item3);
                    ++at<s32>(self, -48);
                    advance(&string, 8)->destroy();
                    ++value5;
                } while (value5 < countFrames);
                if (!leave) {
                    particleTexture2 = pointer<ParticleTexture>(at<s32>(&string, 24));
                    if (!particleTexture2) break;
                }
                else {
                    ParticleTexture* particleTexture4 = pointer<ParticleTexture>(at<s32>(&string, 12));
                    if (!particleTexture4) {
                        particleTexture2 = pointer<ParticleTexture>(at<s32>(&string, 24));
                        if (!particleTexture2) break;
                    }
                    else {
                        const s32 value8 = at<s32>(&string, 8) + 1;
                        auto* singleton = exe::SizedStoragePool_GetSingleton(particleTexture4);
                        exe::SizedStoragePool_ReturnBlock(singleton, singleton, particleTexture4, value8, 1);
                        particleTexture2 = pointer<ParticleTexture>(at<s32>(&string, 24));
                        if (!particleTexture2) break;
                    }
                }
            }
            const s32 value9 = at<s32>(&string, 20) + 1;
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(particleTexture2);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, particleTexture2, value9, 1);
        }
    } while (false);
    const bool booleanOrDefault3 = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 80), kText_ShowBullet), 0);
    at<u8>(self, -40) = booleanOrDefault3;
    exe::LuaObject_Destruct(advance(&string, 80), booleanOrDefault3);
    const bool isString2 = exe::LuaObject_IsString(exe::LuaObject_GetByName(luaObject, advance(&string, 120), kText_BulletTailTexture));
    exe::LuaObject_Destruct(advance(&string, 120), isString2);
    if (!isString2) {
        at<s32>(self, -36) = addressOf(exe::TextureAtlas_FindItem(g_F8C26C, kText_tr_bullet_dds));
    }
    else {
        auto* byName2 = exe::LuaObject_GetByName(luaObject, advance(&string, 160), kText_BulletTailTexture);
        auto* textureAtlas = g_F8C26C.get();
        auto* item4 = exe::TextureAtlas_FindItem(textureAtlas, exe::LuaObject_GetString(byName2));
        at<s32>(self, -36) = addressOf(item4);
        exe::LuaObject_Destruct(advance(&string, 160), item4);
    }
    const bool isString3 = exe::LuaObject_IsString(exe::LuaObject_GetByName(luaObject, advance(&string, 200), kText_BulletHeadTexture));
    exe::LuaObject_Destruct(advance(&string, 200), isString3);
    if (!isString3) {
        at<s32>(self, -32) = addressOf(exe::TextureAtlas_FindItem(g_F8C26C, kText_tr_glow_add_dds));
    }
    else {
        auto* byName3 = exe::LuaObject_GetByName(luaObject, advance(&string, 240), kText_BulletHeadTexture);
        auto* textureAtlas2 = g_F8C26C.get();
        auto* item5 = exe::TextureAtlas_FindItem(textureAtlas2, exe::LuaObject_GetString(byName3));
        at<s32>(self, -32) = addressOf(item5);
        exe::LuaObject_Destruct(advance(&string, 240), item5);
    }
    at<float>(self, -20) = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 280), kText_TailLength), 16.0f);
    exe::LuaObject_Destruct(advance(&string, 280), 0);
    at<float>(self, -16) = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 320), kText_HeadRadius), s32(floatBits(0.8f)));
    exe::LuaObject_Destruct(advance(&string, 320), 0);
    at<float>(self, -12) = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 360), kText_BulletLifeTime), 2.0f);
    exe::LuaObject_Destruct(advance(&string, 360), 0);
    at<float>(self, -8) = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 400), kText_BulletFadeBegin), s32(floatBits(1.6f)));
    exe::LuaObject_Destruct(advance(&string, 400), 0);
    at<float>(self, -4) = at<float>(self, -12) - at<float>(self, -8);
    const bool isNil = exe::LuaObject_IsNil(exe::LuaObject_GetByName(luaObject, advance(&string, 440), kText_TailColor));
    exe::LuaObject_Destruct(advance(&string, 440), isNil);
    if (!isNil) {
        auto* packedBgra2 = exe::LuaObject_ReadPackedBgra(exe::LuaObject_GetByName(luaObject, advance(&string, 480), kText_TailColor), advance(&string, 28));
        at<s32>(self, -28) = packedBgra2->table;
        exe::LuaObject_Destruct(advance(&string, 480), packedBgra2);
    }
    else {
        particleTexture = pointer<ParticleTexture>((((((((addressOf(particleTexture) & 0xFF00FFFFu) | 0xFF0000u) & 0xFFFF00FFu) | 0xFF00u) & 0xFFFFFF00u) | 0xFFu) & 0xFFFFFFu) | 0xFF000000u);
        at<s32>(self, -28) = addressOf(particleTexture);
    }
    const bool isNil2 = exe::LuaObject_IsNil(exe::LuaObject_GetByName(luaObject, advance(&string, 520), kText_HeadColor));
    exe::LuaObject_Destruct(advance(&string, 520), isNil2);
    if (!isNil2) {
        auto* packedBgra3 = exe::LuaObject_ReadPackedBgra(exe::LuaObject_GetByName(luaObject, advance(&string, 560), kText_HeadColor), advance(&string, 36));
        at<s32>(self, -24) = packedBgra3->table;
        exe::LuaObject_Destruct(advance(&string, 560), packedBgra3);
    }
    else {
        ParticleTexture* particleTexture5 = pointer<ParticleTexture>((((((((addressOf(particleTexture) & 0xFF00FFFFu) | 0xFF0000u) & 0xFFFF00FFu) | 0x8000u) & 0xFFFFFF00u) | 0x32u) & 0xFFFFFFu) | 0x87000000u);
        at<s32>(self, -24) = addressOf(particleTexture5);
    }
    at<float>(self, -84) = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 600), kText_UVTileLength), 1.0f);
    exe::LuaObject_Destruct(advance(&string, 600), 0);
    string.construct(pointer<char>(kText_pf43uf43ccuf44uf41_mvfm));
    at<s32>(self, -64) = callVirtual<s32>(g_F8D394.get(), 14, {&string});
    string.destroy();
    at<s32>(&string, 40) = at<s32>(self, -64);
    at<s32>(&string, 56) = 1;
    const s32 result = callVirtual<s32>(g_F8D394.get(), 16, {advance(&string, 40)});
    at<s32>(self, -60) = result;
    return result;
}

// 85F500
s32 WaterMineClass_ReadLuaFields(WaterMineClass* self, LuaObject* cls) {
    EffectHandle effectHandle{};
    effectHandle.luaObject_0.address = addressOf(cls);
    auto* luaObject_0 = effectHandle.luaObject_0.get();
    exe::BombClass_ReadLuaFields(self, luaObject_0);
    struct { LuaObject part; u8 rest[12]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    self->field_D8 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject_0, &luaObject, kText_V0RandomFactor));
    exe::LuaObject_Destruct(&luaObject, 0);
    self->field_DC = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject_0, &luaObject, kText_DiveSpeed));
    exe::LuaObject_Destruct(&luaObject, 0);
    auto* acquire = exe::EffectHandle_Acquire(&effectHandle, exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject_0, &luaObject, kText_WaterSplashEfx), 0), 1);
    auto* acquire2 = (*acquire).get();
    auto* child_E0 = self->field_E0.get();
    if (child_E0 != acquire2) {
        self->field_E0.address = addressOf(acquire2);
        hold(acquire2);
        if (child_E0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_E0->field_4}) == 0) callVirtual(child_E0, 0);
    }
    auto* luaObject_02 = effectHandle.luaObject_0.get();
    LuaObject* result{};
    if (!luaObject_02) {
        result = luaObject_02;
    }
    else {
        result = call<LuaObject*>(imported(kImport_InterlockedDecrement), 0, {&luaObject_02->kind});
        if (!result) result = callVirtual<LuaObject*>(luaObject_02, 0);
        effectHandle.luaObject_0.address = 0;
    }
    exe::LuaObject_Destruct(&luaObject, result);
    self->field_E4 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, &luaObject, kText_FloatingDepth), -3.0f);
    exe::LuaObject_Destruct(&luaObject, 0);
    struct { LuaObject part; u8 rest[12]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    self->field_E8 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, &luaObject2, kText_TriggerRadius), 5.0f);
    return exe::LuaObject_Destruct(&luaObject2, 0);
}

// 861C20
void FlagGridCC_SetCell(FlagGridCC* self, s32 column, s32 row, s32 value) {
    const s32 value2 = u8(value);
    if (u32(column) >= 97u || row >= 12) return;                          // memreview: the table has 12 rows of 97 cells; SetWeaponDirectorTargetEnable gives any number
    if (row >= 0) {
        at<u8>(self, row * 97 + column + 204) = u8(value2);
        return;
    }
    auto* object = as<Object_12>(&self->items_CC[column]);
    s32 value3 = 12;
    for (;;) {
        object->field_0 = u8(value2);
        object = advance(object, 97);
        const s32 value4 = value3 - 1;
        if (value3 == 1) return;
        value3 = value4;
    }
}

// 868BF0
void EffectComponent_ReadLuaBase(EffectComponent* self, LuaObject* luaObject) {
    struct { LuaObject part; u8 rest[12]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    const bool boolean = exe::LuaObject_GetBoolean(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_Autostart));
    self->atStart = boolean;
    exe::LuaObject_Destruct(&luaObject2, boolean);
    auto* integerOrDefault = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_Delay), 0);
    self->startStep.address = addressOf(integerOrDefault);
    exe::LuaObject_Destruct(&luaObject2, integerOrDefault);
    struct { LuaObject part; u8 rest[12]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    auto* byName = exe::LuaObject_GetByName(luaObject, &luaObject3, kText_NoFilterDist);
    self->range = exe::LuaReference_GetFloatOrDefault(byName, self->range);
    exe::LuaObject_Destruct(&luaObject3, 0);
}

// 868DE0
s32 EffectShake_ReadLua(EffectShake* self, LuaObject* luaObject) {
    exe::EffectComponent_ReadLuaBase(self, luaObject);
    struct { LuaObject part; u8 rest[12]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    const bool boolean = exe::LuaObject_GetBoolean(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_Persistent));
    self->field_20 = boolean;
    exe::LuaObject_Destruct(&luaObject2, boolean);
    self->field_24 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_Radius));
    exe::LuaObject_Destruct(&luaObject2, 0);
    struct { LuaObject part; u8 rest[12]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    self->field_28 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_Strength));
    return exe::LuaObject_Destruct(&luaObject3, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::TorpedoClass_ReadLuaFields), "auto_script", "TorpedoClass_ReadLuaFields", GAME_MEMBER(TorpedoClass_ReadLuaFields)},
    {EXE_ROW(fn::script::EffectTraceLine_ReadLua), "auto_script", "EffectTraceLine_ReadLua", GAME_MEMBER(EffectTraceLine_ReadLua)},
    {EXE_ROW(fn::script::WaterMineClass_ReadLuaFields), "auto_script", "WaterMineClass_ReadLuaFields", GAME_MEMBER(WaterMineClass_ReadLuaFields)},
    {EXE_ROW(fn::flagGridCC::setCell), "auto_script", "FlagGridCC_SetCell", GAME_MEMBER(FlagGridCC_SetCell)},
    {EXE_ROW(fn::script::BSP_EffectComponent_ReadLuaBase), "auto_script", "EffectComponent_ReadLuaBase", GAME_MEMBER(EffectComponent_ReadLuaBase)},
    {EXE_ROW(fn::script::EffectShake_ReadLua), "auto_script", "EffectShake_ReadLua", GAME_MEMBER(EffectShake_ReadLua)},
};
extern "C" const x32::Fn k3a_00868BF0 = GAME_MEMBER(EffectComponent_ReadLuaBase); extern "C" void k3_00868BF0(x32::Cpu& c) { k3a_00868BF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
