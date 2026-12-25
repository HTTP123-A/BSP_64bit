// xscript7a0eb0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript7a0eb0f_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript7a0eb0f {
namespace {
// 7A0EB0
// to polish: 129 places without a name, block left with break, long
void MovieCameraKeyframe_ParseLua(MovieCameraKeyframe* self, Object_4* object, LuaObject* luaObject) {
    struct { LuaObject part; u8 rest[24]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Construct(advance(&luaObject2, 20));
    luaObject2.field_58.length = 0;
    luaObject2.field_58.characters.address = 0;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 20), exe::LuaObject_GetByName(luaObject, &luaObject2, kText_postype)));
    const s32 string2 = exe::LuaObject_GetString(advance(&luaObject2, 20));
    s32 value{};
    if (string2 == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(string2))));
    }
    exe::NativeString_Resize(&luaObject2.field_58, value, 0);
    auto* characters = luaObject2.field_58.characters.get();
    if (characters) std::memcpy(characters, pointer<void>(string2), u32(luaObject2.field_58.length));
    u32 value2{};
    do {
        if (self->field_28 == 0) {
            value2 = exe::NativeString_EqualsCStringInsensitive(&luaObject2.field_58, kText_target) * 0x1000000;
            if (object->field_484 != 0) {
                auto* sizedStoragePool_480 = object->sizedStoragePool_480.get();
                Object_7* object2 = pointer<Object_7>(at<s32>(sizedStoragePool_480, 4));
                luaObject2.field_44.characters.address = addressOf(sizedStoragePool_480);
                if (addressOf(object2) == object->sizedStoragePool_480.address) {
                    checked::checkIterator(false);
                    checked::checkIterator(addressOf(object2) != object->sizedStoragePool_480.address);
                }
                auto* child_8 = object2->field_8.get();
                if (child_8) {
                    self->field_CC = child_8->field_CC;
                    self->field_C4 = child_8->field_C4;
                    self->field_26 = child_8->field_26;
                    self->field_2C = child_8->field_2C;
                    self->field_28 = child_8->field_28;
                    break;
                }
            }
            self->field_26 = 0;
        }
        else {
            value2 = exe::NativeString_EqualsCStringInsensitive(&luaObject2.field_58, kText_camera) * 0x1000000;
            if (object->field_508 != 0) {
                auto* sizedStoragePool_504 = object->sizedStoragePool_504.get();
                Object_7* object3 = pointer<Object_7>(at<s32>(sizedStoragePool_504, 4));
                luaObject2.field_44.characters.address = addressOf(sizedStoragePool_504);
                if (addressOf(object3) == object->sizedStoragePool_504.address) {
                    checked::checkIterator(false);
                    checked::checkIterator(addressOf(object3) != object->sizedStoragePool_504.address);
                }
                auto* child_82 = object3->field_8.get();
                if (child_82) {
                    self->field_CC = child_82->field_CC;
                    self->field_C4 = child_82->field_C4;
                    self->field_26 = child_82->field_26;
                    self->field_2C = child_82->field_2C;
                    self->field_28 = child_82->field_28;
                    break;
                }
            }
            self->field_26 = 1;
        }
        self->field_2C = 1;
        self->field_C4 = 1.0f;
    } while (false);
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 20), exe::LuaObject_GetByName(luaObject, &luaObject2, kText_comment)));
    if (exe::LuaObject_IsString(advance(&luaObject2, 20))) {
        exe::NativeString_Assign(&luaObject2.field_44, exe::LuaObject_GetString(advance(&luaObject2, 20)));
        luaObject2.field_44.destroy();
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 20), exe::LuaObject_GetByName(luaObject, &luaObject2, kText_transformtype)));
    if (exe::LuaObject_IsString(advance(&luaObject2, 20))) {
        do {
            exe::NativeString_Assign(&luaObject2.field_44, exe::LuaObject_GetString(advance(&luaObject2, 20)));
            if (exe::NativeString_EqualsCStringInsensitive(&luaObject2.field_44, kText_keepall) == 0) {
                if (exe::NativeString_EqualsCStringInsensitive(&luaObject2.field_44, kText_keepz) != 0) {
                    self->field_2C = 2;
                    self->field_30 = 0;
                    break;
                }
                if (exe::NativeString_EqualsCStringInsensitive(&luaObject2.field_44, kText_keepy) != 0) {
                    self->field_2C = 1;
                    self->field_30 = 0;
                    break;
                }
                if (exe::NativeString_EqualsCStringInsensitive(&luaObject2.field_44, kText_keepnone) != 0) {
                    self->field_2C = 0;
                    self->field_30 = 0;
                    break;
                }
                if (exe::NativeString_EqualsCStringInsensitive(&luaObject2.field_44, kText_keepz_thennone) != 0) {
                    self->field_2C = 2;
                    self->field_30 = 1;
                    break;
                }
                if (exe::NativeString_EqualsCStringInsensitive(&luaObject2.field_44, kText_keepy_thennone) != 0) {
                    self->field_2C = 1;
                    self->field_30 = 1;
                    break;
                }
                if (exe::NativeString_EqualsCStringInsensitive(&luaObject2.field_44, kText_keepall_thennone) == 0) break;
                self->field_30 = 1;
            }
            else {
                self->field_30 = 0;
            }
            self->field_2C = 3;
        } while (false);
        luaObject2.field_44.destroy();
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 20), exe::LuaObject_GetByName(luaObject, &luaObject2, kText_wanderer)));
    if (exe::LuaObject_IsBoolean(advance(&luaObject2, 20))) self->field_26 = exe::LuaObject_GetBoolean(advance(&luaObject2, 20));
    u32 value3 = (value2 & 0xFF00FFFFu) | 0x10000u;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 20), exe::LuaObject_GetByName(luaObject, &luaObject2, kText_position)));
    bool leave = false;
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    if (!exe::LuaObject_IsTable(advance(&luaObject2, 20))) {
        self->field_27 = 0;
        if (self->field_27 == 0 || u8(value3 >> 16) == 0) leave = true;
    }
    else {
        exe::LuaObject_Construct(advance(&luaObject2, 44));
        auto* object4 = &self->startF0;
        self->field_27 = 1;
        self->field_24 = 0;
        auto* observer_14 = object4->observer_14.get();
        if (observer_14) {
            exe::Observer_UnregisterPair(observer_14, object4);
            object4->observer_14.address = 0;
        }
        EntityPose* resolve{};
        do {
            self->field_34 = g_F87574;
            self->field_38 = g_F87578;
            self->field_3C = g_F8757C;
            at<s32>(&string, 8) = 0;
            exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 44), exe::LuaObject_GetByName(advance(&luaObject2, 20), &luaObject2, kText_parent)));
            if (!exe::lua_object_is_kind2_entity(advance(&luaObject2, 44))) {
                exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 44), exe::LuaObject_GetByName(advance(&luaObject2, 20), &luaObject2, kText_parentID)));
                EntityHandleTable* result{};
                if (!exe::LuaObject_IsInteger(advance(&luaObject2, 44))) {
                    if (!exe::LuaObject_IsString(advance(&luaObject2, 44))) {
                        resolve = nullptr;
                        break;
                    }
                    result = exe::function_BF8417(exe::LuaObject_GetString(advance(&luaObject2, 44)));
                }
                else {
                    result = exe::LuaObject_GetInteger(advance(&luaObject2, 44));
                }
                if (s32(addressOf(result)) < 0) {
                    resolve = nullptr;
                    break;
                }
                resolve = exe::EntityHandleTable_Resolve(result);
                at<s32>(&string, 8) = addressOf(resolve);
            }
            else {
                resolve = exe::LuaTable_GetPtrField(advance(&luaObject2, 44));
                at<s32>(&string, 8) = addressOf(resolve);
            }
            if (resolve) {
                value3 &= 0xFF00FFFFu;
                exe::MovieCameraKeyframe_SetEntity(self, resolve);
                self->field_24 = self->startF0.observer_14.address != 0;
            }
        } while (false);
        exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 44), exe::LuaObject_GetByName(advance(&luaObject2, 20), &luaObject2, kText_terrainavoid)));
        if (exe::LuaObject_IsBoolean(advance(&luaObject2, 44))) self->field_D9 = exe::LuaObject_GetBoolean(advance(&luaObject2, 44));
        exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 44), exe::LuaObject_GetByName(advance(&luaObject2, 20), &luaObject2, kText_deckpos)));
        EntityHandleTable* isInteger = pointer<EntityHandleTable>(exe::LuaObject_IsInteger(advance(&luaObject2, 44)));
        bool leave2 = false;
        if (u8(addressOf(isInteger)) == 0) {
            self->field_34 = g_F87574;
            self->field_38 = g_F87578;
            self->field_3C = g_F8757C;
            if (self->field_28 == 0 && value3 >> 24 == 0u) {
                if (!resolve || self->startF0.observer_14) {
                    exe::LuaObject_Destruct(advance(&luaObject2, 44), isInteger);
                    if (self->field_27 != 0 && u8(value3 >> 16) != 0) {
                        leave2 = true;
                    }
                    else {
                        leave = true;
                        leave2 = true;
                    }
                }
            }
            else {
                exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 44), exe::LuaObject_GetByName(advance(&luaObject2, 20), &luaObject2, kText_pos)));
                const bool isNil = exe::LuaObject_IsNil(advance(&luaObject2, 44));
                if (!isNil) {
                    value3 = (value3 & 0xFF00FFFFu) | isNil * 65536;
                    if (!exe::LuaObject_IsVector3Table(advance(&luaObject2, 44))) {
                        self->field_34 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&luaObject2, 44), &luaObject2, 1));
                        exe::LuaObject_Destruct(&luaObject2, 0);
                        self->field_38 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&luaObject2, 44), &luaObject2, 2));
                        exe::LuaObject_Destruct(&luaObject2, 0);
                        self->field_3C = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&luaObject2, 44), &luaObject2, 3));
                        exe::LuaObject_Destruct(&luaObject2, 0);
                    }
                    else {
                        auto* xyz = exe::LuaTable_ReadXyz(&luaObject2.field_44, advance(&luaObject2, 44));
                        self->field_34 = xyz->x;
                        self->field_38 = xyz->y;
                        self->field_3C = xyz->z;
                    }
                }
                exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 44), exe::LuaObject_GetByName(advance(&luaObject2, 20), &luaObject2, kText_polar)));
                const bool isNil2 = exe::LuaObject_IsNil(advance(&luaObject2, 44));
                if (!isNil2) {
                    value3 = (value3 & 0xFF00FFFFu) | isNil2 * 65536;
                    luaObject2.accuracy90percentRange = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&luaObject2, 44), &luaObject2, 1));
                    exe::LuaObject_Destruct(&luaObject2, 0);
                    luaObject2.field_60 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&luaObject2, 44), &luaObject2, 2)) * 0.017453292f;
                    exe::LuaObject_Destruct(&luaObject2, 0);
                    string.length = bitsOf(exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&luaObject2, 44), &luaObject2, 3)) * 0.017453292f);
                    exe::LuaObject_Destruct(&luaObject2, 0);
                    at<float>(&string, 8) = float(std::sin(double(floatOf(string.length))));
                    luaObject2.field_44.length = bitsOf(at<float>(&string, 8));
                    luaObject2.field_40 = float(std::cos(double(luaObject2.field_60)));
                    const float x = self->field_34 - floatOf(luaObject2.field_44.length) * luaObject2.accuracy90percentRange * luaObject2.field_40;
                    self->field_34 = x;
                    luaObject2.field_40 = float(std::sin(double(luaObject2.field_60)));
                    self->field_38 = luaObject2.field_40 * luaObject2.accuracy90percentRange + self->field_38;
                    at<float>(&string, 8) = float(std::cos(double(floatOf(string.length))));
                    luaObject2.field_44.length = bitsOf(at<float>(&string, 8));
                    string.length = bitsOf(float(std::cos(double(luaObject2.field_60))));
                    const float x2 = floatOf(luaObject2.field_44.length) * luaObject2.accuracy90percentRange * floatOf(string.length) + self->field_3C;
                    self->field_3C = x2;
                }
                exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 44), exe::LuaObject_GetByName(advance(&luaObject2, 20), &luaObject2, kText_relativetotarget)));
                const bool isNil3 = exe::LuaObject_IsNil(advance(&luaObject2, 44));
                if (!isNil3 && self->field_28 != isNil3) self->field_E8 = exe::LuaObject_GetBoolean(advance(&luaObject2, 44));
                exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 44), exe::LuaObject_GetByName(advance(&luaObject2, 20), &luaObject2, kText_upvector)));
                const bool isNil4 = exe::LuaObject_IsNil(advance(&luaObject2, 44));
                if (!isNil4) {
                    value3 = (value3 & 0xFF00FFFFu) | isNil4 * 65536;
                    if (!exe::LuaObject_IsVector3Table(advance(&luaObject2, 44))) {
                        self->field_58 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&luaObject2, 44), &luaObject2, 1));
                        exe::LuaObject_Destruct(&luaObject2, 0);
                        self->field_5C = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&luaObject2, 44), &luaObject2, 2));
                        exe::LuaObject_Destruct(&luaObject2, 0);
                        self->field_60 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&luaObject2, 44), &luaObject2, 3));
                        exe::LuaObject_Destruct(&luaObject2, 0);
                    }
                    else {
                        auto* xyz2 = exe::LuaTable_ReadXyz(&luaObject2.field_44, advance(&luaObject2, 44));
                        self->field_58 = xyz2->x;
                        self->field_5C = xyz2->y;
                        self->field_60 = xyz2->z;
                    }
                }
                exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 44), exe::LuaObject_GetByName(advance(&luaObject2, 20), &luaObject2, kText_modifier)));
                isInteger = pointer<EntityHandleTable>(exe::LuaObject_IsNil(advance(&luaObject2, 44)));
                if (u8(addressOf(isInteger)) == 0) {
                    EntityHandleTable* result2{};
                    bool leave3{};
                    char* characters2{};
                    do {
                        value3 = (value3 & 0xFF00FFFFu) | u8(addressOf(isInteger)) * 65536;
                        exe::LuaObject_Construct(&luaObject2);
                        exe::LuaObject_Destruct(&luaObject2.field_44, exe::LuaObject_Assign(&luaObject2, exe::LuaObject_GetByName(advance(&luaObject2, 44), &luaObject2.field_44, kText_name)));
                        exe::NativeString_Assign(&string, exe::LuaObject_GetString(&luaObject2));
                        leave3 = false;
                        if (exe::NativeString_EqualsCStringInsensitive(&string, kText_goaround) == 0) {
                            bool leave4{};
                            do {
                                leave4 = false;
                                if (exe::NativeString_EqualsCStringInsensitive(&string, kText_gamecamera) == 0) {
                                    result2 = pointer<EntityHandleTable>(exe::NativeString_EqualsCStringInsensitive(&string, kText_fpscamera));
                                    if (u8(addressOf(result2)) == 0) {
                                        characters2 = string.characters.get();
                                        if (characters2) {
                                            leave4 = true;
                                            break;
                                        }
                                        isInteger = exe::LuaObject_Destruct(&luaObject2, result2);
                                        if (resolve && !self->startF0.observer_14) {
                                            leave3 = true;
                                            leave4 = true;
                                            break;
                                        }
                                        exe::LuaObject_Destruct(advance(&luaObject2, 44), isInteger);
                                        if (self->field_27 != 0 && u8(value3 >> 16) != 0) {
                                            leave2 = true;
                                            leave3 = true;
                                            leave4 = true;
                                            break;
                                        }
                                        leave = true;
                                        leave2 = true;
                                        leave3 = true;
                                        leave4 = true;
                                        break;
                                    }
                                    const s32 allocate2 = addressOf(allocate(124u));
                                    luaObject2.field_44.length = allocate2;
                                    if (allocate2 != 0) {
                                        result2 = exe::GameCameraModifier_Construct(allocate2, 1);
                                        break;
                                    }
                                }
                                else {
                                    const s32 allocate3 = addressOf(allocate(124u));
                                    luaObject2.field_44.length = allocate3;
                                    if (allocate3 != 0) {
                                        result2 = exe::GameCameraModifier_Construct(allocate3, 0);
                                        break;
                                    }
                                }
                                result2 = nullptr;
                            } while (false);
                            if (leave4) break;
                            self->field_CC = 0.0f;
                            self->field_25 = 1;
                        }
                        else {
                            const s32 allocate4 = addressOf(allocate(100u));
                            luaObject2.field_44.length = allocate4;
                            if (allocate4 == 0) {
                                result2 = nullptr;
                            }
                            else {
                                result2 = exe::GoAroundModifier_Construct(allocate4);
                            }
                        }
                        if (!result2) {
                            characters2 = string.characters.get();
                            if (!characters2) {
                                isInteger = exe::LuaObject_Destruct(&luaObject2, result2);
                                if (resolve && !self->startF0.observer_14) {
                                    leave3 = true;
                                }
                                else {
                                    exe::LuaObject_Destruct(advance(&luaObject2, 44), isInteger);
                                    if (self->field_27 != 0 && u8(value3 >> 16) != 0) {
                                        leave2 = true;
                                        leave3 = true;
                                    }
                                    else {
                                        leave = true;
                                        leave2 = true;
                                        leave3 = true;
                                    }
                                }
                            }
                        }
                        else {
                            exe::MovieKeyframe_SetModifier(self, result2);
                            result2 = callVirtual<EntityHandleTable*>(result2, 7, {advance(&luaObject2, 44)});
                            characters2 = string.characters.get();
                            if (!characters2) {
                                isInteger = exe::LuaObject_Destruct(&luaObject2, result2);
                                if (resolve && !self->startF0.observer_14) {
                                    leave3 = true;
                                }
                                else {
                                    exe::LuaObject_Destruct(advance(&luaObject2, 44), isInteger);
                                    if (self->field_27 != 0 && u8(value3 >> 16) != 0) {
                                        leave2 = true;
                                        leave3 = true;
                                    }
                                    else {
                                        leave = true;
                                        leave2 = true;
                                        leave3 = true;
                                    }
                                }
                            }
                        }
                    } while (false);
                    if (!leave3) {
                        const s32 value4 = string.length + 1;
                        auto* singleton = exe::SizedStoragePool_GetSingleton(characters2);
                        result2 = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, value4, 1);
                        isInteger = exe::LuaObject_Destruct(&luaObject2, result2);
                        if (!resolve || self->startF0.observer_14) {
                            exe::LuaObject_Destruct(advance(&luaObject2, 44), isInteger);
                            if (self->field_27 != 0 && u8(value3 >> 16) != 0) {
                                leave2 = true;
                            }
                            else {
                                leave = true;
                                leave2 = true;
                            }
                        }
                    }
                }
                else if (!resolve || self->startF0.observer_14) {
                    exe::LuaObject_Destruct(advance(&luaObject2, 44), isInteger);
                    if (self->field_27 != 0 && u8(value3 >> 16) != 0) {
                        leave2 = true;
                    }
                    else {
                        leave = true;
                        leave2 = true;
                    }
                }
            }
        }
        else {
            value3 &= 0xFF00FFFFu;
            self->field_2C = 3;
            self->field_26 = 0;
            isInteger = exe::LuaObject_GetInteger(advance(&luaObject2, 44));
            if (!self->startF0.observer_14) {                                // memreview: "deckpos" of a unit that is dead
                x32::glog("movie camera: deckpos of a unit that is gone, the place stays");
                exe::LuaObject_Destruct(advance(&luaObject2, 44), isInteger);
                leave = leave2 = true;
            }
            else {
            auto* vehicleCameraArray_BC = self->startF0.observer_14->field_538->vehicleCameraArray_BC.get();
            const s32 value_4 = vehicleCameraArray_BC->field_4;
            EntityHandleTable* entityHandleTable = pointer<EntityHandleTable>(value_4 - 1);
            if (s32(addressOf(isInteger)) >= 0) {
                if (s32(addressOf(isInteger)) <= s32(addressOf(entityHandleTable))) entityHandleTable = isInteger;
            }
            else {
                entityHandleTable = nullptr;
            }
            if (s32(addressOf(entityHandleTable)) >= value_4) {
                isInteger = exe::VehicleCameraArray_Resize(vehicleCameraArray_BC, 8, &entityHandleTable->field_1);
            }
            const s32 value_28 = self->field_28;
            std::memcpy(&luaObject2.field_64, pointer<void>(s32(addressOf(entityHandleTable)) * 92 + vehicleCameraArray_BC->field_0 + 8), 64u);
            if (value_28 == 0) {
                string.length = bitsOf(luaObject2.field_84 * 1e+03f);
                luaObject2.field_40 = luaObject2.field_88 * 1e+03f;
                luaObject2.accuracy90percentRange = 1e+03f * luaObject2.field_8C;
                string.length = bitsOf(luaObject2.unique + floatOf(string.length));
                luaObject2.field_40 = luaObject2.field_98 + luaObject2.field_40;
                luaObject2.accuracy90percentRange = luaObject2.field_9C + luaObject2.accuracy90percentRange;
                self->field_34 = floatOf(string.length);
                self->field_38 = luaObject2.field_40;
                self->field_3C = luaObject2.accuracy90percentRange;
            }
            else {
                self->field_34 = luaObject2.unique;
                self->field_38 = luaObject2.field_98;
                self->field_3C = luaObject2.field_9C;
            }
            resolve = pointer<EntityPose>(at<s32>(&string, 8));
            self->field_58 = luaObject2.field_74;
            self->field_5C = luaObject2.field_78;
            self->field_60 = luaObject2.field_7C;
            if (!resolve || self->startF0.observer_14) {
                exe::LuaObject_Destruct(advance(&luaObject2, 44), isInteger);
                if (self->field_27 != 0 && u8(value3 >> 16) != 0) {
                    leave2 = true;
                }
                else {
                    leave = true;
                    leave2 = true;
                }
            }
            }
        }
        if (!leave2) {
            if (resolve->worldValid == 0) isInteger = exe::EntityPose_RefreshWorld(resolve, isInteger);
            self->field_34 += resolve->field_FC;
            self->field_38 = resolve->field_100 + self->field_38;
            self->field_3C = resolve->field_104 + self->field_3C;
            exe::LuaObject_Destruct(advance(&luaObject2, 44), isInteger);
            if (self->field_27 == 0 || u8(value3 >> 16) == 0) leave = true;
        }
    }
    if (!leave) self->field_D8 = 1;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 20), exe::LuaObject_GetByName(luaObject, &luaObject2, kText_starttime)));
    if (exe::LuaObject_IsNumber(advance(&luaObject2, 20))) self->field_F0 = exe::LuaObject_GetNumber(advance(&luaObject2, 20));
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 20), exe::LuaObject_GetByName(luaObject, &luaObject2, kText_blendtime)));
    if (exe::LuaObject_IsNumber(advance(&luaObject2, 20))) self->field_F4 = exe::LuaObject_GetNumber(advance(&luaObject2, 20));
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 20), exe::LuaObject_GetByName(luaObject, &luaObject2, kText_flyalt)));
    if (!exe::LuaObject_IsNil(advance(&luaObject2, 20))) self->field_DC = 1;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 20), exe::LuaObject_GetByName(luaObject, &luaObject2, kText_maxcamspeed)));
    if (!exe::LuaObject_IsNil(advance(&luaObject2, 20))) self->field_E0 = exe::LuaObject_GetNumber(advance(&luaObject2, 20));
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 20), exe::LuaObject_GetByName(luaObject, &luaObject2, kText_linearblend)));
    if (exe::LuaObject_IsNumber(advance(&luaObject2, 20))) {
        string.length = bitsOf(1.0f - exe::LuaObject_GetNumber(advance(&luaObject2, 20)));
        float length2{};
        if (0.0f > floatOf(string.length)) {
            length2 = 0.0f;
        }
        else {
            length2 = floatOf(string.length);
            if (length2 > 1.0f) length2 = 1.0f;
        }
        self->field_D4 = length2;
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 20), exe::LuaObject_GetByName(luaObject, &luaObject2, kText_nonlinearblend)));
    if (exe::LuaObject_IsNumber(advance(&luaObject2, 20))) {
        string.length = bitsOf(exe::LuaObject_GetNumber(advance(&luaObject2, 20)));
        float length3{};
        if (0.0f > floatOf(string.length)) {
            length3 = 0.0f;
        }
        else {
            length3 = floatOf(string.length);
            if (length3 > 1.0f) length3 = 1.0f;
        }
        self->field_D4 = length3;
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 20), exe::LuaObject_GetByName(luaObject, &luaObject2, kText_zoom)));
    if (exe::LuaObject_IsNumber(advance(&luaObject2, 20))) self->field_C4 = exe::LuaObject_GetNumber(advance(&luaObject2, 20));
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 20), exe::LuaObject_GetByName(luaObject, &luaObject2, kText_smoothtime)));
    if (exe::LuaObject_IsNumber(advance(&luaObject2, 20))) self->field_CC = exe::LuaObject_GetNumber(advance(&luaObject2, 20));
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 20), exe::LuaObject_GetByName(luaObject, &luaObject2, kText_finishscript)));
    if ((self->field_28 != 0 || value3 >> 24 != 0u) && exe::LuaObject_IsString(advance(&luaObject2, 20))) {
        exe::NativeString_AssignCString(&self->field_FC, exe::LuaObject_GetString(advance(&luaObject2, 20)));
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(advance(&luaObject2, 20), exe::LuaObject_GetByName(luaObject, &luaObject2, kText_event)));
    EntityHandleTable* isTable = pointer<EntityHandleTable>(exe::LuaObject_IsTable(advance(&luaObject2, 20)));
    if (u8(addressOf(isTable)) != 0 && (self->field_28 != 0 || value3 >> 24 != 0u)) {
        do {
            exe::LuaObject_Destruct(&luaObject2, exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&luaObject2, 20), &luaObject2, kText_type))));
            s32 construct{};
            if (exe::NativeString_EqualsCStringInsensitive(&string, kText_noparent) == 0) {
                if (exe::NativeString_EqualsCStringInsensitive(&string, kText_noentity) == 0) {
                    if (exe::NativeString_EqualsCStringInsensitive(&string, kText_killed) == 0) {
                        isTable = pointer<EntityHandleTable>(exe::NativeString_EqualsCStringInsensitive(&string, kText_sunk));
                        if (u8(addressOf(isTable)) == 0) break;
                        auto* allocate5 = as<KeyframeEventSunk>(allocate(44u));
                        if (!allocate5) {
                            construct = 0;
                        }
                        else {
                            construct = exe::KeyframeEventSunk_Construct(allocate5);
                        }
                        exe::KeyframeEventSunk_SetEntity(construct, self->startF0.observer_14);
                        exe::LuaObject_Destruct(advance(&luaObject2, 44), exe::NativeString_AssignCString(&string, exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&luaObject2, 20), advance(&luaObject2, 44), kText_function))));
                        exe::KeyframeEvent_SetFunction(construct, &string);
                        luaObject2.field_44.length = bitsOf(exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&luaObject2, 20), advance(&luaObject2, 164), kText_depth)));
                        isTable = exe::LuaObject_Destruct(advance(&luaObject2, 164), 0);
                        pointer<KeyframeEventSunk>(construct)->field_28 = floatOf(luaObject2.field_44.length);
                    }
                    else {
                        auto* allocate6 = as<KeyframeEventKilled>(allocate(40u));
                        if (!allocate6) {
                            construct = 0;
                        }
                        else {
                            construct = exe::KeyframeEventKilled_Construct(allocate6);
                        }
                        exe::KeyframeEventKilled_SetEntity(construct, self->startF0.observer_14);
                        exe::LuaObject_Destruct(advance(&luaObject2, 44), exe::NativeString_AssignCString(&string, exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&luaObject2, 20), advance(&luaObject2, 44), kText_function))));
                        isTable = exe::KeyframeEvent_SetFunction(construct, &string);
                    }
                }
                else {
                    auto* allocate7 = as<KeyframeEventNoEntity>(allocate(40u));
                    if (!allocate7) {
                        construct = 0;
                    }
                    else {
                        construct = exe::KeyframeEventNoEntity_Construct(allocate7);
                    }
                    exe::KeyframeEventNoEntity_SetEntity(construct, self->startF0.observer_14);
                    exe::LuaObject_Destruct(advance(&luaObject2, 44), exe::NativeString_AssignCString(&string, exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&luaObject2, 20), advance(&luaObject2, 44), kText_function))));
                    isTable = exe::KeyframeEvent_SetFunction(construct, &string);
                }
            }
            else {
                construct = addressOf(allocate(40u));
                if (construct == 0) {
                    luaObject2.accuracy90percentRange = 0.0f;
                    construct = 0;
                }
                else {
                    pointer<KeyframeEventSunk>(construct)->field_4 = 0;
                    pointer<KeyframeEventSunk>(construct)->field_8 = 0;
                    pointer<KeyframeEventSunk>(construct)->field_C = 0;
                    pointer<KeyframeEventSunk>(construct)->table = kTable_MovieCameraKeyframe;
                    pointer<KeyframeEventSunk>(construct)->field_10.field_4 = 0;
                    pointer<KeyframeEventSunk>(construct)->field_10.field_8 = 0;
                    pointer<KeyframeEventSunk>(construct)->field_10.field_C = 0;
                    pointer<KeyframeEventSunk>(construct)->field_10.observer_14.address = 0;
                    pointer<KeyframeEventSunk>(construct)->field_10.field_10 = 1;
                    pointer<KeyframeEventSunk>(construct)->field_10.field_0 = kTable_FrontEndManager;
                    luaObject2.accuracy90percentRange = floatOf(construct);
                }
                auto* observer_142 = self->startF0.observer_14.get();
                auto* observer_143 = pointer<KeyframeEventSunk>(construct)->field_10.observer_14.get();
                Object_2* object5 = pointer<Object_2>(construct + 16);
                if (observer_143 != observer_142) {
                    if (observer_143) exe::Observer_UnregisterPair(observer_143, object5);
                    object5->observer_14.address = addressOf(observer_142);
                    if (observer_142) exe::Observer_RegisterPair(observer_142, object5);
                }
                exe::LuaObject_Destruct(advance(&luaObject2, 44), exe::NativeString_AssignCString(&string, exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&luaObject2, 20), advance(&luaObject2, 44), kText_function))));
                isTable = exe::KeyframeEvent_SetFunction(luaObject2.accuracy90percentRange, &string);
            }
            if (construct != 0) {
                const s32 value_EC = self->field_EC;
                if (value_EC != construct) {
                    if (value_EC != 0) isTable = callVirtual<EntityHandleTable*>(pointer<void>(value_EC), 0, {1});
                    self->field_EC = construct;
                }
            }
        } while (false);
        string.destroy();
    }
    luaObject2.field_58.destroy();
    exe::LuaObject_Destruct(advance(&luaObject2, 20), isTable);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera::MovieCameraKeyframe_ParseLua), "auto_script", "MovieCameraKeyframe_ParseLua", GAME_MEMBER(MovieCameraKeyframe_ParseLua)},
};
extern "C" const x32::Fn k3a_007A0EB0 = GAME_MEMBER(MovieCameraKeyframe_ParseLua); extern "C" void k3_007A0EB0(x32::Cpu& c) { k3a_007A0EB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
