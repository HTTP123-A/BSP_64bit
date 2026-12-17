// xplanes43bbf0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes43bbf0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes43bbf0e {
namespace {
// 43BBF0
void NativeString_ResizeAndFill(String* self, s32 arg1, s32 arg2) {
    const s32 length2 = self->length;
    exe::NativeString_Resize(self, arg1, 1);
    const s32 length3 = self->length;
    if (u32(length2) < u32(length3)) std::memset(self->characters.get() + length2, s8(arg2), u32(length3 - length2));
}

// 444D20
// to polish: 118 places without a name
void WeatherConfig_LoadGlobals(WeatherConfig* self) {
    struct { LuaStateOwner part; u8 rest[1224]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_Construct(&luaStateOwner);
    exe::LuaStateOwner_Open(&luaStateOwner, 1);
    struct { String part; u8 rest[228]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_Scripts_datatables_Globals_lua));
    exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, &string, 0);
    string.destroy();
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, &luaObject), advance(&string, 196), kText_Globals));
    exe::LuaObject_GetByName(advance(&string, 196), advance(&string, 76), kText_DayTime);
    self->field_4 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 28), kText_StartDayTimeDefault));
    exe::LuaObject_Destruct(advance(&string, 28), 0);
    self->field_8 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 28), kText_MorningStart));
    exe::LuaObject_Destruct(advance(&string, 28), 0);
    self->field_C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 28), kText_MorningEnd));
    exe::LuaObject_Destruct(advance(&string, 28), 0);
    self->field_10 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 28), kText_EveningStart));
    exe::LuaObject_Destruct(advance(&string, 28), 0);
    self->field_14 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 28), kText_EveningEnd));
    exe::LuaObject_Destruct(advance(&string, 28), 0);
    self->field_18 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 28), kText_NightVisibility));
    exe::LuaObject_Destruct(advance(&string, 28), 0);
    self->field_1C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 28), kText_FireMaxModifier));
    exe::LuaObject_Destruct(advance(&string, 28), 0);
    self->field_20 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 28), kText_SmokeMaxModifier));
    exe::LuaObject_Destruct(advance(&string, 28), 0);
    self->field_24 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 28), kText_FireSmokeModifierDuration));
    exe::LuaObject_Destruct(advance(&string, 28), 0);
    self->field_28 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 28), kText_HighNoonMaxVisionRange));
    exe::LuaObject_Destruct(advance(&string, 28), 0);
    exe::LuaObject_GetByName(advance(&string, 196), advance(&string, 8), kText_WeatherReconModifiers);
    exe::LuaObject_Construct(advance(&string, 56));
    exe::LuaObject_Construct(advance(&string, 96));
    exe::LuaObject_IterateFirst(advance(&string, 8), advance(&string, 56), advance(&string, 96));
    while (!exe::LuaObject_IsUnbound(advance(&string, 56))) {
        const s32 string2 = exe::LuaObject_GetString(advance(&string, 56));
        string.length = 0;
        string.characters.address = 0;
        exe::NativeString_Resize(&string, s32(std::strlen(as<char>(pointer<void>(string2)))), 1);
        auto* characters = string.characters.get();
        const s32 length2 = string.length;
        if (characters) std::memcpy(characters, pointer<void>(string2), u32(length2 + 1));
        auto* orInsert = exe::WeatherFloatMap_LookupOrInsert(&self->field_38, &string);
        *orInsert = exe::LuaObject_GetNumber(advance(&string, 96));
        if (characters) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
        }
        exe::LuaObject_IterateNext(advance(&string, 8), advance(&string, 56), advance(&string, 96));
    }
    if (self->field_2C.length != 7) {
        auto* allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), 8, 1);
        const s32 length3 = self->field_2C.length;
        auto* characters2 = self->field_2C.characters.get();
        if (characters2) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(length3 + 1);
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, sizedStoragePool, 1);
        }
        self->field_2C.characters.address = addressOf(allocateBlock);
        self->field_2C.length = 7;
        allocateBlock[7] = 0;
    }
    auto* characters3 = self->field_2C.characters.get();
    if (characters3) std::memcpy(characters3, pointer<void>(kText_default), u32(self->field_2C.length));
    self->field_34 = 1.0f;
    exe::LuaObject_Destruct(advance(&string, 216), exe::LuaObject_Destruct(advance(&string, 28), exe::LuaObject_GetByName(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, advance(&string, 216)), advance(&string, 28), kText_Globals), advance(&string, 136), kText_CameraHimbilimbi)));
    exe::LuaObject_Destruct(advance(&string, 156), exe::LuaObject_Assign(advance(&string, 8), exe::LuaObject_GetByName(advance(&string, 136), advance(&string, 156), kText_Frequencies)));
    auto* byIndex = exe::LuaObject_GetByIndex(advance(&string, 8), advance(&string, 116), 3);
    auto* byIndex2 = exe::LuaObject_GetByIndex(advance(&string, 8), advance(&string, 176), 2);
    at<float>(&string, 52) = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&string, 8), advance(&string, 156), 1));
    at<float>(&string, 48) = exe::LuaObject_GetNumber(byIndex2);
    string.length = bitsOf(exe::LuaObject_GetNumber(byIndex));
    self->field_50 = at<float>(&string, 52);
    self->field_54 = at<float>(&string, 48);
    self->field_58 = floatOf(string.length);
    exe::LuaObject_Destruct(advance(&string, 116), exe::LuaObject_Destruct(advance(&string, 176), exe::LuaObject_Destruct(advance(&string, 156), 0)));
    exe::LuaObject_Destruct(advance(&string, 116), exe::LuaObject_Assign(advance(&string, 8), exe::LuaObject_GetByName(advance(&string, 136), advance(&string, 116), kText_BaseAmplitudes)));
    auto* byIndex3 = exe::LuaObject_GetByIndex(advance(&string, 8), advance(&string, 156), 3);
    auto* byIndex4 = exe::LuaObject_GetByIndex(advance(&string, 8), advance(&string, 176), 2);
    string.length = bitsOf(exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&string, 8), advance(&string, 116), 1)));
    at<float>(&string, 48) = exe::LuaObject_GetNumber(byIndex4);
    at<float>(&string, 52) = exe::LuaObject_GetNumber(byIndex3);
    self->field_44 = floatOf(string.length);
    self->field_48 = at<float>(&string, 48);
    self->field_4C = at<float>(&string, 52);
    exe::LuaObject_Destruct(advance(&string, 156), exe::LuaObject_Destruct(advance(&string, 176), exe::LuaObject_Destruct(advance(&string, 116), 0)));
    exe::LuaObject_Destruct(advance(&string, 116), exe::LuaObject_Assign(advance(&string, 8), exe::LuaObject_GetByName(advance(&string, 136), advance(&string, 116), kText_ViewModeAmpMultipliers)));
    exe::LuaObject_IterateFirst(advance(&string, 8), advance(&string, 56), advance(&string, 96));
    while (!exe::LuaObject_IsUnbound(advance(&string, 56))) {
        const s32 string3 = exe::LuaObject_GetString(advance(&string, 56));
        string.construct(pointer<char>(string3));
        auto* characters4 = string.characters.get();
        auto* orInsert2 = exe::WeatherFloatMap_LookupOrInsert(&self->field_5C, &string);
        *orInsert2 = exe::LuaObject_GetNumber(advance(&string, 96));
        if (characters4) {
            SizedStoragePool* sizedStoragePool2 = pointer<SizedStoragePool>(string.length + 1);
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters4, sizedStoragePool2, 1);
        }
        exe::LuaObject_IterateNext(advance(&string, 8), advance(&string, 56), advance(&string, 96));
    }
    exe::LuaObject_Destruct(advance(&string, 116), exe::LuaObject_Assign(advance(&string, 8), exe::LuaObject_GetByName(advance(&string, 136), advance(&string, 116), kText_WeatherAmpMultipliers)));
    exe::LuaObject_IterateFirst(advance(&string, 8), advance(&string, 56), advance(&string, 96));
    LuaObject* isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(advance(&string, 56)));
    while (u8(addressOf(isUnbound)) == 0) {
        const s32 string4 = exe::LuaObject_GetString(advance(&string, 56));
        string.construct(pointer<char>(string4));
        auto* characters5 = string.characters.get();
        auto* orInsert3 = exe::WeatherFloatMap_LookupOrInsert(&self->field_68, &string);
        *orInsert3 = exe::LuaObject_GetNumber(advance(&string, 96));
        if (characters5) {
            SizedStoragePool* sizedStoragePool3 = pointer<SizedStoragePool>(string.length + 1);
            auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters5, sizedStoragePool3, 1);
        }
        exe::LuaObject_IterateNext(advance(&string, 8), advance(&string, 56), advance(&string, 96));
        isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(advance(&string, 56)));
    }
    self->field_74 = 1.0f;
    self->field_78 = 1.0f;
    while (0.0f > self->field_4) self->field_4 += 24.0f;
    while (self->field_4 > 24.0f) self->field_4 -= 24.0f;
    exe::LuaObject_Destruct(advance(&string, 196), exe::LuaObject_Destruct(advance(&string, 76), exe::LuaObject_Destruct(advance(&string, 8), exe::LuaObject_Destruct(advance(&string, 56), exe::LuaObject_Destruct(advance(&string, 96), exe::LuaObject_Destruct(advance(&string, 136), isUnbound))))));
    exe::LuaStateOwner_Close(&luaStateOwner);
}

// 445940
void WeatherConfig_Destroy(WeatherConfig* self) {
    self->nativeVtable00 = kTable_WeatherConfig;
    auto* child_4 = self->field_68.field_4.get();
    auto* weatherFloatMap = &self->field_68;
    u32 local[2]{};
    exe::STL_StringScalarTree_EraseRange_N1C(weatherFloatMap, local, weatherFloatMap, *child_4, weatherFloatMap, child_4);
    exe::free(weatherFloatMap->field_4);
    weatherFloatMap->field_4.address = 0;
    weatherFloatMap->field_8 = 0;
    auto* child_42 = self->field_5C.field_4.get();
    auto* weatherFloatMap2 = &self->field_5C;
    exe::STL_StringScalarTree_EraseRange_N1C(weatherFloatMap2, local, weatherFloatMap2, *child_42, weatherFloatMap2, child_42);
    exe::free(weatherFloatMap2->field_4);
    weatherFloatMap2->field_4.address = 0;
    weatherFloatMap2->field_8 = 0;
    auto* child_43 = self->field_38.field_4.get();
    auto* weatherFloatMap3 = &self->field_38;
    exe::STL_StringScalarTree_EraseRange_N1C(weatherFloatMap3, local, weatherFloatMap3, *child_43, weatherFloatMap3, child_43);
    exe::free(weatherFloatMap3->field_4);
    weatherFloatMap3->field_4.address = 0;
    weatherFloatMap3->field_8 = 0;
    self->field_2C.destroy();
}

// 445A30
void WeatherConfig_SetCurrentWeather(WeatherConfig* self, s32 arg1, char* to) {
    String& string = argumentObject<String>(1);
    auto* characters = string.characters.get();
    const s32 length2 = string.length;
    auto* string2 = &self->field_2C;
    if (string2 != &string) {
        exe::NativeString_Resize(string2, length2, 1);
        if (length2 != 0) std::memcpy(string2->characters.get(), characters, u32(string2->length));
    }
    auto* orInsert = exe::WeatherFloatMap_LookupOrInsert(&self->field_38, &string);
    self->field_34 = *orInsert;
    exe::WeatherConfig_ApplyCameraShake(self, characters, g_E188A8->field_1ED4);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
}

// 9FE0F0
bool Entity_IsPlaneOrSquadron(Entity* self) {
    if (!callVirtual<bool>(self, 23 /* IsKindOf */, {15}) && !callVirtual<bool>(self, 23 /* IsKindOf */, {24})) return false;
    return true;
}

// B23E50
void Renderer_SetClipPlane(Renderer* self, u32 arg1, Object_4* object) {
    u32 value{};
    if (g_108D6DC != 0) value = exe::Renderer_EnterOptionalGuard(self);
    auto* object2 = as<Object_3>(advance(self, s32(arg1) * 16 + 6412));
    object2->field_0 = object->field_0;
    object2->field_4 = object->field_4;
    object2->field_8 = object->field_8;
    object2->field_C = object->field_C;
    callInterface(self->field_1A10.get(), 55, {arg1, object});
    if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self, value);
}

// B25040
void Renderer_AppendClipPlane(Renderer* self, Object_4* object) {
    exe::Renderer_SetClipPlane(self, self->field_19EC, object);
    ++self->field_19EC;
    exe::D3D9Renderer_SetRenderStateCached(self, 152, (1u << s32(self->field_19EC & 0x1Fu)) - 1);
}

// B25080
void Renderer_RestorePendingClipPlanes(Renderer* self) {
    exe::D3D9Renderer_SetRenderStateCached(self, 152, (1u << s32(self->field_19F0 & 0x1Fu)) - 1);
    self->field_19EC = self->field_19F0;
}

// B26C60
void D3D9Renderer_DrawDebugPlaneNormals(D3D9Renderer* self, Object_6* object, Camera* camera) {
    const float x_C = object->field_C;
    const float x_0 = object->field_0;
    const float x_1C = object->field_1C;
    const float x_4 = object->field_4;
    const float x_8 = object->field_8;
    Object_10 local{};
    local.field_40 = x_0 * x_C;
    local.field_44 = x_4 * x_C;
    local.field_48 = x_C * x_8;
    const float x = x_C + 4e+02f;
    local.field_4C = x_0 * x;
    local.field_50 = x_4 * x;
    local.field_54 = x * x_8;
    const float x_10 = object->field_10;
    const float x_14 = object->field_14;
    const float x_18 = object->field_18;
    const float x_2C = object->field_2C;
    local.field_58 = x_10 * x_1C;
    local.field_5C = x_14 * x_1C;
    local.field_60 = x_1C * x_18;
    const float x_3C = object->field_3C;
    const float x2 = x_1C + 4e+02f;
    local.field_64 = x_10 * x2;
    local.field_68 = x_14 * x2;
    local.field_6C = x2 * x_18;
    const float x_20 = object->field_20;
    const float x_24 = object->field_24;
    const float x_28 = object->field_28;
    local.field_70 = x_20 * x_2C;
    local.field_74 = x_24 * x_2C;
    local.field_78 = x_2C * x_28;
    const float x3 = x_2C + 4e+02f;
    local.field_7C = x_20 * x3;
    local.field_80 = x_24 * x3;
    local.field_84 = x3 * x_28;
    const float x_4C = object->field_4C;
    const float x_30 = object->field_30;
    const float x_34 = object->field_34;
    const float x_38 = object->field_38;
    local.field_88 = x_30 * x_3C;
    local.field_8C = x_34 * x_3C;
    local.field_90 = x_3C * x_38;
    const float x4 = x_3C + 4e+02f;
    local.field_94 = x_30 * x4;
    local.field_98 = x_34 * x4;
    local.field_9C = x4 * x_38;
    const float x_40 = object->field_40;
    const float x_44 = object->field_44;
    D3D9Renderer* d3D9Renderer = pointer<D3D9Renderer>(bitsOf(x_44 * x_4C));
    const float x_48 = object->field_48;
    local.field_A0 = x_40 * x_4C;
    local.field_A4 = floatOf(addressOf(d3D9Renderer));
    local.field_A8 = x_4C * x_48;
    const float x5 = x_4C + 4e+02f;
    const float x_5C = object->field_5C;
    local.field_AC = x_40 * x5;
    local.field_B0 = x_44 * x5;
    local.field_B4 = x5 * x_48;
    const float x_50 = object->field_50;
    const float x_54 = object->field_54;
    const float x_58 = object->field_58;
    local.field_B8 = x_50 * x_5C;
    local.field_BC = x_54 * x_5C;
    local.field_C0 = x_5C * x_58;
    const float x6 = 4e+02f + x_5C;
    u32 value = bitsOf(x_50 * x6);
    local.field_C4 = floatOf(value);
    local.field_C8 = x_54 * x6;
    local.field_CC = x_58 * x6;
    exe::D3D9Renderer_SetRenderStateCached(self, 28, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 8, 3);
    exe::D3D9Renderer_SetRenderStateCached(self, 27, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 60, 0xFF0000u);
    if (g_108D6DC != 0) {
        value = (value & 0xFFFFFF00u) | exe::Renderer_EnterOptionalGuard(self);
        d3D9Renderer = self;
    }
    const s32 value_1770 = self->field_1770;
    self->field_1770 = 0;
    if (value_1770 != 0) {
        callInterface(self->field_1A10.get(), 92, {0});
        ++self->field_1BC0;
    }
    if (g_108D6DC != 0) {
        exe::Renderer_LeaveOptionalGuard(d3D9Renderer, value);
        if (g_108D6DC != 0) {
            value = (value & 0xFFFFFF00u) | exe::Renderer_EnterOptionalGuard(self);
            d3D9Renderer = self;
        }
    }
    const s32 value_176C = self->field_176C;
    self->field_176C = 0;
    if (value_176C != 0) {
        callInterface(self->field_1A10.get(), 107, {0});
        ++self->field_1BBC;
    }
    if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(d3D9Renderer, value);
    callInterface(self->field_1A10.get(), 87, {0});
    callInterface(self->field_1A10.get(), 89, {2});
    exe::FUN(self, 0, 2, 3);
    exe::FUN(self, 0, 1, 2);
    auto* child_1A10 = self->field_1A10.get();
    local.field_0 = 1.0f;
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    local.field_C = 0.0f;
    local.field_10 = 0.0f;
    local.field_14 = 1.0f;
    local.field_18 = 0.0f;
    local.field_1C = 0.0f;
    local.field_20 = 0.0f;
    local.field_24 = 0.0f;
    local.field_28 = 1.0f;
    local.field_2C = 0.0f;
    local.field_30 = 0.0f;
    local.field_34 = 0.0f;
    local.field_38 = 0.0f;
    local.field_3C = 1.0f;
    callInterface(child_1A10, 44, {256, &local});
    auto* child_1A102 = self->field_1A10.get();
    callInterface(child_1A102, 44, {2, exe::Camera_GetViewMatrix(camera)});
    auto* child_1A103 = self->field_1A10.get();
    callInterface(child_1A103, 44, {3, exe::Camera_GetProjectionMatrix(camera)});
    callVirtual(self, 77 /* BindVertexStream */, {0, 0});
    callVirtual(self, 78 /* BindIndexStream */, {0, 0});
    if (self->field_1D90 == 0 && self->field_1D8A == 0) callInterface(self->field_1A10.get(), 83, {2, 6, &local.field_40, 12});
    exe::D3D9Renderer_SetRenderStateCached(self, 8, 2);
    exe::D3D9Renderer_SetRenderStateCached(self, 7, 1);
    exe::D3D9Renderer_SetRenderStateCached(self, 27, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 137, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 22, 1);
    exe::D3D9Renderer_SetRenderStateCached(self, 27, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 15, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 28, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 29, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 15, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 27, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 8, 2);
    exe::FUN(self, 0, 2, 3);
    exe::FUN(self, 0, 1, 2);
    exe::FUN(self, 0, 5, 3);
    exe::FUN(self, 0, 4, 2);
    exe::FUN(self, 1, 1, 1);
    exe::FUN(self, 1, 4, 1);
    exe::D3D9Renderer_SetRenderStateCached(self, 60, -1);
}

// B65710
// to polish: 8 places without a name
s32 PlaneSet_ClassifyAabb(PlaneSet* self, Object_12* object) {
    const float x_0 = object->field_0;
    const s32 count = self->count;
    const float x_4 = object->field_4;
    const float x_8 = object->field_8;
    const float x = (x_0 + object->field_C) * 0.5f;
    const float x2 = (object->field_10 + x_4) * 0.5f;
    const float x3 = (object->field_14 + x_8) * 0.5f;
    const float x4 = (object->field_C - x_0) * 0.5f;
    const float x5 = (object->field_10 - x_4) * 0.5f;
    const float x6 = 0.5f * (object->field_14 - x_8);
    auto* object2 = &self->field_8;
    auto* object3 = object2;
    for (s32 i = 0; i < count; ++i) {
        float x7 = at<float>(object2, -8);
        if (!(x7 > 0.0f)) x7 = -0.0f - x7;
        float x8 = at<float>(object2, -4);
        if (!(x8 > 0.0f)) x8 = -0.0f - x8;
        float x_02 = object2->field_0;
        if (!(x_02 > 0.0f)) x_02 = -0.0f - x_02;
        const float x9 = at<float>(object3, i * 20 + -4) * x2 + at<float>(object3, i * 20 + -8) * x + at<float>(object3, i * 20) * x3;
        if (-(x8 * x5 + x7 * x4 + x_02 * x6) > x9 - at<float>(object3, i * 20 + 4)) return 2730;
        object2 = advance(object2, 20);
    }
    return 1365;
}

// B70470
void Camera_ClearExtraClipPlane(Camera* self) {
    exe::PlaneSet_SetCount(&self->planes, 6);
    self->state &= 0xFFFFFFBFu;
}

// BD4FC0
void ObjectHandle_InstallResolvers(ObjectHandle* self, s32 extra, s32 arg1) {
    g_109CED4.address = addressOf(self);
    g_109CED8 = extra;
    g_109CEDC = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::NativeString_ResizeAndFill), "auto_planes", "NativeString_ResizeAndFill", GAME_MEMBER(NativeString_ResizeAndFill)},
    {EXE_ROW(fn::planes::WeatherConfig_LoadGlobals), "auto_planes", "WeatherConfig_LoadGlobals", GAME_MEMBER(WeatherConfig_LoadGlobals)},
    {EXE_ROW(fn::planes::WeatherConfig_Destroy), "auto_planes", "WeatherConfig_Destroy", GAME_MEMBER(WeatherConfig_Destroy)},
    {EXE_ROW(fn::weatherConfig::setCurrentWeather), "auto_planes", "WeatherConfig_SetCurrentWeather", GAME_MEMBER(WeatherConfig_SetCurrentWeather)},
    {EXE_ROW(fn::planes::Entity_IsPlaneOrSquadron), "auto_planes", "Entity_IsPlaneOrSquadron", GAME_MEMBER(Entity_IsPlaneOrSquadron)},
    {EXE_ROW(fn::render::BSP_Renderer_SetClipPlane), "auto_planes", "Renderer_SetClipPlane", GAME_MEMBER(Renderer_SetClipPlane)},
    {EXE_ROW(fn::planes::Renderer_AppendClipPlane), "auto_planes", "Renderer_AppendClipPlane", GAME_MEMBER(Renderer_AppendClipPlane)},
    {EXE_ROW(fn::planes::Renderer_RestorePendingClipPlanes), "auto_planes", "Renderer_RestorePendingClipPlanes", GAME_MEMBER(Renderer_RestorePendingClipPlanes)},
    {EXE_ROW(fn::planes::D3D9Renderer_DrawDebugPlaneNormals), "auto_planes", "D3D9Renderer_DrawDebugPlaneNormals", GAME_MEMBER(D3D9Renderer_DrawDebugPlaneNormals)},
    {EXE_ROW(fn::scene::boxInPlanes), "auto_planes", "PlaneSet_ClassifyAabb", GAME_MEMBER(PlaneSet_ClassifyAabb)},
    {EXE_ROW(fn::planes::BSP_Camera_ClearExtraClipPlane), "auto_planes", "Camera_ClearExtraClipPlane", GAME_MEMBER(Camera_ClearExtraClipPlane)},
    {EXE_ROW(fn::planes::BSP_ObjectHandle_InstallResolvers), "auto_planes", "ObjectHandle_InstallResolvers", GAME_REGISTERS(ObjectHandle_InstallResolvers)},
};
extern "C" const x32::Fn k3a_00B23E50 = GAME_MEMBER(Renderer_SetClipPlane); extern "C" void k3_00B23E50(x32::Cpu& c) { k3a_00B23E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B70470 = GAME_MEMBER(Camera_ClearExtraClipPlane); extern "C" void k3_00B70470(x32::Cpu& c) { k3a_00B70470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD4FC0 = GAME_REGISTERS(ObjectHandle_InstallResolvers); extern "C" void k3_00BD4FC0(x32::Cpu& c) { k3a_00BD4FC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
