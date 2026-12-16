// xaia0b420_lc1g_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xaia0b420_lc1g_calls.h"

namespace game::xaia0b420_lc1g {
namespace {
// A0B420
// to polish: block left with break, long
s32 AiDebug_WriteVsTableFrom(AiDebug* self) {
    u8 local3[256]{};
    const s32 value = s32(addressOf(local3) - addressOf(self));
    s32 value_0{};
    do {
        value_0 = self->items_0[0];
        at<u8>(self, value) = u8(value_0);
        self = advance(self, 1);
    } while (u8(value_0) != 0);
    const s32 value2 = s32(std::strlen(as<char>(local3)));
    for (s32 i = 0; i < value2; ++i) {
        const s32 local32 = local3[i];
        if (u8(local32) == 40 || u8(local32) == 41 || u8(local32) == 44) local3[i] = 32;
    }
    if (value2 <= 0) return 0;
    s32 value3 = 0;
    while (local3[value3] == 32) {
        ++value3;
        if (value3 >= value2) return value3;
    }
    if (value3 >= value2) return value3;
    auto* vehicleClass = as<VehicleClass>(&local3[0] + value3);
    while (local3[value3] != 32) {
        ++value3;
        if (value3 >= value2) return value3;
    }
    if (value3 >= value2) return value3;
    local3[value3] = 0;
    s32 result = value3 + 1;
    if (result >= value2) return result;
    while (local3[result] == 32) {
        ++result;
        if (result >= value2) return result;
    }
    if (result >= value2) return result;
    auto* child_4 = as<VehicleClass>(&local3[0] + result);
    struct { Object_3 part; u8 rest[4]; } local_{};
    Object_3& local = local_.part;
    local.field_4.address = addressOf(child_4);
    bool leave = false;
    do {
        if (local3[result] == 32) {
            leave = true;
            break;
        }
        ++result;
    } while (result < value2);
    u32 value4{};
    if (!leave) {
        value4 = 0u;
    }
    else if (result >= value2) {
        value4 = 0u;
    }
    else {
        local3[result] = 0;
        ++result;
        if (result >= value2) {
            value4 = 0u;
        }
        else {
            while (local3[result] == 32) {
                ++result;
                if (result >= value2) break;
            }
            result = exe::function_BF75B3(&local3[0] + result, kText_all, 3);
            value4 = (result == 0) * 0x1000000;
        }
    }
    const u32 value5 = (result & 0xFFFFFF00u) | vehicleClass->vtable;
    const bool yes = s8(value5) >= 48 && s8(value5) <= 57;
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    do {
        const s32 value6 = (value5 & 0xFFFFFF00u) | child_4->vtable;
        if (s8(value6) >= 48) {
            at<u8>(&string, 11) = 1;
            if (s8(value6) <= 57) break;
        }
        at<u8>(&string, 11) = 0;
    } while (false);
    struct { Object_5 part; u8 rest[212]; } local2_{};
    Object_5& local2 = local2_.part;
    exe::LuaObject_Destruct(&local2.field_50, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local2.field_50), &local2.field_64, kText_VehicleClass));
    Object_10* isTable = pointer<Object_10>(exe::LuaObject_IsTable(&local2.field_64));
    struct { Object_7 part; u8 rest[254]; } local4_{};
    Object_7& local4 = local4_.part;
    struct { Object_8 part; u8 rest[116]; } local5_{};
    Object_8& local5 = local5_.part;
    if (u8(addressOf(isTable)) != 0) {
        exe::sprintf(as<Object_6>(local2.items_78), kText_aiVStable__s_from__s_txt, vehicleClass, child_4);
        const s32 fopen = exe::fopen(as<Object_6>(local2.items_78), kText_wt);
        local2.field_2C = fopen;
        local2.field_20.address = 0;
        local2.field_24.address = 0;
        local2.field_28 = 0;
        local2.field_4.address = 0;
        local2.field_8.address = 0;
        local2.field_C = 0;
        string.length = 0;
        string.characters.address = 0;
        exe::sprintf(as<Object_6>(local2.items_78), kText_s_VS_s, vehicleClass, child_4);
        exe::function_BFB08B(as<Object_6>(local2.items_78), s32(std::strlen(as<char>(as<Object_6>(local2.items_78)))), 1, fopen);
        s32 value7{};
        if (!yes) {
            s32 value8 = s32(std::strlen(as<char>(vehicleClass)));
            if (s32(std::strlen(as<char>(vehicleClass))) >= 0) {
                const s32 value9 = s32(addressOf(vehicleClass) - addressOf(&local4));
                for (;;) {
                    const bool result2 = exe::function_BF924E(s8(at<u8>(&local4, value9 + value8)));
                    const s32 value10 = value8 - 1;
                    local4.items_1[value10] = result2;
                    if (value8 - 1 < 0) break;
                    value8 = value10;
                }
            }
            value7 = 0;
            bool leave2 = false;
            do {
                const s32 entry_E0CD80 = table_E0CD80[value7];
                const s32 strcmp = exe::strcmp(&local4, entry_E0CD80);
                if (strcmp == 0) {
                    leave2 = true;
                    break;
                }
                ++value7;
            } while (value7 < 97);
            if (!leave2) {
                value7 = yes;
            }
            else if (value7 >= 0) {
                exe::LuaObject_Construct(&local.field_8);
                local.vehicleClass_0.address = 0;
                VehicleClass* vehicleClass2 = nullptr;
                VehicleClassRegistry* vehicleClassRegistry{};
                Object_10* child_20{};
                Object_12* singleton{};
                Object_10* child_24{};
                s32 value_10{};
                Object_10* isTable2{};
                do {
                    do {
                        exe::LuaObject_Destruct(&local2.field_50, exe::LuaObject_Assign(&local.field_8, exe::LuaObject_GetByIndex(&local2.field_64, &local2.field_50, vehicleClass2)));
                        isTable2 = pointer<Object_10>(exe::LuaObject_IsTable(&local.field_8));
                        if (u8(addressOf(isTable2)) != 0) {
                            if (value4 >> 24 == 0u) {
                                singleton = exe::VehicleClassRegistry_GetSingleton(0);
                                value_10 = singleton->items_10[s32(addressOf(vehicleClass2))];
                                vehicleClassRegistry = &singleton->field_4;
                                if (value_10 >= singleton->field_8) exe::VehicleClassRegistry_ResizeCache(vehicleClassRegistry, value_10 + 1);
                                isTable2 = vehicleClassRegistry->slots.get();
                                if (at<s32>(isTable2, value_10 * 4) == 0) break;
                            }
                            isTable2 = callVirtual<Object_10*>(exe::VehicleClass_GetOrCreate(vehicleClass2, 1, value7), 6, {value7});
                            if (u8(addressOf(isTable2)) != 0) {
                                child_20 = local2.field_20.get();
                                child_24 = local2.field_24.get();
                                if (child_20 && u32(s32(addressOf(child_24) - addressOf(child_20)) >> 2) < u32(local2.field_28 - s32(addressOf(child_20)) >> 2)) {
                                    isTable2 = as<Object_10>(&child_24->field_4);
                                    child_24->vehicleClass_0[0].address = addressOf(vehicleClass2);
                                    local2.field_24.address = addressOf(isTable2);
                                }
                                else {
                                    isTable2 = exe::function_441F30(&local2.field_1C, &local2.field_30, &local2.field_1C, child_24, &local);
                                }
                            }
                        }
                    } while (false);
                    vehicleClass2 = advance(vehicleClass2, 1);
                    local.vehicleClass_0.address = addressOf(vehicleClass2);
                } while (s32(addressOf(vehicleClass2)) < 256);
                exe::LuaObject_Destruct(&local.field_8, isTable2);
                child_4 = local.field_4.get();
            }
        }
        else {
            local.field_4.address = addressOf(exe::function_BF8417(vehicleClass));
            exe::function_442190(&local2.field_1C, &local.field_4);
            value7 = yes;
        }
        s32 length2{};
        if (at<u8>(&string, 11) == 0) {
            s32 value11 = s32(std::strlen(as<char>(child_4)));
            if (s32(std::strlen(as<char>(child_4))) >= 0) {
                const s32 value12 = s32(addressOf(child_4) - addressOf(&local4));
                for (;;) {
                    const bool result3 = exe::function_BF924E(s8(at<u8>(&local4, value12 + value11)));
                    const s32 value13 = value11 - 1;
                    local4.items_1[value13] = result3;
                    if (value11 - 1 < 0) break;
                    value11 = value13;
                }
            }
            length2 = 0;
            bool leave3 = false;
            do {
                const s32 entry_E0CD802 = table_E0CD80[length2];
                const s32 strcmp2 = exe::strcmp(&local4, entry_E0CD802);
                if (strcmp2 == 0) {
                    leave3 = true;
                    break;
                }
                ++length2;
            } while (length2 < 97);
            if (!leave3) {
                length2 = value7;
            }
            else if (length2 >= 0) {
                exe::LuaObject_Construct(&local.field_8);
                local.vehicleClass_0.address = 0;
                VehicleClass* vehicleClass3 = nullptr;
                VehicleClassRegistry* vehicleClassRegistry2{};
                Ref<VehicleClass>* child_42{};
                Object_12* singleton2{};
                Object_10* child_8{};
                s32 value_102{};
                Object_10* isTable3{};
                do {
                    do {
                        exe::LuaObject_Destruct(&local2.field_50, exe::LuaObject_Assign(&local.field_8, exe::LuaObject_GetByIndex(&local2.field_64, &local2.field_50, vehicleClass3)));
                        isTable3 = pointer<Object_10>(exe::LuaObject_IsTable(&local.field_8));
                        if (u8(addressOf(isTable3)) != 0) {
                            if (value4 >> 24 == 0u) {
                                singleton2 = exe::VehicleClassRegistry_GetSingleton(0);
                                value_102 = singleton2->items_10[s32(addressOf(vehicleClass3))];
                                vehicleClassRegistry2 = &singleton2->field_4;
                                if (value_102 >= singleton2->field_8) exe::VehicleClassRegistry_ResizeCache(vehicleClassRegistry2, value_102 + 1);
                                isTable3 = pointer<Object_10>(at<s32>(vehicleClassRegistry2->slots, value_102 * 4) != 0 ? -1 : 0);
                                if (!(addressOf(isTable3) & 0xF8A0BDu)) break;
                            }
                            isTable3 = callVirtual<Object_10*>(exe::VehicleClass_GetOrCreate(vehicleClass3, 1, length2), 6, {length2});
                            if (u8(addressOf(isTable3)) != 0) {
                                child_42 = local2.field_4.get();
                                child_8 = local2.field_8.get();
                                if (child_42 && u32(s32(addressOf(child_8) - addressOf(child_42)) >> 2) < u32(local2.field_C - s32(addressOf(child_42)) >> 2)) {
                                    isTable3 = as<Object_10>(&child_8->field_4);
                                    child_8->vehicleClass_0[0].address = addressOf(vehicleClass3);
                                    local2.field_8.address = addressOf(isTable3);
                                }
                                else {
                                    isTable3 = exe::function_441F30(&local2, &local2.field_30, &local2, child_8, &local);
                                }
                            }
                        }
                    } while (false);
                    vehicleClass3 = advance(vehicleClass3, 1);
                    local.vehicleClass_0.address = addressOf(vehicleClass3);
                } while (s32(addressOf(vehicleClass3)) < 256);
                exe::LuaObject_Destruct(&local.field_8, isTable3);
            }
        }
        else {
            auto* result4 = exe::function_BF8417(child_4);
            auto* child_43 = local2.field_4.get();
            auto* child_82 = local2.field_8.get();
            local.field_4.address = addressOf(result4);
            if (child_43 && u32(s32(addressOf(child_82) - addressOf(child_43)) >> 2) < u32(local2.field_C - s32(addressOf(child_43)) >> 2)) {
                child_82->vehicleClass_0[0].address = addressOf(result4);
                local2.field_8.address = addressOf(&child_82->field_4);
                length2 = value7;
            }
            else {
                exe::function_441F30(&local2, &local2.field_30, &local2, child_82, &local.field_4);
                length2 = value7;
            }
        }
        local.vehicleClass_0.address = 0;
        VehicleClass* vehicleClass_0 = nullptr;
        float x{};
        char* p{};
        char* singleton3{};
        VehicleClass* vehicleClass4{};
        char* singleton4{};
        char* child_0{};
        s32 value_103{};
        char* characters{};
        s32 value14{};
        s32 value15{};
        s32 value16{};
        s32 length3{};
        Object_14* child_48{};
        s32 value_5C{};
        float x_64{};
        char* characters2{};
        s32 value17{};
        s32 value18{};
        AiDebug* aiDebug_3C{};
        u32 value19{};
        AiDebug* orCreate{};
        char* singleton5{};
        float x_50{};
        s32 value20{};
        char* characters3{};
        s32 value21{};
        s32 value_104{};
        s32 value_C{};
        Ref<VehicleClass>* child_44{};
        bool leave4{};
        char* singleton6{};
        char* characters4{};
        u32 value22{};
        s32 length4{};
        char* singleton7{};
        Object_6* object2{};
        s32 value23{};
        s32 length5{};
        char* characters5{};
        u32 value24{};
        char* singleton8{};
        char* allocateBlock{};
        s32 value_105{};
        float classWeightForClassId{};
        s32 length6{};
        s32 value25{};
        Object_6* object{};
        char* child_02{};
        Object_13* child_10{};
        VehicleClass* vehicleClass5{};
        s32 value_C2{};
        char* characters6{};
        Object_15* object3{};
        for (;;) {
            auto* child_202 = local2.field_20.get();
            if (!child_202 || addressOf(vehicleClass_0) >= u32(s32(local2.field_24.address - addressOf(child_202)) >> 2)) break;
            auto* orCreate2 = exe::VehicleClass_GetOrCreate(at<s32>(child_202, s32(addressOf(vehicleClass_0)) * 4), 1, length2);
            local2.aiDebug_3C.address = addressOf(orCreate2);
            local2.field_38 = 1;
            s32 value26{};
            if (!callVirtual<bool>(orCreate2, 6, {28})) {
                value26 = 1;
            }
            else {
                local2.field_38 = 2;
                value26 = 2;
            }
            local2.field_14 = 0;
            if (value26 > 0) {
                do {
                    value21 = local2.field_38 <= 1 ? s32(game::exe::var::strings::empty) : (local2.field_14 != 0 ? kText_neutral : kText_enemy);
                    exe::sprintf(as<Object_6>(local2.items_78), kText_s_s_target_weight_from, exe::AiDebug_NameOrEmpty(local2.aiDebug_3C), value21);
                    object2 = as<Object_6>(local2.items_78);
                    do {
                        child_02 = pointer<char>(object2->field_0);
                        object2 = advance(object2, 1);
                    } while (u8(addressOf(child_02)) != 0);
                    do {
                        length6 = string.length;
                        value16 = s32(addressOf(object2) - addressOf(advance(&local2, 121)));
                        leave4 = false;
                        if (value16 == length6) {
                            characters2 = string.characters.get();
                        }
                        else {
                            if (value16 == 0) {
                                characters6 = string.characters.get();
                                if (characters6) {
                                    singleton3 = exe::SizedStoragePool_GetSingleton(characters6);
                                    exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters6, length6 + 1, 1);
                                }
                                string.characters.address = 0;
                                string.length = 0;
                                break;
                            }
                            characters2 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(child_02), value16 + 1, 1);
                            characters3 = string.characters.get();
                            if (characters3) {
                                singleton6 = exe::SizedStoragePool_GetSingleton(characters3);
                                exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, characters3, length6 + 1, 1);
                            }
                            string.characters.address = addressOf(characters2);
                            string.length = value16;
                            characters2[value16] = 0;
                            length6 = value16;
                        }
                        if (characters2) {
                            std::memcpy(characters2, as<Object_6>(local2.items_78), u32(length6));
                            leave4 = true;
                        }
                    } while (false);
                    if (!leave4) characters2 = pointer<char>(game::exe::var::data::data_F8A728);
                    length2 = string.length;
                    exe::function_BFB08B(characters2, length2, 1, local2.field_2C);
                    local.field_C = 0;
                    local.field_10 = 0;
                    local.field_14 = 0;
                    value24 = 0u;
                    for (;;) {
                        child_44 = local2.field_4.get();
                        if (!child_44 || value24 >= u32(s32(local2.field_8.address - addressOf(child_44)) >> 2)) break;
                        orCreate = exe::VehicleClass_GetOrCreate(child_44[s32(value24)], 1, length2);
                        local5.field_0 = 0;
                        local5.field_34 = 0;
                        exe::function_A07B60(&local.field_8, &local5);
                        value_104 = local.field_10;
                        local2.field_4C = value_104;
                        object3 = pointer<Object_15>(value_104 - 120);
                        value_5C = orCreate->field_5C;
                        if (value_5C == 0) value_5C = game::exe::var::data::data_F8A728;
                        exe::strncpy(object3, value_5C, 40);
                        aiDebug_3C = local2.aiDebug_3C.get();
                        object3->field_34 = 0;
                        object3->field_4C = 0;
                        object3->field_50 = exe::Ai_TargetWeight(orCreate, orCreate->field_134, aiDebug_3C, local2.field_14);
                        classWeightForClassId = exe::Ai_ClassWeightForClassId(callVirtual<Ai*>(aiDebug_3C, 7));
                        length2 = string.length;
                        ++value24;
                        object3->field_64 = classWeightForClassId * object3->field_50;
                    }
                    value_105 = local.field_10;
                    value_C2 = local.field_C;
                    value14 = value_105 - value_C2;
                    value18 = value14 / 120;
                    exe::function_A04B40(value_C2, value_105, value18);
                    value_C = local.field_C;
                    value_103 = local.field_10;
                    if (value_C == 0) {
                        vehicleClass4 = nullptr;
                    }
                    else {
                        value23 = value_103 - value_C;
                        vehicleClass5 = pointer<VehicleClass>(value23 / 120);
                        vehicleClass4 = vehicleClass5;
                    }
                    local.field_4.address = addressOf(vehicleClass4);
                    local2.field_18 = 0;
                    if (s32(addressOf(vehicleClass4)) > 0) {
                        local2.field_10.address = 0;
                        characters5 = string.characters.get();
                        do {
                            do {
                                if (value_C != 0) {
                                    value17 = value_103 - value_C;
                                    value22 = value17 / 120;
                                    if (u32(local2.field_18) < value22) break;
                                }
                                value_103 = local.field_10;
                                value_C = local.field_C;
                            } while (false);
                            child_10 = local2.field_10.get();
                            x = at<float>(child_10, value_C + 80);
                            local2.field_48.address = addressOf(&child_10->items_0[value_C]);
                            if (x > 0.001f) {
                                do {
                                    if (value_C != 0) {
                                        value15 = value_103 - value_C;
                                        value19 = value15 / 120;
                                        if (u32(local2.field_18) < value19) break;
                                    }
                                    value_C = local.field_C;
                                } while (false);
                                exe::sprintf(as<Object_6>(local2.items_78), kText_s, &local2.field_10->items_0[value_C]);
                                local2.field_A0 = 0;
                                object = as<Object_6>(local2.items_78);
                                do {
                                    child_0 = pointer<char>(object->field_0);
                                    object = advance(object, 1);
                                } while (u8(addressOf(child_0)) != 0);
                                do {
                                    length5 = s32(addressOf(object) - addressOf(advance(&local2, 121)));
                                    if (length5 == length2) {
                                        allocateBlock = characters5;
                                        length5 = length2;
                                    }
                                    else {
                                        if (length5 == 0) {
                                            if (characters5) {
                                                singleton4 = exe::SizedStoragePool_GetSingleton(child_0);
                                                exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters5, length2 + 1, 1);
                                            }
                                            string.characters.address = 0;
                                            string.length = 0;
                                            length5 = 0;
                                            allocateBlock = nullptr;
                                            break;
                                        }
                                        allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(child_0), length5 + 1, 1);
                                        if (characters5) {
                                            singleton7 = exe::SizedStoragePool_GetSingleton(0);
                                            exe::SizedStoragePool_ReturnBlock(singleton7, singleton7, characters5, length2 + 1, 1);
                                        }
                                        string.characters.address = addressOf(allocateBlock);
                                        string.length = length5;
                                        allocateBlock[length5] = 0;
                                    }
                                    if (allocateBlock) std::memcpy(allocateBlock, as<Object_6>(local2.items_78), u32(length5));
                                } while (false);
                                child_48 = local2.field_48.get();
                                x_64 = child_48->field_64;
                                x_50 = child_48->field_50;
                                exe::sprintf(as<Object_6>(local2.items_78), kText__6_2f_6_2f, lowWord(x_50), highWord(x_50), lowWord(x_64), highWord(x_64));
                                local2.field_40.length = 0;
                                local2.field_40.characters.address = 0;
                                exe::NativeString_Resize(&local2.field_40, s32(std::strlen(as<char>(as<Object_6>(local2.items_78)))), 1);
                                characters = local2.field_40.characters.get();
                                length3 = local2.field_40.length;
                                if (characters) std::memcpy(characters, as<Object_6>(local2.items_78), u32(length3 + 1));
                                if (length3 != 0) {
                                    exe::NativeString_Resize(&string, length3 + length5, 1);
                                    std::memcpy(string.characters.get() + length5, characters, u32(length3));
                                    length5 = string.length;
                                    allocateBlock = string.characters.get();
                                }
                                if (characters) {
                                    singleton5 = exe::SizedStoragePool_GetSingleton(0);
                                    exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, characters, length3 + 1, 1);
                                }
                                local2.field_30.length = 0;
                                local2.field_30.characters.address = 0;
                                exe::NativeString_Resize(&local2.field_30, 1, 1);
                                characters4 = local2.field_30.characters.get();
                                length4 = local2.field_30.length;
                                if (characters4) std::memcpy(characters4, pointer<void>(game::exe::var::rdata::rdata_CE4390), u32(length4 + 1));
                                if (length4 != 0) {
                                    exe::NativeString_Resize(&string, length4 + length5, 1);
                                    std::memcpy(string.characters.get() + length5, characters4, u32(length4));
                                    length5 = string.length;
                                    allocateBlock = string.characters.get();
                                }
                                if (characters4) {
                                    singleton8 = exe::SizedStoragePool_GetSingleton(0);
                                    exe::SizedStoragePool_ReturnBlock(singleton8, singleton8, characters4, length4 + 1, 1);
                                }
                                p = allocateBlock ? allocateBlock : pointer<char>(game::exe::var::data::data_F8A728);
                                exe::function_BFB08B(p, length5, 1, local2.field_2C);
                                value_103 = local.field_10;
                                value_C = local.field_C;
                                length2 = length5;
                                characters5 = allocateBlock;
                            }
                            local2.field_10.address = addressOf(advance(local2.field_10.get(), 120));
                            value20 = local2.field_18 + 1;
                            local2.field_18 = value20;
                        } while (value20 < s32(local.field_4.address));
                    }
                    if (value_C != 0) exe::free(value_C);
                    value25 = local2.field_14 + 1;
                    local.field_C = 0;
                    local.field_10 = 0;
                    local.field_14 = 0;
                    local2.field_14 = value25;
                } while (value25 < local2.field_38);
            }
            local.vehicleClass_0.address = addressOf(advance(local.vehicleClass_0.get(), 1));
            vehicleClass_0 = local.vehicleClass_0.get();
        }
        exe::function_BF8081(local2.field_2C);
        string.destroy();
        auto* child_45 = local2.field_4.get();
        if (child_45) exe::free(child_45);
        isTable = local2.field_20.get();
        local2.field_4.address = 0;
        local2.field_8.address = 0;
        local2.field_C = 0;
        if (isTable) isTable = pointer<Object_10>(exe::free(isTable));
        local2.field_20.address = 0;
        local2.field_24.address = 0;
        local2.field_28 = 0;
    }
    const s32 destruct = exe::LuaObject_Destruct(&local2.field_64, isTable);
    return destruct;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::AiDebug_WriteVsTableFrom), "lanec_ai", "AiDebug_WriteVsTableFrom", GAME_MEMBER(AiDebug_WriteVsTableFrom)},
};
const bool installed = install(rows);
}  // namespace
}
