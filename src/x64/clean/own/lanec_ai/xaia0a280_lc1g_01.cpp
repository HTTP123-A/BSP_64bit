// xaia0a280_lc1g_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xaia0a280_lc1g_calls.h"

namespace game::xaia0a280_lc1g {
namespace {
// A0A280
// to polish: 42 places without a name, block left with break, long
s32 AiDebug_WriteVsTableTo(AiDebug* self) {
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    at<u8>(&string, 10) = 0;
    u8 local2[256]{};
    const s32 value = s32(addressOf(local2) - addressOf(self));
    s32 value_0{};
    do {
        value_0 = self->items_0[0];
        at<u8>(self, value) = u8(value_0);
        self = advance(self, 1);
    } while (u8(value_0) != 0);
    const s32 value2 = s32(std::strlen(as<char>(local2)));
    for (s32 i = 0; i < value2; ++i) {
        const s32 local22 = local2[i];
        if (u8(local22) == 40 || u8(local22) == 41 || u8(local22) == 44) local2[i] = 32;
    }
    if (value2 <= 0) return 0;
    s32 value3 = 0;
    struct { Object_3 part; u8 rest[204]; } local_{};
    Object_3& local = local_.part;
    struct { Object_7 part; u8 rest[254]; } local3_{};
    Object_7& local3 = local3_.part;
    struct { Object_8 part; u8 rest[116]; } local4_{};
    Object_8& local4 = local4_.part;
    u32 value4{};
    char* singleton{};
    char* singleton2{};
    Object_6* object{};
    Object_9* object2{};
    Object_11* singleton3{};
    s32 value_10{};
    s32 value5{};
    VehicleClassRegistry* vehicleClassRegistry{};
    char* child_0{};
    char* characters{};
    char* characters2{};
    s32 length2{};
    s32 value_34{};
    s32 length3{};
    Object_14* object3{};
    float x_0{};
    Object_16* object4{};
    Object_11* singleton4{};
    s32 value_18{};
    char* characters3{};
    s32 value_102{};
    s32 value6{};
    s32 length4{};
    s32 value7{};
    s32 length5{};
    VehicleClassRegistry* vehicleClassRegistry2{};
    s32 value8{};
    s32 length6{};
    AiDebug* aiDebug_C{};
    char* singleton5{};
    u32 value9{};
    Object_10* object5{};
    s32 value10{};
    s32 length7{};
    s32 value11{};
    float classWeightForClassId{};
    char* singleton6{};
    Object_17* child_40{};
    Object_6* object6{};
    Object_17* child_44{};
    Object_10* object7{};
    char* singleton7{};
    char* singleton8{};
    s32 value13{};
    Object_16* object8{};
    char* child_02{};
    s32 value_5C{};
    Object_18* record{};
    s32 value_342{};
    Object_19* child_4{};
    Object_6* object9{};
    Object_15* child_8C{};
    Ref<VehicleClass>* child_2C{};
    char* p{};
    bool leave{};
    char* allocateBlock{};
    float x_14{};
    s32 value14{};
    char* singleton9{};
    Object_17* child_30{};
    Gun* resolveAndActivate{};
    char* child_03{};
    float x_02{};
    Ref<VehicleClass>* child_2C2{};
    char* characters4{};
    Object_21* currentBullet{};
    char* characters5{};
    char* singleton10{};
    Object_17* isTable{};
    Object_14* child_8{};
    s32 value_1C{};
    s32 value_182{};
    s32 value_14{};
    char* characters6{};
    char* singleton11{};
    s32 length8{};
    VehicleClass* child_42{};
    s32 value15{};
    char* characters7{};
    Object_17* isTable2{};
    char* characters8{};
    s32 value_142{};
    char* singleton12{};
    s32 value16{};
    s32 length9{};
    char* characters9{};
    s32 length10{};
    char* singleton13{};
    s32 value17{};
    s32 value18{};
    bool result{};
    s32 value19{};
    char* allocateBlock2{};
    s32 length11{};
    s32 length12{};
    u32 value20{};
    AiDebug* orCreate{};
    s32 value12{};
    Object_16* result2{};
    s32 entry_E0CD80{};
    AiDebug* orCreate2{};
    AiDebug* aiDebug{};
    s32 strcmp{};
    bool result3{};
    s32 value22{};
    Object_17* child_402{};
    s32 value23{};
    s32 value24{};
    s32 length13{};
    s32 value25{};
    s32 value_143{};
    char* characters10{};
    Object_5* object10{};
    s32 value_183{};
    s32 value26{};
    s32 value27{};
    s32 entry_E0CD802{};
    AiDebug* aiDebug_C2{};
    s32 strcmp2{};
    do {
        if (local2[value3] != 32) {
            if (value3 >= value2) break;
            auto* vehicleClass3 = as<VehicleClass>(&local2[0] + value3);
            bool leave2 = false;
            while (local2[value3] != 32) {
                ++value3;
                if (value3 >= value2) {
                    leave2 = true;
                    break;
                }
            }
            if (leave2) break;
            if (value3 >= value2) break;
            local2[value3] = 0;
            s32 result4 = value3 + 1;
            if (result4 >= value2) return result4;
            while (local2[result4] == 32) {
                ++result4;
                if (result4 >= value2) return result4;
            }
            if (result4 >= value2) return result4;
            auto* child_43 = as<VehicleClass>(&local2[0] + result4);
            local.field_4.address = addressOf(child_43);
            do {
                if (local2[result4] == 32) {
                    if (result4 >= value2) break;
                    local2[result4] = 0;
                    ++result4;
                    if (result4 >= value2) break;
                    while (local2[result4] == 32) {
                        ++result4;
                        if (result4 >= value2) break;
                    }
                    result4 = exe::function_BF75B3(&local2[0] + result4, kText_all, 3);
                    at<u8>(&string, 10) = result4 == 0;
                    break;
                }
                ++result4;
            } while (result4 < value2);
            const u32 value29 = (result4 & 0xFFFFFF00u) | vehicleClass3->vtable;
            const bool yes = s8(value29) >= 48 && s8(value29) <= 57;
            do {
                value10 = (value29 & 0xFFFFFF00u) | child_43->vtable;
                if (s8(value10) >= 48) {
                    at<u8>(&string, 11) = 1;
                    if (s8(value10) <= 57) break;
                }
                at<u8>(&string, 11) = 0;
            } while (false);
            exe::LuaObject_Destruct(&local.field_74, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_74), &local.field_94, kText_VehicleClass));
            Object_17* isTable3 = pointer<Object_17>(exe::LuaObject_IsTable(&local.field_94));
            if (u8(addressOf(isTable3)) != 0) {
                exe::sprintf(as<Object_6>(local.items_A8), kText_aiVStable__s_to__s_txt, vehicleClass3, child_43);
                const s32 fopen = exe::fopen(as<Object_6>(local.items_A8), kText_wt);
                local.field_38 = fopen;
                local.field_40.address = 0;
                local.field_44.address = 0;
                local.field_48 = 0;
                local.field_2C.address = 0;
                local.field_30.address = 0;
                local.field_34 = 0;
                string.length = 0;
                string.characters.address = 0;
                exe::sprintf(as<Object_6>(local.items_A8), kText_s_VS_s, vehicleClass3, child_43);
                exe::function_BFB08B(as<Object_6>(local.items_A8), s32(std::strlen(as<char>(as<Object_6>(local.items_A8)))), 1, fopen);
                if (!yes) {
                    s32 value30 = s32(std::strlen(as<char>(vehicleClass3)));
                    if (s32(std::strlen(as<char>(vehicleClass3))) >= 0) {
                        const s32 value31 = s32(addressOf(vehicleClass3) - addressOf(&local3));
                        for (;;) {
                            result = exe::function_BF924E(s8(at<u8>(&local3, value31 + value30)));
                            value19 = value30 - 1;
                            local3.items_1[value19] = result;
                            if (value30 - 1 < 0) break;
                            value30 = value19;
                        }
                    }
                    s32 value21 = 0;
                    bool leave3 = false;
                    for (;;) {
                        entry_E0CD80 = table_E0CD80[value21];
                        strcmp = exe::strcmp(&local3, entry_E0CD80);
                        if (strcmp == 0) break;
                        ++value21;
                        if (value21 >= 97) {
                            leave3 = true;
                            break;
                        }
                    }
                    if (!leave3 && value21 >= 0) {
                        exe::LuaObject_Construct(&local.field_10);
                        local.vehicleClass_0.address = 0;
                        VehicleClass* vehicleClass = nullptr;
                        do {
                            do {
                                exe::LuaObject_Destruct(&local.field_74, exe::LuaObject_Assign(&local.field_10, exe::LuaObject_GetByIndex(&local.field_94, &local.field_74, vehicleClass)));
                                isTable = pointer<Object_17>(exe::LuaObject_IsTable(&local.field_10));
                                if (u8(addressOf(isTable)) != 0) {
                                    if (at<u8>(&string, 10) == 0) {
                                        singleton3 = exe::VehicleClassRegistry_GetSingleton(0);
                                        value_10 = singleton3->items_10[s32(addressOf(vehicleClass))];
                                        vehicleClassRegistry = &singleton3->field_4;
                                        if (value_10 >= singleton3->field_8) exe::VehicleClassRegistry_ResizeCache(vehicleClassRegistry, value_10 + 1);
                                        isTable = vehicleClassRegistry->slots.get();
                                        if (at<s32>(isTable, value_10 * 4) == 0) break;
                                    }
                                    isTable = callVirtual<Object_17*>(exe::VehicleClass_GetOrCreate(vehicleClass, 1, value21), 6, {value21});
                                    if (u8(addressOf(isTable)) != 0) {
                                        child_40 = local.field_40.get();
                                        child_44 = local.field_44.get();
                                        if (child_40 && u32(s32(addressOf(child_44) - addressOf(child_40)) >> 2) < u32(local.field_48 - s32(addressOf(child_40)) >> 2)) {
                                            isTable = as<Object_17>(&child_44->field_4);
                                            child_44->vehicleClass_0[0].address = addressOf(vehicleClass);
                                            local.field_44.address = addressOf(isTable);
                                        }
                                        else {
                                            isTable = exe::function_441F30(&local.field_3C, &local.field_4C, &local.field_3C, child_44, &local);
                                        }
                                    }
                                }
                            } while (false);
                            vehicleClass = advance(vehicleClass, 1);
                            local.vehicleClass_0.address = addressOf(vehicleClass);
                        } while (s32(addressOf(vehicleClass)) < 256);
                        exe::LuaObject_Destruct(&local.field_10, isTable);
                        child_43 = local.field_4.get();
                    }
                }
                else {
                    local.field_4.address = addressOf(exe::function_BF8417(vehicleClass3));
                    exe::function_442190(&local.field_3C, &local.field_4);
                }
                if (at<u8>(&string, 11) == 0) {
                    s32 value32 = s32(std::strlen(as<char>(child_43)));
                    if (s32(std::strlen(as<char>(child_43))) >= 0) {
                        const s32 value33 = s32(addressOf(child_43) - addressOf(&local3));
                        for (;;) {
                            result3 = exe::function_BF924E(s8(at<u8>(&local3, value33 + value32)));
                            value23 = value32 - 1;
                            local3.items_1[value23] = result3;
                            if (value32 - 1 < 0) break;
                            value32 = value23;
                        }
                    }
                    s32 value28 = 0;
                    bool leave4 = false;
                    for (;;) {
                        entry_E0CD802 = table_E0CD80[value28];
                        strcmp2 = exe::strcmp(&local3, entry_E0CD802);
                        if (strcmp2 == 0) break;
                        ++value28;
                        if (value28 >= 97) {
                            leave4 = true;
                            break;
                        }
                    }
                    if (!leave4 && value28 >= 0) {
                        exe::LuaObject_Construct(&local.field_10);
                        local.vehicleClass_0.address = 0;
                        VehicleClass* vehicleClass2 = nullptr;
                        do {
                            do {
                                exe::LuaObject_Destruct(&local.field_74, exe::LuaObject_Assign(&local.field_10, exe::LuaObject_GetByIndex(&local.field_94, &local.field_74, vehicleClass2)));
                                isTable2 = pointer<Object_17>(exe::LuaObject_IsTable(&local.field_10));
                                if (u8(addressOf(isTable2)) != 0) {
                                    if (at<u8>(&string, 10) == 0) {
                                        singleton4 = exe::VehicleClassRegistry_GetSingleton(0);
                                        value_102 = singleton4->items_10[s32(addressOf(vehicleClass2))];
                                        vehicleClassRegistry2 = &singleton4->field_4;
                                        if (value_102 >= singleton4->field_8) exe::VehicleClassRegistry_ResizeCache(vehicleClassRegistry2, value_102 + 1);
                                        isTable2 = pointer<Object_17>(at<s32>(vehicleClassRegistry2->slots, value_102 * 4) != 0 ? -1 : 0);
                                        if (!(addressOf(isTable2) & 0xF8A0BDu)) break;
                                    }
                                    isTable2 = callVirtual<Object_17*>(exe::VehicleClass_GetOrCreate(vehicleClass2, 1, value28), 6, {value28});
                                    if (u8(addressOf(isTable2)) != 0) {
                                        child_2C = local.field_2C.get();
                                        child_30 = local.field_30.get();
                                        if (child_2C && u32(s32(addressOf(child_30) - addressOf(child_2C)) >> 2) < u32(local.field_34 - s32(addressOf(child_2C)) >> 2)) {
                                            isTable2 = as<Object_17>(&child_30->field_4);
                                            child_30->vehicleClass_0[0].address = addressOf(vehicleClass2);
                                            local.field_30.address = addressOf(isTable2);
                                        }
                                        else {
                                            isTable2 = exe::function_441F30(&local.field_28, &local.field_4C, &local.field_28, child_30, &local);
                                        }
                                    }
                                }
                            } while (false);
                            vehicleClass2 = advance(vehicleClass2, 1);
                            local.vehicleClass_0.address = addressOf(vehicleClass2);
                        } while (s32(addressOf(vehicleClass2)) < 256);
                        exe::LuaObject_Destruct(&local.field_10, isTable2);
                    }
                }
                else {
                    auto* result5 = exe::function_BF8417(child_43);
                    auto* child_2C3 = local.field_2C.get();
                    auto* child_302 = local.field_30.get();
                    local.field_4.address = addressOf(result5);
                    if (child_2C3 && u32(s32(addressOf(child_302) - addressOf(child_2C3)) >> 2) < u32(local.field_34 - s32(addressOf(child_2C3)) >> 2)) {
                        child_302->vehicleClass_0[0].address = addressOf(result5);
                        local.field_30.address = addressOf(&child_302->field_4);
                    }
                    else {
                        exe::function_441F30(&local.field_28, &local.field_4C, &local.field_28, child_302, &local.field_4);
                    }
                }
                local.vehicleClass_0.address = 0;
                VehicleClass* vehicleClass_0 = nullptr;
                for (;;) {
                    child_402 = local.field_40.get();
                    length13 = string.length;
                    characters10 = string.characters.get();
                    if (!child_402 || addressOf(vehicleClass_0) >= u32(s32(local.field_44.address - addressOf(child_402)) >> 2)) break;
                    orCreate = exe::VehicleClass_GetOrCreate(at<s32>(child_402, s32(addressOf(vehicleClass_0)) * 4), 1, length13);
                    value_5C = orCreate->field_5C;
                    local.aiDebug_C.address = addressOf(orCreate);
                    if (value_5C == 0) value_5C = game::exe::var::data::data_F8A728;
                    exe::sprintf(as<Object_6>(local.items_A8), kText_s_against, value_5C);
                    object9 = as<Object_6>(local.items_A8);
                    do {
                        child_03 = pointer<char>(object9->field_0);
                        object9 = advance(object9, 1);
                    } while (u8(addressOf(child_03)) != 0);
                    leave = false;
                    do {
                        value12 = s32(addressOf(object9) - addressOf(advance(&local, 169)));
                        if (value12 == length13) {
                            allocateBlock2 = characters10;
                            value12 = length13;
                        }
                        else {
                            if (value12 == 0) {
                                if (characters10) {
                                    singleton13 = exe::SizedStoragePool_GetSingleton(child_03);
                                    exe::SizedStoragePool_ReturnBlock(singleton13, singleton13, characters10, length13 + 1, 1);
                                }
                                string.characters.address = 0;
                                string.length = 0;
                                value12 = 0;
                                allocateBlock2 = nullptr;
                                break;
                            }
                            allocateBlock2 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(child_03), value12 + 1, 1);
                            if (characters10) {
                                singleton11 = exe::SizedStoragePool_GetSingleton(0);
                                exe::SizedStoragePool_ReturnBlock(singleton11, singleton11, characters10, length13 + 1, 1);
                            }
                            allocateBlock2[value12] = 0;
                            orCreate = local.aiDebug_C.get();
                            string.characters.address = addressOf(allocateBlock2);
                            string.length = value12;
                        }
                        if (allocateBlock2) {
                            std::memcpy(allocateBlock2, as<Object_6>(local.items_A8), u32(value12));
                            p = allocateBlock2;
                            leave = true;
                            break;
                        }
                    } while (false);
                    if (!leave) {
                        p = allocateBlock2;
                        allocateBlock2 = pointer<char>(game::exe::var::data::data_F8A728);
                    }
                    exe::function_BFB08B(allocateBlock2, value12, 1, local.field_38);
                    result2 = exe::function_951F10(orCreate);
                    at<s32>(&string, 12) = addressOf(result2);
                    value22 = s32(addressOf(result2)) <= 0 ? 0 : orCreate->field_134;
                    local.field_74.words = value22;
                    if (s32(addressOf(result2)) >= 0) {
                        value24 = 0;
                        object10 = &local.field_78;
                        do {
                            if (value24 != value22) {
                                object10->field_0 = value24;
                                object10 = advance(object10, 4);
                            }
                            ++value24;
                        } while (value24 <= s32(addressOf(result2)));
                        if (s32(addressOf(result2)) > 0) {
                            exe::sprintf(as<Object_6>(local.items_A8), kText_x);
                            local.field_DA = 0;
                            object = as<Object_6>(local.items_A8);
                            do {
                                child_0 = pointer<char>(object->field_0);
                                object = advance(object, 1);
                            } while (u8(addressOf(child_0)) != 0);
                            do {
                                value11 = s32(addressOf(object) - addressOf(advance(&local, 169)));
                                if (value11 == value12) {
                                    allocateBlock = p;
                                    value11 = value12;
                                }
                                else {
                                    if (value11 == 0) {
                                        if (p) {
                                            singleton6 = exe::SizedStoragePool_GetSingleton(child_0);
                                            exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, p, value12 + 1, 1);
                                        }
                                        string.characters.address = 0;
                                        string.length = 0;
                                        allocateBlock = nullptr;
                                        break;
                                    }
                                    allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(child_0), value11 + 1, 1);
                                    if (p) {
                                        singleton5 = exe::SizedStoragePool_GetSingleton(0);
                                        exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, p, value12 + 1, 1);
                                    }
                                    string.characters.address = addressOf(allocateBlock);
                                    string.length = value11;
                                    allocateBlock[value11] = 0;
                                }
                                if (allocateBlock) std::memcpy(allocateBlock, as<Object_6>(local.items_A8), u32(value11));
                            } while (false);
                            if (at<s32>(&string, 12) < 0) {
                                value12 = 0;
                            }
                            else {
                                value12 = 0;
                                do {
                                    do {
                                        value13 = at<s32>(&local.field_74, value12 * 4);
                                        if (value13 != 0) {
                                            record = exe::class_loadout_record(local.aiDebug_C, value13);
                                            child_4 = record->field_4.get();
                                            resolveAndActivate = exe::DeviceClass_ResolveAndActivate(child_4->field_8->deviceClass_4, addressOf(child_4) & 0xFFFFFF00u);
                                            if (resolveAndActivate && callVirtual<bool>(resolveAndActivate, 6 /* owner */, {32})) {
                                                currentBullet = exe::Gun_CurrentBullet(resolveAndActivate);
                                                if (currentBullet) {
                                                    value_1C = currentBullet->field_1C;
                                                    if (value_1C != 0) break;
                                                    value_1C = game::exe::var::data::data_F8A728;
                                                    break;
                                                }
                                            }
                                        }
                                        value_1C = kText_No_Equipment;
                                    } while (false);
                                    exe::sprintf(as<Object_6>(local.items_A8), kText__16s, value_1C);
                                    local.field_64.length = 0;
                                    local.field_64.characters.address = 0;
                                    exe::NativeString_Resize(&local.field_64, s32(std::strlen(as<char>(as<Object_6>(local.items_A8)))), 1);
                                    characters9 = local.field_64.characters.get();
                                    length10 = local.field_64.length;
                                    if (characters9) std::memcpy(characters9, as<Object_6>(local.items_A8), u32(length10 + 1));
                                    if (length10 != 0) {
                                        length12 = string.length;
                                        exe::NativeString_Resize(&string, length10 + length12, 1);
                                        std::memcpy(string.characters.get() + length12, characters9, u32(length10));
                                        allocateBlock = string.characters.get();
                                    }
                                    if (characters9) {
                                        singleton = exe::SizedStoragePool_GetSingleton(0);
                                        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters9, length10 + 1, 1);
                                    }
                                    ++value12;
                                } while (value12 <= at<s32>(&string, 12));
                            }
                            local.field_54.length = 0;
                            local.field_54.characters.address = 0;
                            exe::NativeString_Resize(&local.field_54, 1, 1);
                            characters = local.field_54.characters.get();
                            length3 = local.field_54.length;
                            if (characters) std::memcpy(characters, pointer<void>(game::exe::var::rdata::rdata_CE4390), u32(length3 + 1));
                            if (length3 != 0) {
                                length5 = string.length;
                                exe::NativeString_Resize(&string, length3 + length5, 1);
                                std::memcpy(string.characters.get() + length5, characters, u32(length3));
                                allocateBlock = string.characters.get();
                            }
                            if (characters) {
                                singleton8 = exe::SizedStoragePool_GetSingleton(0);
                                exe::SizedStoragePool_ReturnBlock(singleton8, singleton8, characters, length3 + 1, 1);
                            }
                            if (!allocateBlock) allocateBlock = pointer<char>(game::exe::var::data::data_F8A728);
                            exe::function_BFB08B(allocateBlock, string.length, 1, local.field_38);
                        }
                    }
                    local.field_14 = 0;
                    local.field_18 = 0;
                    local.field_1C = 0;
                    local.field_8.address = 0;
                    child_8 = nullptr;
                    for (;;) {
                        child_2C2 = local.field_2C.get();
                        if (!child_2C2 || addressOf(child_8) >= u32(s32(local.field_30.address - addressOf(child_2C2)) >> 2)) break;
                        orCreate2 = exe::VehicleClass_GetOrCreate(child_2C2[s32(addressOf(child_8))], 1, value12);
                        local.field_24 = 1;
                        if (!callVirtual<bool>(orCreate2, 6, {28})) {
                            value25 = 1;
                        }
                        else {
                            local.field_24 = 2;
                            value25 = 2;
                        }
                        if (value25 <= 0) {
                            value12 = 0;
                        }
                        else {
                            value12 = 0;
                            do {
                                local4.field_0 = 0;
                                local4.field_34 = 0;
                                exe::function_A07AB0(&local.field_10, &local4);
                                value_183 = local.field_18;
                                local.field_90 = value_183;
                                object2 = pointer<Object_9>(value_183 - 120);
                                exe::strncpy(object2, exe::AiDebug_NameOrEmpty(orCreate2), 40);
                                object4 = pointer<Object_16>(at<s32>(&string, 12));
                                object2->field_34.address = addressOf(object4);
                                object2->field_4C = value12;
                                if (s32(addressOf(object4)) >= 0) {
                                    object5 = &object2->field_50;
                                    value7 = 0;
                                    for (;;) {
                                        value8 = at<s32>(&local.field_74, value7 * 4);
                                        aiDebug_C = local.aiDebug_C.get();
                                        at<s32>(object5, -24) = value8;
                                        object5->field_0 = exe::Ai_TargetWeight(aiDebug_C, value8, orCreate2, value12);
                                        classWeightForClassId = exe::Ai_ClassWeightForClassId(callVirtual<Ai*>(orCreate2, 7));
                                        ++value7;
                                        object7 = advance(object5, 4);
                                        object8 = pointer<Object_16>(at<s32>(&string, 12));
                                        object7->field_10 = classWeightForClassId * object5->field_0;
                                        if (value7 > s32(addressOf(object8))) break;
                                        object5 = object7;
                                    }
                                }
                                ++value12;
                            } while (value12 < local.field_24);
                        }
                        local.field_8.address = addressOf(advance(local.field_8.get(), 1));
                        child_8 = local.field_8.get();
                    }
                    value_182 = local.field_18;
                    value_14 = local.field_14;
                    value15 = value_182 - value_14;
                    value16 = value15 / 120;
                    exe::function_A04A10(value_14, value_182, value16);
                    value_142 = local.field_14;
                    value_18 = local.field_18;
                    if (value_142 == 0) {
                        aiDebug_C2 = nullptr;
                    }
                    else {
                        value18 = value_18 - value_142;
                        aiDebug = pointer<AiDebug>(value18 / 120);
                        aiDebug_C2 = aiDebug;
                    }
                    local.aiDebug_C.address = addressOf(aiDebug_C2);
                    local.field_4.address = 0;
                    if (s32(addressOf(aiDebug_C2)) > 0) {
                        at<s32>(&string, 12) = 0;
                        child_42 = nullptr;
                        do {
                            do {
                                if (value_142 != 0) {
                                    value26 = value_18 - value_142;
                                    value4 = value26 / 120;
                                    if (addressOf(child_42) < value4) break;
                                }
                                value_18 = local.field_18;
                                value_142 = local.field_14;
                            } while (false);
                            object3 = pointer<Object_14>(value_142 + at<s32>(&string, 12));
                            x_0 = object3->field_50.field_0;
                            local.field_8.address = addressOf(object3);
                            local.field_8C.address = addressOf(&object3->field_50);
                            if (x_0 > 0.001f) {
                                do {
                                    if (value_142 != 0) {
                                        value6 = value_18 - value_142;
                                        value9 = value6 / 120;
                                        if (addressOf(child_42) < value9) break;
                                    }
                                    value_142 = local.field_14;
                                } while (false);
                                exe::sprintf(as<Object_6>(local.items_A8), kText_s, value_142 + at<s32>(&string, 12));
                                local.field_D0 = 0;
                                object6 = as<Object_6>(local.items_A8);
                                do {
                                    child_02 = pointer<char>(object6->field_0);
                                    object6 = advance(object6, 1);
                                } while (u8(addressOf(child_02)) != 0);
                                do {
                                    length8 = string.length;
                                    value14 = s32(addressOf(object6) - addressOf(advance(&local, 169)));
                                    if (value14 == length8) {
                                        characters6 = string.characters.get();
                                    }
                                    else {
                                        if (value14 == 0) {
                                            characters7 = string.characters.get();
                                            if (characters7) {
                                                singleton12 = exe::SizedStoragePool_GetSingleton(characters7);
                                                exe::SizedStoragePool_ReturnBlock(singleton12, singleton12, characters7, length8 + 1, 1);
                                            }
                                            string.characters.address = 0;
                                            string.length = 0;
                                            break;
                                        }
                                        characters6 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(child_02), value14 + 1, 1);
                                        characters4 = string.characters.get();
                                        if (characters4) {
                                            singleton10 = exe::SizedStoragePool_GetSingleton(characters4);
                                            exe::SizedStoragePool_ReturnBlock(singleton10, singleton10, characters4, length8 + 1, 1);
                                        }
                                        characters6[value14] = 0;
                                        string.characters.address = addressOf(characters6);
                                        string.length = value14;
                                        length8 = value14;
                                    }
                                    if (characters6) std::memcpy(characters6, as<Object_6>(local.items_A8), u32(length8));
                                } while (false);
                                do {
                                    value_143 = local.field_14;
                                    if (value_143 != 0) {
                                        value17 = local.field_18 - value_143;
                                        value20 = value17 / 120;
                                        if (addressOf(child_42) < value20) break;
                                    }
                                    value_143 = local.field_14;
                                } while (false);
                                value27 = at<s32>(pointer<u8>(at<s32>(&string, 12)), value_143 + 76) == 1 ? kText_neutral : kText_enemy;
                                exe::sprintf(as<Object_6>(local.items_A8), kText_s_, value27);
                                local.field_5C.length = 0;
                                local.field_5C.characters.address = 0;
                                exe::NativeString_Resize(&local.field_5C, s32(std::strlen(as<char>(as<Object_6>(local.items_A8)))), 1);
                                characters2 = local.field_5C.characters.get();
                                length2 = local.field_5C.length;
                                if (characters2) std::memcpy(characters2, as<Object_6>(local.items_A8), u32(length2 + 1));
                                if (length2 != 0) {
                                    length6 = string.length;
                                    exe::NativeString_Resize(&string, length2 + length6, 1);
                                    std::memcpy(string.characters.get() + length6, characters2, u32(length2));
                                }
                                if (characters2) {
                                    singleton7 = exe::SizedStoragePool_GetSingleton(0);
                                    exe::SizedStoragePool_ReturnBlock(singleton7, singleton7, characters2, length2 + 1, 1);
                                }
                                value_342 = local.field_8->field_34;
                                local.field_24 = 0;
                                if (value_342 >= 0) {
                                    child_8C = local.field_8C.get();
                                    do {
                                        x_14 = child_8C->field_14;
                                        x_02 = child_8C->field_0;
                                        exe::sprintf(as<Object_6>(local.items_A8), kText__6_2f_6_2f, lowWord(x_02), highWord(x_02), lowWord(x_14), highWord(x_14));
                                        local.field_6C.length = 0;
                                        local.field_6C.characters.address = 0;
                                        exe::NativeString_Resize(&local.field_6C, s32(std::strlen(as<char>(as<Object_6>(local.items_A8)))), 1);
                                        characters8 = local.field_6C.characters.get();
                                        length9 = local.field_6C.length;
                                        if (characters8) std::memcpy(characters8, as<Object_6>(local.items_A8), u32(length9 + 1));
                                        if (length9 != 0) {
                                            length11 = string.length;
                                            exe::NativeString_Resize(&string, length9 + length11, 1);
                                            std::memcpy(string.characters.get() + length11, characters8, u32(length9));
                                        }
                                        if (characters8) {
                                            singleton2 = exe::SizedStoragePool_GetSingleton(0);
                                            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters8, length9 + 1, 1);
                                        }
                                        value5 = local.field_24 + 1;
                                        child_8C = advance(child_8C, 4);
                                        value_34 = local.field_8->field_34;
                                        local.field_24 = value5;
                                    } while (value5 <= value_34);
                                }
                                local.field_4C.length = 0;
                                local.field_4C.characters.address = 0;
                                exe::NativeString_Resize(&local.field_4C, 1, 1);
                                characters3 = local.field_4C.characters.get();
                                length4 = local.field_4C.length;
                                if (characters3) std::memcpy(characters3, pointer<void>(game::exe::var::rdata::rdata_CE4390), u32(length4 + 1));
                                if (length4 != 0) {
                                    length7 = string.length;
                                    exe::NativeString_Resize(&string, length4 + length7, 1);
                                    std::memcpy(string.characters.get() + length7, characters3, u32(length4));
                                }
                                if (characters3) {
                                    singleton9 = exe::SizedStoragePool_GetSingleton(0);
                                    exe::SizedStoragePool_ReturnBlock(singleton9, singleton9, characters3, length4 + 1, 1);
                                }
                                characters5 = string.characters.get();
                                if (!characters5) characters5 = pointer<char>(game::exe::var::data::data_F8A728);
                                exe::function_BFB08B(characters5, string.length, 1, local.field_38);
                                value_18 = local.field_18;
                                value_142 = local.field_14;
                                child_42 = local.field_4.get();
                                aiDebug_C2 = local.aiDebug_C.get();
                            }
                            at<s32>(&string, 12) += 120;
                            child_42 = advance(child_42, 1);
                            local.field_4.address = addressOf(child_42);
                        } while (s32(addressOf(child_42)) < s32(addressOf(aiDebug_C2)));
                    }
                    if (value_142 != 0) exe::free(value_142);
                    local.vehicleClass_0.address = addressOf(advance(local.vehicleClass_0.get(), 1));
                    vehicleClass_0 = local.vehicleClass_0.get();
                    local.field_14 = 0;
                    local.field_18 = 0;
                    local.field_1C = 0;
                }
                exe::function_BF8081(local.field_38);
                if (characters10) {
                    auto* singleton14 = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton14, singleton14, characters10, length13 + 1, 1);
                }
                auto* child_2C4 = local.field_2C.get();
                if (child_2C4) exe::free(child_2C4);
                isTable3 = local.field_40.get();
                local.field_2C.address = 0;
                local.field_30.address = 0;
                local.field_34 = 0;
                if (isTable3) isTable3 = pointer<Object_17>(exe::free(isTable3));
                local.field_40.address = 0;
                local.field_44.address = 0;
                local.field_48 = 0;
            }
            const s32 destruct = exe::LuaObject_Destruct(&local.field_94, isTable3);
            return destruct;
        }
        ++value3;
    } while (value3 < value2);
    return value3;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::AiDebug_WriteVsTableTo), "lanec_ai", "AiDebug_WriteVsTableTo", GAME_MEMBER(AiDebug_WriteVsTableTo)},
};
const bool installed = install(rows);
}  // namespace
}
