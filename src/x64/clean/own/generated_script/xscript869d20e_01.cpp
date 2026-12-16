// xscript869d20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript869d20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscript869d20e {
namespace {
// 869D20
void Effects_ClearLuaTable() {
    exe::LuaMachine_RunString(g_E188A8->field_1A08->luaMachine_4, kText_Effects_nil, 0, 0, 2);
}

// 869E40
void TracerParameterCurve_LoadLua(LuaObject* luaObject, Ref<TracerParameterCurve>* to, float x3) {
    auto* to2 = (*to).get();
    if (!to2) {
        auto* allocate2 = as<TracerParameterCurve>(allocate(28u));
        if (!allocate2) {
            to2 = nullptr;
        }
        else {
            to2 = exe::TracerParameterCurve_Construct(allocate2);
        }
        (*to).address = addressOf(to2);
    }
    LuaObject luaObject5{};
    exe::LuaObject_Construct(&luaObject5);
    LuaObject luaObject4{};
    exe::LuaObject_Construct(&luaObject4);
    LuaObject luaObject2{};
    exe::LuaObject_GetByIndex(luaObject, &luaObject2, 1);
    char* isNil = pointer<char>(exe::LuaObject_IsNil(&luaObject2));
    s32 value = 1;
    LuaObject luaObject3{};
    while (u8(addressOf(isNil)) == 0) {
        const float number = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject2, &luaObject3, 1));
        exe::LuaObject_Destruct(&luaObject3, 0);
        const float number2 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject2, &luaObject3, 2));
        exe::LuaObject_Destruct(&luaObject3, 0);
        exe::LuaObject_Destruct(&luaObject2, exe::TracerParameterCurve_AppendPoint(to2, number * x3, number2));
        ++value;
        exe::LuaObject_GetByIndex(luaObject, &luaObject2, value);
        isNil = pointer<char>(exe::LuaObject_IsNil(&luaObject2));
    }
    exe::LuaObject_Destruct(&luaObject5, exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_Destruct(&luaObject2, isNil)));
}

// 869FD0
// to polish: 8 places without a name
char* EffectLight_ReadLua(EffectLight* self, LuaObject* luaObject) {
    exe::EffectComponent_ReadLuaBase(self, luaObject);
    LuaObject luaObject2{};
    self->field_20 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_Duration), 2.0f);
    exe::LuaObject_Destruct(&luaObject2, 0);
    self->field_24 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_Radius), 1e+01f);
    exe::LuaObject_Destruct(&luaObject2, 0);
    LuaObject luaObject4{};
    auto* byName = exe::LuaObject_GetByName(luaObject, &luaObject4, kText_DiffuseColor);
    Object_6 local{};
    local.field_0 = 0.0f;
    local.field_4 = 1.0f;
    local.field_8 = 0.0f;
    local.field_C = 1.0f;
    auto* vector4OrDefault = exe::LuaObject_GetVector4OrDefault(byName, &luaObject2, &local);
    self->field_28.address = at<s32>(vector4OrDefault, 0);
    self->field_2C = at<s32>(vector4OrDefault, 4);
    self->field_30 = at<s32>(vector4OrDefault, 8);
    self->field_34 = at<s32>(vector4OrDefault, 12);
    exe::LuaObject_Destruct(&luaObject4, vector4OrDefault);
    LuaObject luaObject5{};
    auto* byName2 = exe::LuaObject_GetByName(luaObject, &luaObject5, kText_SpecularColor);
    Object_6 local2{};
    local2.field_0 = 0.0f;
    local2.field_4 = 0.0f;
    local2.field_8 = 1.0f;
    local2.field_C = 1.0f;
    LuaObject luaObject3{};
    auto* vector4OrDefault2 = exe::LuaObject_GetVector4OrDefault(byName2, &luaObject3, &local2);
    self->field_38.address = at<s32>(vector4OrDefault2, 0);
    self->field_3C = at<s32>(vector4OrDefault2, 4);
    self->field_40 = at<s32>(vector4OrDefault2, 8);
    self->field_44 = at<s32>(vector4OrDefault2, 12);
    return exe::LuaObject_Destruct(&luaObject5, vector4OrDefault2);
}

// 86B2B0
// to polish: 28 places without a name
void EffectWaterdrops_ReadLua(EffectWaterdrops* self, LuaObject* luaObject) {
    exe::EffectComponent_ReadLuaBase(self, luaObject);
    struct { String part; u8 rest[40]; } string_{};
    String& string = string_.part;
    self->field_20 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 8), kText_MinLifeTime), 0.5f);
    exe::LuaObject_Destruct(advance(&string, 8), 0);
    self->field_24 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 8), kText_MaxLifeTime), 4.0f);
    exe::LuaObject_Destruct(advance(&string, 8), 0);
    self->field_28 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 8), kText_MinSize), s32(floatBits(0.1f)));
    exe::LuaObject_Destruct(advance(&string, 8), 0);
    self->field_2C = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 8), kText_MaxSize), 0.25f);
    exe::LuaObject_Destruct(advance(&string, 8), 0);
    self->field_30 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 8), kText_Gravity), s32(floatBits(0.95f)));
    exe::LuaObject_Destruct(advance(&string, 8), 0);
    self->field_34 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 8), kText_Radius), 1e+01f);
    exe::LuaObject_Destruct(advance(&string, 8), 0);
    self->field_38 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 8), kText_Range), 1e+01f);
    exe::LuaObject_Destruct(advance(&string, 8), 0);
    self->field_3C = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 8), kText_StickyPercent), 1e+01f);
    exe::LuaObject_Destruct(advance(&string, 8), 0);
    const bool booleanOrDefault = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 8), kText_ApplyAtBottomOnly), 0);
    self->field_40 = booleanOrDefault;
    exe::LuaObject_Destruct(advance(&string, 8), booleanOrDefault);
    const bool booleanOrDefault2 = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 8), kText_StartTopOffScreen), 0);
    self->field_41 = booleanOrDefault2;
    exe::LuaObject_Destruct(advance(&string, 8), booleanOrDefault2);
    const bool booleanOrDefault3 = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 8), kText_ApplyAtTopOnly), 0);
    self->field_42 = booleanOrDefault3;
    exe::LuaObject_Destruct(advance(&string, 8), booleanOrDefault3);
    const bool booleanOrDefault4 = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 8), kText_NoCameraMove), 0);
    self->field_43 = booleanOrDefault4;
    exe::LuaObject_Destruct(advance(&string, 8), booleanOrDefault4);
    auto* integerOrDefault = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 8), kText_WaterdropCount), 50);
    self->field_44.address = addressOf(integerOrDefault);
    exe::LuaObject_Destruct(advance(&string, 8), integerOrDefault);
    exe::LuaObject_Destruct(advance(&string, 28), exe::LuaObject_ConstructStringOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 28), kText_Texture), -1, &string, kText_white_tga));
    self->field_48 = callVirtual<s32>(g_F8D394.get(), 25, {&string, 0});
    string.destroy();
}

// 86C240
// to polish: 91 places without a name, long
char* EffectFlare_ReadLua(EffectFlare* self, LuaObject* luaObject) {
    exe::EffectComponent_ReadLuaBase(self, luaObject);
    struct { LuaObject part; u8 rest[60]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_GetByName(luaObject, advance(&luaObject3, 124), kText_ElementTable);
    const bool booleanOrDefault = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(luaObject, advance(&luaObject3, 84), kText_FarPlaneClip), 1);
    self->field_20 = booleanOrDefault;
    exe::LuaObject_Destruct(advance(&luaObject3, 84), booleanOrDefault);
    exe::LuaObject_Construct(advance(&luaObject3, 152));
    LuaObject luaObject2{};
    exe::LuaObject_Construct(&luaObject2);
    self->field_24 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&luaObject3, 84), kText_Lifetime), 0);
    exe::LuaObject_Destruct(advance(&luaObject3, 84), 0);
    auto* object = &self->flares;
    luaObject3.accuracy40percentRange.address = addressOf(object);
    exe::NativeDwordVector_ResizeZeroFill(object, 0);
    exe::LuaObject_IterateFirst(advance(&luaObject3, 124), advance(&luaObject3, 152), &luaObject2);
    char* isUnbound = pointer<char>(exe::LuaObject_IsUnbound(&luaObject2));
    String string{};
    SizedStoragePool* sizedStoragePool{};
    s32 value{};
    SizedStoragePool* singleton{};
    char* p{};
    SizedStoragePool* sizedStoragePool2{};
    SizedStoragePool* singleton2{};
    SizedStoragePool* sizedStoragePool3{};
    SizedStoragePool* sizedStoragePool4{};
    char* allocateBlock{};
    SizedStoragePool* sizedStoragePool5{};
    char* p2{};
    s32 string2{};
    SizedStoragePool* sizedStoragePool6{};
    SizedStoragePool* singleton3{};
    SizedStoragePool* sizedStoragePool7{};
    char* memcpy{};
    char* p3{};
    while (u8(addressOf(isUnbound)) == 0) {
        auto* allocate2 = as<Object_13>(allocate(96u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            exe::function_BF7CD1(advance(allocate2, 72), 8, 2, kFunction_NativeStringHeader_InitializeEmpty, kFunction_NativeString_DestroyStorage);
        }
        auto* byName = exe::LuaObject_GetByName(exe::LuaObject_GetByName(&luaObject2, advance(&luaObject3, 64), kText_Scale), advance(&luaObject3, 20), s32(game::exe::var::rdata::rdata_CE9A34));
        const float number = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(exe::LuaObject_GetByName(&luaObject2, advance(&luaObject3, 104), kText_Scale), &luaObject3, s32(game::exe::var::rdata::passName)));
        const float number2 = exe::LuaObject_GetNumber(byName);
        allocate2->field_8 = number;
        allocate2->field_C = number2;
        exe::LuaObject_Destruct(advance(&luaObject3, 64), exe::LuaObject_Destruct(advance(&luaObject3, 20), exe::LuaObject_Destruct(advance(&luaObject3, 104), exe::LuaObject_Destruct(&luaObject3, 0))));
        allocate2->field_10 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&luaObject2, advance(&luaObject3, 64), kText_Rotation));
        exe::LuaObject_Destruct(advance(&luaObject3, 64), 0);
        auto* packedBgra = exe::LuaObject_ReadPackedBgra(exe::LuaObject_GetByName(&luaObject2, advance(&luaObject3, 64), kText_Color), &luaObject3.unique);
        allocate2->field_18.address = at<s32>(packedBgra, 0);
        exe::LuaObject_Destruct(advance(&luaObject3, 64), packedBgra);
        exe::LuaObject_GetByName(&luaObject2, advance(&luaObject3, 84), kText_Color2);
        if (exe::LuaObject_IsNil(advance(&luaObject3, 84)) == 0) {
            auto* packedBgra2 = exe::LuaObject_ReadPackedBgra(advance(&luaObject3, 84), &luaObject3.field_90);
            allocate2->field_1C.address = at<s32>(packedBgra2, 0);
        }
        else {
            allocate2->field_1C.address = allocate2->field_18.address;
        }
        s32 value2 = 0;
        for (;;) {
            value = value2 + 1;
            exe::sprintf(&luaObject3.field_AC, kText_TextureName_d, value);
            exe::LuaObject_GetByName(&luaObject2, &luaObject3, &luaObject3.field_AC);
            if (exe::LuaObject_IsNil(&luaObject3) != 0 && value2 == 0) {
                exe::LuaObject_Destruct(advance(&luaObject3, 64), exe::LuaObject_Assign(&luaObject3, exe::LuaObject_GetByName(&luaObject2, advance(&luaObject3, 64), kText_TextureName)));
            }
            if (exe::LuaObject_IsNil(&luaObject3) == 0) {
                string2 = exe::LuaObject_GetString(&luaObject3);
                if (string2 == 0) {
                    sizedStoragePool4 = nullptr;
                }
                else {
                    sizedStoragePool4 = pointer<SizedStoragePool>(s32(std::strlen(as<char>(pointer<void>(string2)))));
                }
                sizedStoragePool3 = pointer<SizedStoragePool>(at<s32>(allocate2, value2 * 8 + 72));
                if (sizedStoragePool4 != sizedStoragePool3) {
                    if (!sizedStoragePool4) {
                        p = pointer<char>(at<s32>(allocate2, value2 * 8 + 76));
                        if (p) {
                            sizedStoragePool2 = advance(sizedStoragePool3, 1);
                            singleton2 = exe::SizedStoragePool_GetSingleton(sizedStoragePool2);
                            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, p, sizedStoragePool2, 1);
                        }
                        at<s32>(allocate2, value2 * 8 + 76) = 0;
                        at<s32>(allocate2, value2 * 8 + 72) = 0;
                    }
                    else {
                        allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool3), advance(sizedStoragePool4, 1), 1);
                        sizedStoragePool5 = pointer<SizedStoragePool>(at<s32>(allocate2, value2 * 8 + 72));
                        p2 = pointer<char>(at<s32>(allocate2, value2 * 8 + 76));
                        if (p2) {
                            sizedStoragePool6 = advance(sizedStoragePool5, 1);
                            singleton3 = exe::SizedStoragePool_GetSingleton(sizedStoragePool6);
                            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, p2, sizedStoragePool6, 1);
                        }
                        at<s32>(allocate2, value2 * 8 + 76) = addressOf(allocateBlock);
                        at<s32>(allocate2, value2 * 8 + 72) = addressOf(sizedStoragePool4);
                        allocateBlock[s32(addressOf(sizedStoragePool4))] = 0;
                    }
                }
                memcpy = pointer<char>(at<s32>(allocate2, value2 * 8 + 76));
                if (memcpy) memcpy = as<char>(std::memcpy(memcpy, pointer<void>(string2), u32(at<s32>(allocate2, value2 * 8 + 72))));
            }
            else {
                sizedStoragePool7 = pointer<SizedStoragePool>(at<s32>(allocate2, value2 * 8 + 72));
                if (sizedStoragePool7) {
                    p3 = pointer<char>(at<s32>(allocate2, value2 * 8 + 76));
                    if (p3) {
                        sizedStoragePool = advance(sizedStoragePool7, 1);
                        singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                        exe::SizedStoragePool_ReturnBlock(singleton, singleton, p3, sizedStoragePool, 1);
                    }
                    at<s32>(allocate2, value2 * 8 + 76) = 0;
                    at<s32>(allocate2, value2 * 8 + 72) = 0;
                }
                memcpy = pointer<char>(at<s32>(allocate2, value2 * 8 + 76));
                if (memcpy) memcpy = as<char>(std::memcpy(memcpy, pointer<void>(game::exe::var::strings::empty), u32(at<s32>(allocate2, value2 * 8 + 72))));
            }
            exe::LuaObject_Destruct(&luaObject3, memcpy);
            if (value >= 2) break;
            value2 = value;
        }
        const s32 string3 = exe::LuaObject_GetString(exe::LuaObject_GetByName(&luaObject2, advance(&luaObject3, 64), kText_State));
        string.length = 0;
        string.characters.address = 0;
        auto* resize = exe::NativeString_Resize(&string, s32(std::strlen(as<char>(pointer<void>(string3)))), 1);
        auto* characters = string.characters.get();
        if (characters) resize = as<char>(std::memcpy(characters, pointer<void>(string3), u32(string.length + 1)));
        exe::LuaObject_Destruct(advance(&luaObject3, 64), resize);
        if (characters) {
            if (exe::stricmp(characters, kText_WORLDSPACE) == 0) {
                allocate2->field_0 = 0;
            }
            else if (exe::stricmp(characters, kText_SCREENSPACE) == 0) {
                allocate2->field_0 = 1;
                allocate2->field_14 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&luaObject2, advance(&luaObject3, 20), kText_Distance));
                exe::LuaObject_Destruct(advance(&luaObject3, 20), 0);
            }
            else if (exe::stricmp(characters, kText_FOREGROUNDSPRITE) == 0) allocate2->field_0 = 2;
        }
        const bool booleanOrDefault2 = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(&luaObject2, advance(&luaObject3, 20), kText_ScaleBlow), 0);
        allocate2->field_4 = booleanOrDefault2;
        exe::LuaObject_Destruct(advance(&luaObject3, 20), booleanOrDefault2);
        const bool isTable = exe::LuaObject_IsTable(exe::LuaObject_GetByName(&luaObject2, advance(&luaObject3, 20), kText_ScaleSpeed));
        exe::LuaObject_Destruct(advance(&luaObject3, 20), isTable);
        if (!isTable) {
            allocate2->field_24 = 0.0f;
            allocate2->field_28 = 0.0f;
        }
        else {
            auto* byName2 = exe::LuaObject_GetByName(exe::LuaObject_GetByName(&luaObject2, advance(&luaObject3, 40), kText_ScaleSpeed), &luaObject3, s32(game::exe::var::rdata::rdata_CE9A34));
            const float floatOrDefault = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(exe::LuaObject_GetByName(&luaObject2, advance(&luaObject3, 104), kText_ScaleSpeed), advance(&luaObject3, 20), s32(game::exe::var::rdata::passName)), 0);
            const float floatOrDefault2 = exe::LuaReference_GetFloatOrDefault(byName2, 0);
            allocate2->field_24 = floatOrDefault;
            allocate2->field_28 = floatOrDefault2;
            exe::LuaObject_Destruct(advance(&luaObject3, 40), exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(advance(&luaObject3, 104), exe::LuaObject_Destruct(advance(&luaObject3, 20), 0))));
        }
        const bool isTable2 = exe::LuaObject_IsTable(exe::LuaObject_GetByName(&luaObject2, advance(&luaObject3, 40), kText_ScaleDamp));
        exe::LuaObject_Destruct(advance(&luaObject3, 40), isTable2);
        if (!isTable2) {
            allocate2->field_2C = 0.0f;
            allocate2->field_30 = 0.0f;
        }
        else {
            auto* byName3 = exe::LuaObject_GetByName(exe::LuaObject_GetByName(&luaObject2, &luaObject3, kText_ScaleDamp), advance(&luaObject3, 104), s32(game::exe::var::rdata::rdata_CE9A34));
            const float floatOrDefault3 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(exe::LuaObject_GetByName(&luaObject2, advance(&luaObject3, 20), kText_ScaleDamp), advance(&luaObject3, 40), s32(game::exe::var::rdata::passName)), 0);
            const float floatOrDefault4 = exe::LuaReference_GetFloatOrDefault(byName3, 0);
            allocate2->field_2C = floatOrDefault3;
            allocate2->field_30 = floatOrDefault4;
            exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(advance(&luaObject3, 104), exe::LuaObject_Destruct(advance(&luaObject3, 20), exe::LuaObject_Destruct(advance(&luaObject3, 40), 0))));
        }
        const bool isTable3 = exe::LuaObject_IsTable(exe::LuaObject_GetByName(&luaObject2, advance(&luaObject3, 40), kText_ScaleMul));
        exe::LuaObject_Destruct(advance(&luaObject3, 40), isTable3);
        if (!isTable3) {
            allocate2->field_3C = 0.0f;
            allocate2->field_40 = 0.0f;
        }
        else {
            auto* byName4 = exe::LuaObject_GetByName(exe::LuaObject_GetByName(&luaObject2, &luaObject3, kText_ScaleMul), advance(&luaObject3, 104), s32(game::exe::var::rdata::rdata_CE9A34));
            const float floatOrDefault5 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(exe::LuaObject_GetByName(&luaObject2, advance(&luaObject3, 20), kText_ScaleMul), advance(&luaObject3, 40), s32(game::exe::var::rdata::passName)), 0);
            const float floatOrDefault6 = exe::LuaReference_GetFloatOrDefault(byName4, 0);
            allocate2->field_3C = floatOrDefault5;
            allocate2->field_40 = floatOrDefault6;
            exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(advance(&luaObject3, 104), exe::LuaObject_Destruct(advance(&luaObject3, 20), exe::LuaObject_Destruct(advance(&luaObject3, 40), 0))));
        }
        allocate2->field_44 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(&luaObject2, advance(&luaObject3, 40), kText_ScalePower), 0);
        exe::LuaObject_Destruct(advance(&luaObject3, 40), 0);
        auto* accuracy40percentRange = luaObject3.accuracy40percentRange.get();
        const s32 value_8 = accuracy40percentRange->field_8;
        if (accuracy40percentRange->field_4 == value_8) {
            s32 value3 = value_8 * 2;
            if (value3 <= 1) value3 = 1;
            exe::NativeDwordVector_Reserve(accuracy40percentRange, value3);
        }
        auto* sizedStoragePool_0 = accuracy40percentRange->sizedStoragePool_0.get();
        auto* returnBlock = as<char>(sizedStoragePool_0 + accuracy40percentRange->field_4);
        if (returnBlock) at<s32>(returnBlock, 0) = addressOf(allocate2);
        ++accuracy40percentRange->field_4;
        if (characters) {
            SizedStoragePool* sizedStoragePool8 = pointer<SizedStoragePool>(string.length + 1);
            auto* singleton4 = exe::SizedStoragePool_GetSingleton(sizedStoragePool_0);
            returnBlock = exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters, sizedStoragePool8, 1);
        }
        exe::LuaObject_Destruct(advance(&luaObject3, 84), returnBlock);
        exe::LuaObject_IterateNext(advance(&luaObject3, 124), advance(&luaObject3, 152), &luaObject2);
        isUnbound = pointer<char>(exe::LuaObject_IsUnbound(&luaObject2));
    }
    return exe::LuaObject_Destruct(advance(&luaObject3, 124), exe::LuaObject_Destruct(advance(&luaObject3, 152), exe::LuaObject_Destruct(&luaObject2, isUnbound)));
}

// 86F3B0
// to be polished: plain form, because: plain form asked for
void enter_86F3B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &wordB4 = memory<u32>(entry - 0xB4), &wordB8 = memory<u32>(entry - 0xB8), &wordBC = memory<u32>(entry - 0xBC), &wordC0 = memory<u32>(entry - 0xC0);
    u32 &wordC4 = memory<u32>(entry - 0xC4), &wordC8 = memory<u32>(entry - 0xC8), &wordCC = memory<u32>(entry - 0xCC), &wordD0 = memory<u32>(entry - 0xD0);
    u32 &wordD4 = memory<u32>(entry - 0xD4), &wordD8 = memory<u32>(entry - 0xD8), &wordDC = memory<u32>(entry - 0xDC), &wordE0 = memory<u32>(entry - 0xE0);
    u32 &wordE4 = memory<u32>(entry - 0xE4);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_EffectThunderStorm_ReadLua;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    wordCC = ebx;
    wordD0 = ebp;
    wordD4 = esi;
    wordD8 = edi;
    edi = arg1;
    wordDC = edi;
    esi = ecx;
    enter(c, entry - 0xDC, game::exe::fn::script::BSP_EffectComponent_ReadLuaBase, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x2E);  // EffectComponent_ReadLuaBase
    wordDC = game::exe::var::text::ParamsTable;  // "ParamsTable"
    eax = entry - 0x98;
    wordE0 = eax;
    ecx = edi;
    enter(c, entry - 0xE0, game::exe::fn::lua::byName, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x3F);  // LuaObject_GetByName
    wordDC = game::exe::var::text::GlowTexture;  // "GlowTexture"
    ecx = entry - 0xC0;
    wordE0 = ecx;
    ebx = 0;
    ecx = entry - 0x98;
    word4 = ebx;
    enter(c, entry - 0xE0, game::exe::fn::lua::byName, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x5B);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0xD8, game::exe::fn::lua::text, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x6A);  // LuaObject_GetString
    edi = eax;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = esi + 0x40;
    if (zero) goto at86F433;
    edx = eax + 1;
at86F426:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != u8(ebx)) goto at86F426;
    eax -= edx;
    goto at86F435;
at86F433:
    eax = 0;
at86F435:
    wordDC = ebx;
    wordE0 = eax;
    ecx = ebp;
    enter(c, entry - 0xE0, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x8E);  // NativeString_Resize
    eax = memory<u32>(ebp + 4);
    if (eax == ebx) goto at86F453;
    ebp = memory<u32>(ebp);
    wordDC = ebp;
    wordE0 = edi;
    wordE4 = eax;
    enter(c, entry - 0xE4, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0xA0);  // _memcpy
at86F453:
    ecx = entry - 0xC0;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xD8, game::exe::fn::lua::end, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0xB3);  // LuaObject_Destruct
    wordDC = game::exe::var::text::Has3Dlightning;  // "Has3Dlightning"
    edx = entry - 0xC0;
    wordE0 = edx;
    ecx = entry - 0x98;
    enter(c, entry - 0xE0, game::exe::fn::lua::byName, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0xC6);  // LuaObject_GetByName
    wordDC = 1;
    ecx = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0xDC, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0xD7);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0xC0;
    memory<u8>(esi + 0x54) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xD8, game::exe::fn::lua::end, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0xEA);  // LuaObject_Destruct
    wordDC = game::exe::var::text::MaxLifeTime;  // "MaxLifeTime"
    eax = entry - 0xAC;
    wordE0 = eax;
    ecx = entry - 0x98;
    enter(c, entry - 0xE0, game::exe::fn::lua::byName, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0xFD);  // LuaObject_GetByName
    edi = eax;
    wordDC = game::exe::var::text::MinLifeTime;  // "MinLifeTime"
    ecx = entry - 0xC0;
    wordE0 = ecx;
    ecx = entry - 0x98;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0xE0, game::exe::fn::lua::byName, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x11A);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    wordDC = ecx;
    ecx = eax;
    part<float>(wordDC, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0xDC, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x133);  // LuaReference_GetFloatOrDefault
    part<float>(wordC4, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D34));
    wordDC = ecx;
    ecx = edi;
    part<float>(wordDC, 0) = float(fpu.pop());
    enter(c, entry - 0xDC, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x148);  // LuaReference_GetFloatOrDefault
    part<float>(wordC8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC4, 0));
    ecx = entry - 0xC0;
    memory<float>(esi + 0x24) = float(fpu.pop());
    part<u8>(word4, 0) = u8(3);
    fpu.push(part<float>(wordC8, 0));
    memory<float>(esi + 0x28) = float(fpu.pop());
    enter(c, entry - 0xD8, game::exe::fn::lua::end, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x16B);  // LuaObject_Destruct
    ecx = entry - 0xAC;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xD8, game::exe::fn::lua::end, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x17B);  // LuaObject_Destruct
    wordDC = game::exe::var::text::MaxScale;  // "MaxScale"
    edx = entry - 0xC0;
    wordE0 = edx;
    ecx = entry - 0x98;
    enter(c, entry - 0xE0, game::exe::fn::lua::byName, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x18E);  // LuaObject_GetByName
    edi = eax;
    wordDC = game::exe::var::text::MinScale;  // "MinScale"
    eax = entry - 0xAC;
    wordE0 = eax;
    ecx = entry - 0x98;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0xE0, game::exe::fn::lua::byName, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x1AB);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    wordDC = ecx;
    ecx = eax;
    part<float>(wordDC, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0xDC, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x1C4);  // LuaReference_GetFloatOrDefault
    part<float>(wordC8, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D34));
    wordDC = ecx;
    ecx = edi;
    part<float>(wordDC, 0) = float(fpu.pop());
    enter(c, entry - 0xDC, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x1D9);  // LuaReference_GetFloatOrDefault
    part<float>(wordC4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC8, 0));
    ecx = entry - 0xAC;
    memory<float>(esi + 0x2C) = float(fpu.pop());
    part<u8>(word4, 0) = u8(5);
    fpu.push(part<float>(wordC4, 0));
    memory<float>(esi + 0x30) = float(fpu.pop());
    enter(c, entry - 0xD8, game::exe::fn::lua::end, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x1FC);  // LuaObject_Destruct
    ecx = entry - 0xC0;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xD8, game::exe::fn::lua::end, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x20C);  // LuaObject_Destruct
    wordDC = game::exe::var::text::MaxSpawnCount;  // "MaxSpawnCount"
    ecx = entry - 0xAC;
    wordE0 = ecx;
    ecx = entry - 0x98;
    enter(c, entry - 0xE0, game::exe::fn::lua::byName, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x21F);  // LuaObject_GetByName
    wordDC = 0xFu;
    ecx = eax;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0xDC, game::exe::fn::luaReference::getIntegerOrDefault, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x230);  // LuaReference_GetIntegerOrDefault
    ecx = entry - 0xAC;
    memory<u32>(esi + 0x38) = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xD8, game::exe::fn::lua::end, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x243);  // LuaObject_Destruct
    wordDC = game::exe::var::text::SpawnDelay;  // "SpawnDelay"
    edx = entry - 0xAC;
    wordE0 = edx;
    ecx = entry - 0x98;
    enter(c, entry - 0xE0, game::exe::fn::lua::byName, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x256);  // LuaObject_GetByName
    wordDC = 1;
    ecx = eax;
    part<u8>(word4, 0) = u8(8);
    enter(c, entry - 0xDC, game::exe::fn::luaReference::getIntegerOrDefault, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x267);  // LuaReference_GetIntegerOrDefault
    x0.f[0] = float(s32(eax));
    ecx = entry - 0xAC;
    memory<u32>(esi + 0x3C) = x0.u[0];
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xD8, game::exe::fn::lua::end, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x280);  // LuaObject_Destruct
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF87C8); x0 = {}; x0.u[0] = bits; }
    wordDC = game::exe::var::text::Textures;  // "Textures"
    eax = entry - 0x70;
    wordE0 = eax;
    ecx = entry - 0x98;
    memory<u32>(esi + 0x34) = x0.u[0];
    enter(c, entry - 0xE0, game::exe::fn::lua::byName, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x2A0);  // LuaObject_GetByName
    ecx = entry - 0x5C;
    part<u8>(word4, 0) = u8(9);
    enter(c, entry - 0xD8, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x2B1);  // LuaObject_Construct
    ecx = entry - 0x84;
    part<u8>(word4, 0) = u8(0xAu);
    enter(c, entry - 0xD8, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x2C2);  // LuaObject_Construct
    edi = esi + 0x48;
    wordDC = ebx;
    ecx = edi;
    part<u8>(word4, 0) = u8(0xBu);
    enter(c, entry - 0xDC, game::exe::fn::other::BSP_EffectNamedRecord14Array_Resize, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x2D5);  // EffectNamedRecord14Array_Resize
    ecx = entry - 0x84;
    wordDC = ecx;
    edx = entry - 0x5C;
    wordE0 = edx;
    ecx = entry - 0x70;
    enter(c, entry - 0xE0, game::exe::fn::mission::firstPair, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x2EB);  // LuaObject_IterateFirst
    eax = entry - 0x84;
    wordDC = eax;
    ecx = entry - 0x70;
    enter(c, entry - 0xDC, game::exe::fn::mission::pairsOver, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x2F9);  // LuaObject_IsUnbound
    if (u8(eax) != 0) goto at86F895;
at86F6B1:
    wordB8 = ebx;
    wordB4 = ebx;
    wordDC = game::exe::var::text::Name;  // "Name"
    ecx = entry - 0xAC;
    wordE0 = ecx;
    ecx = entry - 0x84;
    part<u8>(word4, 0) = u8(0xCu);
    enter(c, entry - 0xE0, game::exe::fn::lua::byName, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x324);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0xDu);
    enter(c, entry - 0xD8, game::exe::fn::lua::text, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x333);  // LuaObject_GetString
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    wordC8 = eax;
    if (zero) goto at86F731;
    edx = eax + 1;
    edi = edi;
at86F6F0:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != u8(ebx)) goto at86F6F0;
    eax -= edx;
    esi = eax;
    if (esi == ebx) goto at86F731;
    ebp = esi + 1;
    enter(c, entry - 0xD8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x359);  // SizedStoragePool_GetSingleton
    wordDC = 1;
    wordE0 = ebp;
    ecx = eax;
    enter(c, entry - 0xE0, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x363);  // SizedStoragePool_AllocateBlock
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    wordB4 = eax;
    wordB8 = esi;
    memory<u8>(eax + esi) = u8(u8(ebx));
    if (zero) goto at86F731;
    edx = wordC8;
    wordDC = esi;
    wordE0 = edx;
    wordE4 = eax;
    enter(c, entry - 0xE4, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x37E);  // _memcpy
at86F731:
    ecx = entry - 0xAC;
    part<u8>(word4, 0) = u8(0xCu);
    enter(c, entry - 0xD8, game::exe::fn::lua::end, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x392);  // LuaObject_Destruct
    wordDC = game::exe::var::text::Origo;  // "Origo"
    eax = entry - 0x20;
    wordE0 = eax;
    ecx = entry - 0x84;
    enter(c, entry - 0xE0, game::exe::fn::lua::byName, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x3A8);  // LuaObject_GetByName
    wordDC = 2;
    ecx = entry - 0x34;
    wordE0 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0xEu);
    enter(c, entry - 0xE0, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x3C1);  // LuaObject_GetByIndex
    esi = eax;
    wordDC = game::exe::var::text::Origo;  // "Origo"
    edx = entry - 0x48;
    wordE0 = edx;
    ecx = entry - 0x84;
    part<u8>(word4, 0) = u8(0xFu);
    enter(c, entry - 0xE0, game::exe::fn::lua::byName, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x3E1);  // LuaObject_GetByName
    wordDC = 1;
    ecx = entry - 0xAC;
    wordE0 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x10u);
    enter(c, entry - 0xE0, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x3F7);  // LuaObject_GetByIndex
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    wordDC = ecx;
    ecx = eax;
    part<float>(wordDC, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(0x11u);
    enter(c, entry - 0xDC, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x410);  // LuaReference_GetFloatOrDefault
    part<float>(wordC8, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    wordDC = ecx;
    ecx = esi;
    part<float>(wordDC, 0) = float(fpu.pop());
    enter(c, entry - 0xDC, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x425);  // LuaReference_GetFloatOrDefault
    part<float>(wordC4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC8, 0));
    ecx = entry - 0xAC;
    part<float>(wordC0, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(0x10u);
    fpu.push(part<float>(wordC4, 0));
    part<float>(wordBC, 0) = float(fpu.pop());
    enter(c, entry - 0xD8, game::exe::fn::lua::end, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x44A);  // LuaObject_Destruct
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(0xFu);
    enter(c, entry - 0xD8, game::exe::fn::lua::end, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x45E);  // LuaObject_Destruct
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(0xEu);
    enter(c, entry - 0xD8, game::exe::fn::lua::end, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x472);  // LuaObject_Destruct
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(0xCu);
    enter(c, entry - 0xD8, game::exe::fn::lua::end, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x486);  // LuaObject_Destruct
    edx = entry - 0xC0;
    wordDC = edx;
    ecx = edi;
    enter(c, entry - 0xDC, game::exe::fn::other::BSP_EffectNamedRecord14Array_Append, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x492);  // EffectNamedRecord14Array_Append
    eax = wordB4;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xBu);
    if (zero) goto at86F869;
    ecx = wordB8;
    wordDC = 1;
    ecx += 1;
    wordE0 = ecx;
    wordE4 = eax;
    enter(c, entry - 0xE4, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x4B2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xE4, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x4B9);  // SizedStoragePool_ReturnBlock
at86F869:
    eax = entry - 0x84;
    wordDC = eax;
    ecx = entry - 0x5C;
    wordE0 = ecx;
    ecx = entry - 0x70;
    enter(c, entry - 0xE0, game::exe::fn::mission::nextPair, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x4CF);  // LuaObject_IterateNext
    edx = entry - 0x84;
    wordDC = edx;
    ecx = entry - 0x70;
    enter(c, entry - 0xDC, game::exe::fn::mission::pairsOver, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x4DD);  // LuaObject_IsUnbound
    if (u8(eax) == 0) goto at86F6B1;
at86F895:
    ecx = entry - 0x84;
    part<u8>(word4, 0) = u8(0xAu);
    enter(c, entry - 0xD8, game::exe::fn::lua::end, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x4F6);  // LuaObject_Destruct
    ecx = entry - 0x5C;
    part<u8>(word4, 0) = u8(9);
    enter(c, entry - 0xD8, game::exe::fn::lua::end, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x507);  // LuaObject_Destruct
    ecx = entry - 0x70;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xD8, game::exe::fn::lua::end, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x517);  // LuaObject_Destruct
    ecx = entry - 0x98;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xD8, game::exe::fn::lua::end, game::exe::fn::script::BSP_EffectThunderStorm_ReadLua + 0x52B);  // LuaObject_Destruct
    ecx = wordC;
    edi = wordD8;
    esi = wordD4;
    ebp = wordD0;
    ebx = wordCC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_Effects_ClearLuaTable), "auto_script", "Effects_ClearLuaTable", GAME_STDCALL(Effects_ClearLuaTable)},
    {EXE_ROW(fn::script::BSP_TracerParameterCurve_LoadLua), "auto_script", "TracerParameterCurve_LoadLua", GAME_STDCALL(TracerParameterCurve_LoadLua)},
    {EXE_ROW(fn::script::EffectLight_ReadLua), "auto_script", "EffectLight_ReadLua", GAME_MEMBER(EffectLight_ReadLua)},
    {EXE_ROW(fn::script::EffectWaterdrops_ReadLua), "auto_script", "EffectWaterdrops_ReadLua", GAME_MEMBER(EffectWaterdrops_ReadLua)},
    {EXE_ROW(fn::script::EffectFlare_ReadLua), "auto_script", "EffectFlare_ReadLua", GAME_MEMBER(EffectFlare_ReadLua)},
    {s32(game::exe::fn::script::BSP_EffectThunderStorm_ReadLua), "auto_script", "EffectThunderStorm_ReadLua", enter_86F3B0},
};
extern "C" const x32::Fn k3a_00869D20 = GAME_STDCALL(Effects_ClearLuaTable); extern "C" void k3_00869D20(x32::Cpu& c) { k3a_00869D20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00869E40 = GAME_STDCALL(TracerParameterCurve_LoadLua); extern "C" void k3_00869E40(x32::Cpu& c) { k3a_00869E40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
