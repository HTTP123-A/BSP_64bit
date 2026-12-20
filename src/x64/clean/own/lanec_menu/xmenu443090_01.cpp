// xmenu443090_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu443090_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu443090 {
namespace {
// 443090
// to polish: 17 places without a name, block left with break
BSP* DeviceClass_ResolveFromLua(DeviceClass* self, s32 extra) {
    const s32 value = u8(extra);
    auto* singleton = exe::DeviceClassRegistry_GetSingleton(self);
    auto* deviceClassRegistry = &singleton->field_4;
    if (s32(addressOf(self)) >= s32(singleton->field_4.bsp_0[1].address)) {
        exe::DeviceClassRegistry_ResizeSlots(deviceClassRegistry, &self->field_1);
    }
    auto* bsp_0 = as<DeviceClassRegistry>(deviceClassRegistry->bsp_0[0].get());
    if (!bsp_0->bsp_0[s32(addressOf(self))]) {
        struct { LuaObject part; u8 rest[76]; } luaObject_{};
        LuaObject& luaObject = luaObject_.part;
        exe::LuaStateOwner_GetGlobals(&g_E188A8->field_1A0C, advance(&luaObject, 60));
        exe::LuaObject_GetByName(advance(&luaObject, 60), advance(&luaObject, 40), kText_DeviceClass);
        exe::LuaObject_GetByIndex(advance(&luaObject, 40), &luaObject, self);
        exe::LuaObject_GetByName(&luaObject, advance(&luaObject, 20), kText_Type);
        String string2{};
        exe::NativeString_Assign(&string2, exe::LuaObject_GetString(advance(&luaObject, 20)));
        String string{};
        exe::NativeString_Assign(&string, kText_Got);
        exe::LuaObject_SetBoolean(&luaObject, &string, 1);
        string.destroy();
        BSP* constructCatapultClass{};
        do {
            if (!exe::NativeString_EqualsCStringInsensitive(&string2, kText_Rapid_Fixed_Slave_Gun)) {
                if (!exe::NativeString_EqualsCStringInsensitive(&string2, kText_Rapid_Turning_Gun)) {
                    if (!exe::NativeString_EqualsCStringInsensitive(&string2, kText_Single_Turning_Gun)) {
                        if (!exe::NativeString_EqualsCStringInsensitive(&string2, kText_BombPlatform)) {
                            if (!exe::NativeString_EqualsCStringInsensitive(&string2, kText_MultiBombPlatform)) {
                                if (!exe::NativeString_EqualsCStringInsensitive(&string2, kText_Depth_Charge_Launcher)) {
                                    if (!exe::NativeString_EqualsCStringInsensitive(&string2, kText_Catapult)) {
                                        exe::LuaObject_Destruct(advance(&luaObject, 60), exe::LuaObject_Destruct(advance(&luaObject, 40), exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(advance(&luaObject, 20), exe::NativeString_DestroyStorage(&string2)))));
                                        return nullptr;
                                    }
                                    auto* allocate2 = as<BSP>(allocate(236u));
                                    string.length = addressOf(allocate2);
                                    if (allocate2) {
                                        constructCatapultClass = exe::ConstructCatapultClass(allocate2);
                                        break;
                                    }
                                }
                                else {
                                    auto* allocate3 = as<BSP>(allocate(220u));
                                    string.length = addressOf(allocate3);
                                    if (allocate3) {
                                        constructCatapultClass = exe::ConstructDepthChargeLauncherClass(allocate3);
                                        break;
                                    }
                                }
                            }
                            else {
                                auto* allocate4 = as<BSP>(allocate(396u));
                                string.length = addressOf(allocate4);
                                if (allocate4) {
                                    constructCatapultClass = exe::ConstructMultibombPlatformClass(allocate4);
                                    break;
                                }
                            }
                        }
                        else {
                            auto* allocate5 = as<BSP>(allocate(232u));
                            string.length = addressOf(allocate5);
                            if (allocate5) {
                                constructCatapultClass = exe::ConstructBombPlatformClass(allocate5);
                                break;
                            }
                        }
                    }
                    else {
                        auto* allocate6 = as<BSP>(allocate(220u));
                        string.length = addressOf(allocate6);
                        if (allocate6) {
                            constructCatapultClass = exe::ConstructSingleTurningGunClass(allocate6);
                            break;
                        }
                    }
                }
                else {
                    constructCatapultClass = as<BSP>(allocate(220u));
                    string.length = addressOf(constructCatapultClass);
                    if (constructCatapultClass) {
                        exe::GunDescriptor_ConstructCommon(constructCatapultClass);
                        at<s32>(constructCatapultClass, 0) = kTable_BSP;
                        break;
                    }
                }
            }
            else {
                constructCatapultClass = as<BSP>(allocate(220u));
                string.length = addressOf(constructCatapultClass);
                if (constructCatapultClass) {
                    exe::GunDescriptor_ConstructCommon(constructCatapultClass);
                    at<s32>(constructCatapultClass, 0) = kTable_BSP_;
                    break;
                }
            }
            constructCatapultClass = nullptr;
        } while (false);
        callVirtual(constructCatapultClass, 2 /* ReadLuaFields */, {&luaObject});
        constructCatapultClass->deviceClass_6C.address = addressOf(self);
        auto* singleton2 = exe::DeviceClassRegistry_GetSingleton(0);
        auto* deviceClassRegistry2 = &singleton2->field_4;
        if (s32(addressOf(self)) >= s32(singleton2->field_4.bsp_0[1].address)) {
            exe::DeviceClassRegistry_ResizeSlots(deviceClassRegistry2, &self->field_1);
        }
        auto* characters = string2.characters.get();
        at<s32>(deviceClassRegistry2->bsp_0[0], s32(addressOf(self)) * 4) = addressOf(constructCatapultClass);
        if (characters) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string2.length + 1);
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            characters = exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters, sizedStoragePool, 1);
        }
        exe::LuaObject_Destruct(advance(&luaObject, 60), exe::LuaObject_Destruct(advance(&luaObject, 40), exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(advance(&luaObject, 20), characters))));
    }
    else if (u8(value) != 0) {
        auto* deviceClassRegistry3 = &exe::DeviceClassRegistry_GetSingleton(bsp_0)->field_4;
        if (s32(addressOf(self)) >= s32(deviceClassRegistry3->bsp_0[1].address)) {
            exe::DeviceClassRegistry_ResizeSlots(deviceClassRegistry3, &self->field_1);
        }
        hold(pointer<void>(at<s32>(deviceClassRegistry3->bsp_0[0], s32(addressOf(self)) * 4)));
    }
    auto* deviceClassRegistry4 = &exe::DeviceClassRegistry_GetSingleton(0)->field_4;
    if (s32(addressOf(self)) >= s32(deviceClassRegistry4->bsp_0[1].address)) {
        exe::DeviceClassRegistry_ResizeSlots(deviceClassRegistry4, &self->field_1);
    }
    return pointer<BSP>(at<s32>(deviceClassRegistry4->bsp_0[0], s32(addressOf(self)) * 4));
}

// 485920
Object_28* function_485920(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_28>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 4F05F0
SceneUnit* SceneUnit_CreateSubmarineGen(s32 extra, s32 extra2, s32 arg1, s32 arg2, ScenePropertyBag* scenePropertyBag, u32) {
    auto* find = exe::ScenePropertyBag_Find(scenePropertyBag, kText_Type);
    auto* result = callVirtual<SceneUnit*>(exe::VehicleClass_GetOrCreate(find->vehicleClass_C, 1, extra2), 10, {0});
    auto* singleton = exe::FrameJobPool_GetSingleton(0);
    if (!call<bool>(u32(singleton->field_4->field_10), &singleton->field_4)) {
        callVirtual(result, 38, {arg1, g_E188A8->field_19CC, arg2});
    }
    else {
        exe::SceneUnit_DeferHierarchyToProperties(scenePropertyBag, arg1, arg2);
    }
    auto* string = &result->field_154;
    s32 value{};
    if (extra == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(extra))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(extra), u32(string->length));
    exe::SceneUnit_ApplyCommandProperty(result, scenePropertyBag);
    return result;
}

// 4F4430
bool Circle2D_TangentPoints(Circle2D* self, s32 arg1, Object_12* object, Object_13* object2) {
    Object_14 local{};
    Object_15 local2{};
    if (!exe::Circle2D_TangentChord(self, arg1, &local, &local2)) return false;
    const float x_0 = local2.field_0;
    const float x_02 = local.field_0;
    const float x_4 = local.field_4;
    const float x_42 = local2.field_4;
    object->field_0 = x_0 + x_02;
    object->field_4 = x_4 + x_42;
    object2->field_0 = x_02 - x_0;
    object2->field_4 = x_4 - x_42;
    return true;
}

// 4F6210
Object_19* STL_CheckedDwordVector_CopyConstruct_4F6210(Object_19* self, Object_20* source) {
    const s32 value_4 = source->field_4;
    auto* bad_alloc_std = value_4 != 0 ? pointer<Bad_alloc_std>(source->field_8 - value_4 >> 2) : nullptr;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3FFFFFFF)) exe::function_441440();
    const s32 result = exe::function_43F6A0(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    const s32 value_8 = source->field_8;
    checked::checkIteratorRange(source->field_4, value_8);
    const s32 value_42 = source->field_4;
    checked::checkIteratorRange(value_42, source->field_8);
    const s32 value_43 = self->field_4;
    const s32 value = value_8 - value_42 >> 2;
    const s32 value2 = value * 4;
    const s32 value3 = value2 + value_43;
    if (value != 0) exe::memmove_s(value_43, value2, value_42, value2);
    self->field_8 = value3;
    return self;
}

// 519E00
Object_22* function_519E00(Object_22* self) {
    checked::checkIterator(at<u32>(self, 0) != 0);
    checked::checkIterator(at<u32>(self, 4) != at<u32>(at<u32>(self, 0), 4));
    self->field_4.address = self->field_4->field_0.address;
    return self;
}

// 54A5E0
void function_54A5E0(Object_2* self, s32 i, s32* to, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) self->field_0 = *to;
        self = advance(self, 4);
    }
}

// 6D1E50
bool WeaponKind_IsArtillery(WeaponKind* self) {
    if (self != pointer<WeaponKind>(0x2) && self != pointer<WeaponKind>(0x3) && self != pointer<WeaponKind>(0x4) && self != pointer<WeaponKind>(0x6)) {
        return false;
    }
    return true;
}

// 6FF7C0
ObserverMember* ObserverMember_SetTarget(ObserverMember* self, Observer* target) {
    auto* observer_14 = self->observer_14.get();
    if (observer_14 != target) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, self);
        self->observer_14.address = addressOf(target);
        if (target) exe::Observer_RegisterPair(target, self);
    }
    return self;
}

// 712040
Object_31* STL_CheckedDwordVector_CopyConstruct_712040(Object_31* self, Object_32* object) {
    const s32 value_4 = object->field_4;
    const u32 value = value_4 != 0 ? u32(object->field_8 - value_4 >> 2) : 0u;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (value == 0u) return self;
    if (value > 0x3FFFFFFFu) exe::STL_xlen_throw();
    const s32 allocate2 = exe::STL_CheckedDwordVector_Allocate(value);
    self->field_4 = allocate2;
    self->field_8 = allocate2;
    self->field_C = allocate2 + s32(value * 4);
    const s32 value_8 = object->field_8;
    checked::checkIteratorRange(object->field_4, value_8);
    const s32 value_42 = object->field_4;
    checked::checkIteratorRange(value_42, object->field_8);
    const s32 value_43 = self->field_4;
    const s32 value2 = value_8 - value_42 >> 2;
    const s32 value3 = value2 * 4;
    const s32 value4 = value3 + value_43;
    if (value2 != 0) exe::memmove_s(value_43, value3, value_42, value3);
    self->field_8 = value4;
    return self;
}

// 715B80
Object_34* STL_UninitCopy8(Object_33* self, Object_33* object, Object_34* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// 717940
// to polish: 4 places without a name
void STL_CopyBackward8(Object_35* object, Object_35* object2, s32 arg3) {
    if (object != object2) {
        Object_36* object3 = pointer<Object_36>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 7EF2C0
// to polish: 13 places without a name
float Squadron_WingmenWaitValue(Squadron* self) {
    const s32 planes = self->planes;
    if (planes <= 1 || self->field_3D8.field_C == 0) return 1.0f;
    float x{};
    s32 value2{};
    if (planes - 1 < 4) {
        value2 = 1;
        x = 1.0f;
    }
    else {
        const s32 value = g_F876B8 * 8;
        s32 value3 = (u32(planes - 5) >> 2) + 1;
        auto* object = &self->field_3D8;
        value2 = value3 * 4 + 1;
        x = 1.0f;
        for (;;) {
            float x2 = at<float>(pointer<u8>(at<s32>(object, -4)), value + 2500);
            if (!(x2 >= 0.0f) || x2 > x) x2 = x;
            float x3 = at<float>(object->field_0, value + 2500);
            if (!(x3 >= 0.0f) || x3 > x2) x3 = x2;
            float x4 = at<float>(object->field_4, value + 2500);
            if (!(x4 >= 0.0f) || x4 > x3) x4 = x3;
            x = at<float>(object->field_8, value + 2500);
            if (!(x >= 0.0f) || x > x4) x = x4;
            object = advance(object, 16);
            const s32 value4 = value3 - 1;
            if (value3 == 1) break;
            value3 = value4;
        }
    }
    if (value2 < planes) {
        const s32 value5 = g_F876B8 * 8;
        auto* object2 = as<Object_5>(advance(self, value2 * 4 + 976));
        s32 value6 = planes - value2;
        for (;;) {
            const float x5 = at<float>(object2->field_0, value5 + 2500);
            if (x5 >= 0.0f && !(x5 > x)) x = x5;
            object2 = advance(object2, 4);
            const s32 value7 = value6 - 1;
            if (value6 == 1) break;
            value6 = value7;
        }
    }
    return x;
}

// 8551C0
void SubmarineUnit_StepCrushDepthDamage(SubmarineUnit* self, s32 extra, float x1) {
    const float x = x1 + self->field_1284;
    self->field_1284 = x;
    if (x > 1.0f) {
        if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, extra);
        auto* singleton = exe::GameSettings_GetSingleton(0);
        if (-singleton->field_4B0 > self->field_100) {
            auto* singleton2 = exe::GameSettings_GetSingleton(0);
            callVirtual(self, 107 /* AddDamage */, {singleton2->field_4AC * self->field_1284});
            exe::WarningManager_ReportSubmarineDepthDamage(g_F8A0C4, self);
        }
        self->field_1284 = 0.0f;
    }
}

// 855250
// to polish: block left with break
void SubmarineUnit_StepAirSupply(SubmarineUnit* self, s32 extra, float x1) {
    float x = self->field_1204 + 3.0f;
    if (-4.0f > x) x = -4.0f;
    if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, extra);
    do {
        if (self->field_100 > x) {
            const float x2 = x1 / self->gameSettings_538->field_83C + self->field_127C;
            self->field_127C = x2;
        }
        else if (self->field_1280 == 0) {
            const float x_127C = self->field_127C;
            auto* gameSettings_538 = self->gameSettings_538.get();
            self->field_127C = x_127C - x1 / gameSettings_538->field_838;
            auto* singleton = exe::GameSettings_GetSingleton(gameSettings_538);
            if (singleton->field_4BC >= self->field_127C) {
                auto* singleton2 = exe::GameSettings_GetSingleton(0);
                if (x_127C > singleton2->field_4BC) {
                    exe::WarningManager_ReportSubmarineAirCritical(g_F8A0C4, self);
                    break;
                }
            }
            auto* singleton3 = exe::GameSettings_GetSingleton(0);
            if (singleton3->field_4B8 >= self->field_127C) {
                auto* singleton4 = exe::GameSettings_GetSingleton(0);
                if (x_127C > singleton4->field_4B8) exe::WarningManager_ReportSubmarineAirLow(g_F8A0C4, self);
            }
        }
    } while (false);
    const float x_127C2 = self->field_127C;
    if (x_127C2 > 1.0f) {
        self->field_127C = 1.0f;
    }
    else if (0.0f > x_127C2 && self->field_5D == 0) {
        self->field_127C = 0.0f;
        callVirtual(self, 28 /* DestroyAndBroadcast */, {1});
    }
    if (self->field_1281 == 0) {
        auto* singleton5 = exe::GameSettings_GetSingleton(0);
        if (singleton5->field_4BC > self->field_127C) {
            self->field_1281 = 1;
            return;
        }
        if (self->field_1281 == 0) return;
    }
    auto* singleton6 = exe::GameSettings_GetSingleton(0);
    if (self->field_127C > singleton6->field_4C0) self->field_1281 = 0;
}

// 86B650
Object_25* STL_IntPointerTree18_Find(Object_24* self, Object_25* output, s32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const s32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_26 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_26 local2{};
    Object_26* object{};
    if (child_4 != child_43 && *key >= child_4->field_C) {
        object = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object = &local2;
    }
    auto* child_44 = object->field_4.get();
    output->field_0.address = object->field_0.address;
    output->field_4.address = addressOf(child_44);
    return output;
}

// 922B70
Entity* Entity_CastToSubmarine(Entity* self) {
    if (self && callVirtual<bool>(self, 23 /* IsKindOf */, {8})) return self;
    return nullptr;
}

// 922B90
Entity* Entity_CastToLandFort(Entity* self) {
    if (self && callVirtual<bool>(self, 23 /* IsKindOf */, {27})) return self;
    return nullptr;
}

// A4D4CA
s32 function_A4D4CA() {
    return call<s32>(imported(kImport_xlive_75), 0);
}

// A687E0
void close_state(Object_29* object) {
    auto* child_10 = object->field_10.get();
    exe::luaF_close(object, object->field_20);
    exe::luaC_freeall(object);
    exe::luaM_realloc(object, object->field_10->field_8 * 4, 0);
    child_10->field_34 = exe::luaM_realloc(object, child_10->field_3C, 0);
    child_10->field_3C = 0;
    exe::luaM_realloc(object, object->field_30 * 24, 0);
    exe::luaM_realloc(object, object->field_2C * 16, 0);
    callRegisters(u32(child_10->field_C), child_10->field_10, object, {376, 0});
}

// A6CBC0
void luaC_freeall(Object_29* self) {
    auto* child_10 = self->field_10.get();
    child_10->field_14 = 67;
    exe::sweeplist(self, &child_10->field_1C, -3);
    for (s32 i = 0; i < child_10->field_8; ++i) exe::sweeplist(self, child_10->field_0 + i * 4, -3);
}

// AAC930
s32 function_AAC930(Object_1* self, s32 arg1) {
    checked::checkIndex<20>(self, arg1);
    return self->field_4 + arg1 * 20;
}

// B23640
ReferenceSlot* ReferenceSlot_Assign(ReferenceSlot* self, Ref<Object_41>* to) {
    auto* to2 = (*to).get();
    auto* child_0 = self->field_0.get();
    if (child_0 != to2) {
        self->field_0.address = addressOf(to2);
        hold(to2);
        if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
    }
    return self;
}

// B25580
// to polish: 3 places without a name
bool RendererTexturePointerArray_RemoveSwapLast(RendererTexturePointerArray* self, s32* actualValueWord) {
    auto* child_0 = self->field_0.get();
    const s32 value_4 = self->field_4;
    const u32 value = addressOf(advance(child_0, value_4 * 4));
    s32 value2{};
    if (addressOf(child_0) >= value) {
        value2 = -1;
    }
    else {
        const s32 actualValueWord2 = *actualValueWord;
        auto* object = child_0;
        while (object->items_0[0] != actualValueWord2) {
            object = advance(object, 4);
            if (addressOf(object) >= value) return false;
        }
        value2 = s32(addressOf(object) - addressOf(child_0)) >> 2;
        if (value2 != -1) {
            if (value2 != value_4 - 1) at<s32>(child_0, value2 * 4) = at<s32>(child_0, value_4 * 4 + -4);
            --self->field_4;
        }
    }
    return value2 != -1;
}

// B30510
// to polish: 14 places without a name
String* NativeRenderResourceRecord_Assign(String* self, String* string) {
    self->assign(*string);
    auto* pooledStringList = as<PooledStringList>(advance(string, 8));
    auto* pooledStringList2 = as<PooledStringList>(advance(self, 8));
    if (pooledStringList2 != pooledStringList) {
        auto* child_4 = pooledStringList->field_4.get();
        const s32 child_42 = *child_4;
        exe::PooledStringList_ClearStorage(pooledStringList2);
        exe::RenderAliasList_InsertRange(pooledStringList2, pooledStringList2, *pooledStringList2->field_4.get(), pooledStringList, child_42, pooledStringList, child_4, child_4);
    }
    at<s32>(self, 20) = at<s32>(string, 20);
    at<s32>(self, 24) = at<s32>(string, 24);
    at<s32>(self, 28) = at<s32>(string, 28);
    at<s32>(self, 32) = at<s32>(string, 32);
    at<s32>(self, 36) = at<s32>(string, 36);
    at<s32>(self, 40) = at<s32>(string, 40);
    return self;
}

// ---- functions whose arguments come in registers
void enter_4F05F0(Cpu& c) { enterPrivate(c, 4, [&] { return SceneUnit_CreateSubmarineGen(incoming<s32>(c.edx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<ScenePropertyBag*>(c, 2), incomingArgument<u32>(c, 3)); }); }
void enter_8551C0(Cpu& c) { enterPrivate(c, 1, [&] { return SubmarineUnit_StepCrushDepthDamage(incoming<SubmarineUnit*>(c.ecx), incoming<s32>(c.eax), incomingArgument<float>(c, 0)); }); }
void enter_855250(Cpu& c) { enterPrivate(c, 1, [&] { return SubmarineUnit_StepAirSupply(incoming<SubmarineUnit*>(c.ecx), incoming<s32>(c.eax), incomingArgument<float>(c, 0)); }); }
void enter_A687E0(Cpu& c) { enterPrivate(c, 0, [&] { return close_state(incoming<Object_29*>(c.esi)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_DeviceClass_ResolveFromLua), "lanec_menu", "DeviceClass_ResolveFromLua", GAME_REGISTERS(DeviceClass_ResolveFromLua)},
    {EXE_ROW(fn::scene::fn_485920), "lanec_menu", "function_485920", GAME_STDCALL(function_485920)},
    {s32(game::exe::fn::ships::BSP_SceneUnit_CreateSubmarineGen), "lanec_menu", "SceneUnit_CreateSubmarineGen", enter_4F05F0},
    {EXE_ROW(fn::other::BSP_Circle2D_TangentPoints), "lanec_menu", "Circle2D_TangentPoints", GAME_MEMBER(Circle2D_TangentPoints)},
    {EXE_ROW(fn::other::STL_CheckedDwordVector_CopyConstruct_004F6210), "lanec_menu", "STL_CheckedDwordVector_CopyConstruct_4F6210", GAME_MEMBER(STL_CheckedDwordVector_CopyConstruct_4F6210)},
    {EXE_ROW(fn::network::fn_519E00), "lanec_menu", "function_519E00", GAME_MEMBER(function_519E00)},
    {EXE_ROW(fn::menu::function_54A5E0), "lanec_menu", "function_54A5E0", GAME_REGISTERS(function_54A5E0)},
    {EXE_ROW(fn::menu::WeaponKind_IsArtillery), "lanec_menu", "WeaponKind_IsArtillery", GAME_MEMBER(WeaponKind_IsArtillery)},
    {EXE_ROW(fn::ai::BSP_ObserverMember_SetTarget_006ff7c0), "lanec_menu", "ObserverMember_SetTarget", GAME_MEMBER(ObserverMember_SetTarget)},
    {EXE_ROW(fn::other::STL_CheckedDwordVector_CopyConstruct_00712040), "lanec_menu", "STL_CheckedDwordVector_CopyConstruct_712040", GAME_MEMBER(STL_CheckedDwordVector_CopyConstruct_712040)},
    {EXE_ROW(fn::menu::STL_UninitCopy8), "lanec_menu", "STL_UninitCopy8", GAME_REGISTERS(STL_UninitCopy8)},
    {EXE_ROW(fn::menu::STL_CopyBackward8), "lanec_menu", "STL_CopyBackward8", GAME_CDECL(STL_CopyBackward8)},
    {EXE_ROW(fn::menu::Squadron_WingmenWaitValue), "lanec_menu", "Squadron_WingmenWaitValue", GAME_MEMBER(Squadron_WingmenWaitValue)},
    {s32(game::exe::fn::submarineUnit::stepCrushDepthDamage), "lanec_menu", "SubmarineUnit_StepCrushDepthDamage", enter_8551C0},
    {s32(game::exe::fn::submarineUnit::stepAirSupply), "lanec_menu", "SubmarineUnit_StepAirSupply", enter_855250},
    {EXE_ROW(fn::menu::STL_IntPointerTree18_Find), "lanec_menu", "STL_IntPointerTree18_Find", GAME_MEMBER(STL_IntPointerTree18_Find)},
    {EXE_ROW(fn::ships::BSP_Entity_CastToSubmarine), "lanec_menu", "Entity_CastToSubmarine", GAME_MEMBER(Entity_CastToSubmarine)},
    {EXE_ROW(fn::other::BSP_Entity_CastToLandFort), "lanec_menu", "Entity_CastToLandFort", GAME_MEMBER(Entity_CastToLandFort)},
    {EXE_ROW(fn::network::fn_A4D4CA), "lanec_menu", "function_A4D4CA", GAME_STDCALL(function_A4D4CA)},
    {s32(game::exe::fn::other::close_state), "lanec_menu", "close_state", enter_A687E0},
    {EXE_ROW(fn::script::luaC_freeall), "lanec_menu", "luaC_freeall", GAME_MEMBER(luaC_freeall)},
    {EXE_ROW(fn::menu::function_AAC930), "lanec_menu", "function_AAC930", GAME_MEMBER(function_AAC930)},
    {EXE_ROW(fn::other::BSP_ReferenceSlot_Assign), "lanec_menu", "ReferenceSlot_Assign", GAME_REGISTERS(ReferenceSlot_Assign)},
    {EXE_ROW(fn::menu::RendererTexturePointerArray_RemoveSwapLast), "lanec_menu", "RendererTexturePointerArray_RemoveSwapLast", GAME_MEMBER(RendererTexturePointerArray_RemoveSwapLast)},
    {EXE_ROW(fn::menu::NativeRenderResourceRecord_Assign), "lanec_menu", "NativeRenderResourceRecord_Assign", GAME_MEMBER(NativeRenderResourceRecord_Assign)},
};
extern "C" const x32::Fn k3a_00485920 = GAME_STDCALL(function_485920); extern "C" void k3_00485920(x32::Cpu& c) { k3a_00485920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F6210 = GAME_MEMBER(STL_CheckedDwordVector_CopyConstruct_4F6210); extern "C" void k3_004F6210(x32::Cpu& c) { k3a_004F6210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00519E00 = GAME_MEMBER(function_519E00); extern "C" void k3_00519E00(x32::Cpu& c) { k3a_00519E00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006FF7C0 = GAME_MEMBER(ObserverMember_SetTarget); extern "C" void k3_006FF7C0(x32::Cpu& c) { k3a_006FF7C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00712040 = GAME_MEMBER(STL_CheckedDwordVector_CopyConstruct_712040); extern "C" void k3_00712040(x32::Cpu& c) { k3a_00712040(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00922B90 = GAME_MEMBER(Entity_CastToLandFort); extern "C" void k3_00922B90(x32::Cpu& c) { k3a_00922B90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6CBC0 = GAME_MEMBER(luaC_freeall); extern "C" void k3_00A6CBC0(x32::Cpu& c) { k3a_00A6CBC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B23640 = GAME_REGISTERS(ReferenceSlot_Assign); extern "C" void k3_00B23640(x32::Cpu& c) { k3a_00B23640(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004F05F0 = &::game::xmenu443090::enter_4F05F0; extern "C" void k3_004F05F0(x32::Cpu& c) { k3a_004F05F0(c); }   // K3 direct target (batch 6: adapter of this module)
