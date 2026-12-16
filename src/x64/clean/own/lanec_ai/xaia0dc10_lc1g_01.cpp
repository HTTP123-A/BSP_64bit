// xaia0dc10_lc1g_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xaia0dc10_lc1g_calls.h"

namespace game::xaia0dc10_lc1g {
namespace {
// A0DC10
// to polish: block left with break, long
AiDebug* AiDebug_EvaluateAttackerQuery(AiDebug* self, String* string) {
    struct { String part; u8 rest[4]; } string3_{};
    String& string3 = string3_.part;
    at<s32>(&string3, 8) = addressOf(string);
    struct { Object_3 part; u8 rest[8]; } local_{};
    Object_3& local = local_.part;
    local.field_B8 = 0;
    local.aiDebug_D4.address = addressOf(self);
    string3.length = 0;
    string3.characters.address = 0;
    local.field_20.address = 0;
    local.field_24.address = 0;
    local.field_28 = 0;
    local.field_30.address = 0;
    local.field_34.address = 0;
    local.field_38 = 0;
    local.field_74.address = 0;
    local.field_78 = 0;
    local.field_7C = 0;
    auto* characters = string->characters.get();
    local.field_5C = 1.0f;
    if (characters) {
        const s32 strstr = exe::strstr(characters, s32(game::exe::var::rdata::rdata_CE5698));
        if (strstr != 0) {
            const s32 value = strstr - s32(string->characters.address);
            if (value != -1) {
                AiDebug aiDebug2{};
                exe::NativeString_Substring(string, &aiDebug2, 0, value);
                local.field_50.address = 0;
                local.field_54.address = 0;
                local.field_58 = 0;
                local.field_64 = 0u;
                local.field_68 = 0u;
                local.field_6C = 0;
                local.field_14 = 0;
                local.sizedStoragePool_18.address = 0;
                exe::AiDebug_ParseClassList(&aiDebug2, &local.field_4C, &local.field_60, &local.field_14);
                const s32 value_14 = local.field_14;
                char* characters2{};
                if (value_14 == 0) {
                    characters2 = nullptr;
                }
                else {
                    exe::NativeString_Resize(&string3, value_14, 1);
                    characters2 = string3.characters.get();
                    std::memcpy(characters2, local.sizedStoragePool_18.get(), u32(value_14));
                }
                u32 value2 = 0u;
                for (;;) {
                    auto* child_50 = local.field_50.get();
                    if (!child_50 || value2 >= u32(s32(local.field_54.address - addressOf(child_50)) >> 2)) break;
                    local.field_0 = exe::VehicleClass_GetOrCreate(child_50->vehicleClass_0[s32(value2)], 1, characters2);
                    exe::function_947FD0(&local.field_70, &local);
                    ++value2;
                }
                AiDebug aiDebug{};
                String string2{};
                do {
                    String* string4 = pointer<String>(at<s32>(&string3, 8));
                    auto* characters3 = string4->characters.get();
                    const s32 value3 = value + 1;
                    if (characters3) {
                        s32 value4{};
                        if (value3 >= 0) {
                            if (u32(value3) > u32(string4->length)) break;
                            value4 = value3;
                        }
                        else {
                            value4 = 0;
                        }
                        const s32 strstr2 = exe::strstr(characters3 + value4, s32(game::exe::var::rdata::rdata_CE5698));
                        if (strstr2 != 0) {
                            String* string5 = pointer<String>(at<s32>(&string3, 8));
                            const s32 value5 = strstr2 - s32(string5->characters.address);
                            local.field_4.length = value5;
                            if (value5 != -1) {
                                auto* substring = exe::NativeString_Substring(string5, &aiDebug, value3, value5 - value3);
                                as<String>(&aiDebug2)->assign(*substring);
                                as<String>(&aiDebug)->destroy();
                                auto* child_54 = local.field_54.get();
                                auto* child_502 = local.field_50.get();
                                Object_5* child_542{};
                                if (child_502 <= child_54) {
                                    child_542 = child_54;
                                }
                                else {
                                    child_542 = local.field_54.get();
                                    child_502 = local.field_50.get();
                                    if (child_502 > child_542) child_542 = local.field_54.get();
                                }
                                if (child_502 != child_54) {
                                    const s32 value6 = s32(addressOf(child_542) - addressOf(child_54)) >> 2;
                                    const s32 value7 = value6 * 4;
                                    auto* object = advance(child_502, value7);
                                    if (value6 > 0) exe::memmove_s(child_502, value7, child_54, value7);
                                    local.field_54.address = addressOf(object);
                                }
                                const u32 value_68 = local.field_68;
                                u32 value_64 = local.field_64;
                                u32 value_682{};
                                if (value_64 <= value_68) {
                                    value_682 = value_68;
                                }
                                else {
                                    value_682 = local.field_68;
                                    value_64 = local.field_64;
                                    if (value_64 > value_682) value_682 = local.field_68;
                                }
                                if (value_64 != value_68) {
                                    const s32 value8 = s32(value_682 - value_68) >> 2;
                                    const s32 value9 = value8 * 4;
                                    const u32 value10 = s32(value_64) + value9;
                                    if (value8 > 0) exe::memmove_s(value_64, value9, value_68, value9);
                                    local.field_68 = value10;
                                }
                                const s32 value_142 = local.field_14;
                                if (value_142 != 0) {
                                    auto* sizedStoragePool_18 = local.sizedStoragePool_18.get();
                                    if (sizedStoragePool_18) {
                                        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_18);
                                        exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_18, value_142 + 1, 1);
                                    }
                                    local.sizedStoragePool_18.address = 0;
                                    local.field_14 = 0;
                                }
                                exe::AiDebug_ParseClassList(&aiDebug2, &local.field_4C, &local.field_60, &local.field_14);
                                const s32 value_143 = local.field_14;
                                if (value_143 != 0) {
                                    const s32 length2 = string3.length;
                                    exe::NativeString_Resize(&string3, value_143 + length2, 1);
                                    std::memcpy(string3.characters.get() + length2, local.sizedStoragePool_18.get(), u32(value_143));
                                }
                                u32 value11 = 0u;
                                for (;;) {
                                    auto* child_503 = local.field_50.get();
                                    if (!child_503 || value11 >= u32(s32(local.field_54.address - addressOf(child_503)) >> 2)) break;
                                    const u32 orCreate = exe::VehicleClass_GetOrCreate(child_503->vehicleClass_0[s32(value11)], 1, 0);
                                    auto* child_20 = local.field_20.get();
                                    auto* child_24 = local.field_24.get();
                                    local.field_0 = orCreate;
                                    if (child_20 && u32(s32(addressOf(child_24) - addressOf(child_20)) >> 2) < u32(local.field_28 - s32(addressOf(child_20)) >> 2)) {
                                        child_24->field_0 = orCreate;
                                        local.field_24.address = addressOf(&child_24->field_4);
                                    }
                                    else {
                                        exe::function_947940(&local.field_1C, &local.field_44, &local.field_1C, child_24, &local);
                                    }
                                    u32 value_642 = local.field_64;
                                    if (value_642 == 0u || value11 >= u32(s32(local.field_68 - value_642) >> 2)) value_642 = local.field_64;
                                    auto* child_30 = local.field_30.get();
                                    auto* child_34 = local.field_34.get();
                                    s32* p = pointer<s32>(value_642 + value11 * 4);
                                    if (child_30 && u32(s32(addressOf(child_34) - addressOf(child_30)) >> 2) < u32(local.field_38 - s32(addressOf(child_30)) >> 2)) {
                                        child_34->field_0 = *p;
                                        local.field_34.address = addressOf(&child_34->field_4);
                                        ++value11;
                                    }
                                    else {
                                        exe::function_441F30(&local.field_2C, &local.field_3C, &local.field_2C, child_34, p);
                                        ++value11;
                                    }
                                }
                                String* string6{};
                                bool leave{};
                                s32 value12{};
                                do {
                                    string6 = pointer<String>(at<s32>(&string3, 8));
                                    auto* characters4 = string6->characters.get();
                                    value12 = local.field_4.length + 1;
                                    leave = false;
                                    if (characters4) {
                                        s32 value13{};
                                        if (value12 >= 0) {
                                            if (u32(value12) > u32(string6->length)) break;
                                            value13 = value12;
                                        }
                                        else {
                                            value13 = 0;
                                        }
                                        const s32 strstr3 = exe::strstr(characters4 + value13, s32(game::exe::var::rdata::rdata_CE5698));
                                        if (strstr3 != 0) {
                                            const s32 value14 = strstr3 - s32(string6->characters.address);
                                            if (value14 != -1) {
                                                auto* substring2 = exe::NativeString_Substring(string6, &aiDebug, value12, value14 - value12);
                                                as<String>(&aiDebug2)->assign(*substring2);
                                                as<String>(&aiDebug)->destroy();
                                                auto* sizedStoragePool_4 = aiDebug2.sizedStoragePool_4.get();
                                                if (!sizedStoragePool_4) sizedStoragePool_4 = pointer<char>(game::exe::var::data::data_F8A728);
                                                local.field_0 = bitsOf(exe::function_BFA66C(sizedStoragePool_4));
                                                auto* substring3 = exe::NativeString_Substring(string6, &aiDebug, value14 + 1, 0x7fffffff);
                                                as<String>(&aiDebug2)->assign(*substring3);
                                                as<String>(&aiDebug)->destroy();
                                                auto* sizedStoragePool_42 = aiDebug2.sizedStoragePool_4.get();
                                                if (!sizedStoragePool_42) sizedStoragePool_42 = pointer<char>(game::exe::var::data::data_F8A728);
                                                local.field_5C = exe::function_BFA66C(sizedStoragePool_42);
                                                leave = true;
                                            }
                                        }
                                    }
                                } while (false);
                                if (!leave) {
                                    auto* substring4 = exe::NativeString_Substring(string6, &aiDebug, value12, 0x7fffffff);
                                    as<String>(&aiDebug2)->assign(*substring4);
                                    as<String>(&aiDebug)->destroy();
                                    auto* sizedStoragePool_43 = aiDebug2.sizedStoragePool_4.get();
                                    if (!sizedStoragePool_43) sizedStoragePool_43 = pointer<char>(game::exe::var::data::data_F8A728);
                                    local.field_0 = bitsOf(exe::function_BFA66C(sizedStoragePool_43));
                                }
                                aiDebug.field_0 = 0;
                                aiDebug.sizedStoragePool_4.address = 0;
                                exe::NativeString_Resize(&aiDebug, 28, 1);
                                auto* sizedStoragePool_44 = aiDebug.sizedStoragePool_4.get();
                                const s32 value_0 = aiDebug.field_0;
                                if (sizedStoragePool_44) std::memcpy(sizedStoragePool_44, pointer<void>(kText_availableAttackerClasses), u32(value_0 + 1));
                                if (value_0 != 0) {
                                    const s32 length3 = string3.length;
                                    exe::NativeString_Resize(&string3, value_0 + length3, 1);
                                    std::memcpy(string3.characters.get() + length3, sizedStoragePool_44, u32(value_0));
                                }
                                if (sizedStoragePool_44) {
                                    auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
                                    exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, sizedStoragePool_44, value_0 + 1, 1);
                                }
                                at<s32>(&string3, 8) = 0;
                                String* string7 = nullptr;
                                for (;;) {
                                    auto* child_74 = local.field_74.get();
                                    if (!child_74 || addressOf(string7) >= u32(local.field_78 - s32(addressOf(child_74)) >> 2)) break;
                                    auto* child_742 = child_74[s32(addressOf(string7))].get();
                                    local.field_C.construct(pointer<char>(game::exe::var::rdata::rdata_CE4390));
                                    local.field_4.construct(pointer<char>(kText_cost));
                                    string2.construct(pointer<char>(kText_x));
                                    auto* characters5 = string2.characters.get();
                                    auto* describeClass = exe::AiDebug_DescribeClass(&local.field_B0, child_742, characters5, 0);
                                    auto* concat = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_FromInt(&local.field_A0, child_742->field_70), &local.field_98, &string2), &local.field_90, describeClass), &local.field_BC, &local.field_4);
                                    auto* concat2 = exe::NativeString_Concat(exe::NativeString_ConcatInt(concat, &local.field_A8, child_742->field_124), &aiDebug, &local.field_C);
                                    const s32 length4 = concat2->length;
                                    if (length4 != 0) {
                                        const s32 length5 = string3.length;
                                        exe::NativeString_Resize(&string3, length4 + length5, 1);
                                        std::memcpy(string3.characters.get() + length5, concat2->characters.get(), u32(length4));
                                    }
                                    as<String>(&aiDebug)->destroy();
                                    local.field_A8.destroy();
                                    as<String>(&local.field_BC)->destroy();
                                    as<String>(&local.field_90)->destroy();
                                    as<String>(&local.field_98)->destroy();
                                    local.field_A0.destroy();
                                    as<String>(&local.field_B0)->destroy();
                                    if (characters5) {
                                        const s32 value15 = string2.length + 1;
                                        auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
                                        exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters5, value15, 1);
                                    }
                                    local.field_4.destroy();
                                    local.field_C.destroy();
                                    ++at<s32>(&string3, 8);
                                    string7 = pointer<String>(at<s32>(&string3, 8));
                                }
                                aiDebug.field_0 = 0;
                                aiDebug.sizedStoragePool_4.address = 0;
                                exe::NativeString_Resize(&aiDebug, 17, 1);
                                auto* sizedStoragePool_45 = aiDebug.sizedStoragePool_4.get();
                                const s32 value_02 = aiDebug.field_0;
                                if (sizedStoragePool_45) std::memcpy(sizedStoragePool_45, pointer<void>(kText_targetClasses), u32(value_02 + 1));
                                if (value_02 != 0) {
                                    const s32 length6 = string3.length;
                                    exe::NativeString_Resize(&string3, value_02 + length6, 1);
                                    std::memcpy(string3.characters.get() + length6, sizedStoragePool_45, u32(value_02));
                                }
                                if (sizedStoragePool_45) {
                                    auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
                                    exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, sizedStoragePool_45, value_02 + 1, 1);
                                }
                                at<s32>(&string3, 8) = 0;
                                String* string8 = nullptr;
                                for (;;) {
                                    auto* child_202 = local.field_20.get();
                                    if (!child_202 || addressOf(string8) >= u32(s32(local.field_24.address - addressOf(child_202)) >> 2)) break;
                                    auto* child_302 = local.field_30.get();
                                    auto* child_2022 = child_202[s32(addressOf(string8))].get();
                                    if (!child_302 || addressOf(string8) >= u32(s32(local.field_34.address - addressOf(child_302)) >> 2)) {
                                        child_302 = local.field_30.get();
                                    }
                                    const s32 child_3022 = child_302[s32(addressOf(string8))];
                                    string2.construct(pointer<char>(game::exe::var::rdata::rdata_CE4390));
                                    local.field_4.construct(pointer<char>(kText_cost));
                                    local.field_C.construct(pointer<char>(kText_x));
                                    as<String>(&aiDebug)->construct(pointer<char>(game::exe::var::rdata::rdata_CEED40));
                                    auto* sizedStoragePool_46 = aiDebug.sizedStoragePool_4.get();
                                    auto* describeClass2 = exe::AiDebug_DescribeClass(&local.field_44, child_2022, sizedStoragePool_46, child_3022);
                                    auto* concat3 = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_ConcatInt(exe::NativeString_Concat(exe::NativeString_FromInt(&local.field_3C, child_2022->field_70), &local.field_D8, &aiDebug), &local.field_A8, child_3022), &local.field_BC, &local.field_C), &local.field_90, describeClass2), &local.field_98, &local.field_4);
                                    auto* concat4 = exe::NativeString_Concat(exe::NativeString_ConcatInt(concat3, &local.field_A0, child_2022->field_124), &local.field_B0, &string2);
                                    const s32 length7 = concat4->length;
                                    if (length7 != 0) {
                                        const s32 length8 = string3.length;
                                        exe::NativeString_Resize(&string3, length7 + length8, 1);
                                        std::memcpy(string3.characters.get() + length8, concat4->characters.get(), u32(length7));
                                    }
                                    as<String>(&local.field_B0)->destroy();
                                    local.field_A0.destroy();
                                    as<String>(&local.field_98)->destroy();
                                    as<String>(&local.field_90)->destroy();
                                    as<String>(&local.field_BC)->destroy();
                                    local.field_A8.destroy();
                                    as<String>(&local.field_D8)->destroy();
                                    local.field_3C.destroy();
                                    as<String>(&local.field_44)->destroy();
                                    if (sizedStoragePool_46) {
                                        const s32 value16 = aiDebug.field_0 + 1;
                                        auto* singleton5 = exe::SizedStoragePool_GetSingleton(0);
                                        exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, sizedStoragePool_46, value16, 1);
                                    }
                                    local.field_C.destroy();
                                    local.field_4.destroy();
                                    string2.destroy();
                                    ++at<s32>(&string3, 8);
                                    string8 = pointer<String>(at<s32>(&string3, 8));
                                }
                                string2.construct(pointer<char>(game::exe::var::rdata::rdata_CE4390));
                                as<String>(&aiDebug)->construct(pointer<char>(kText_resourceLimit));
                                auto* sizedStoragePool_47 = aiDebug.sizedStoragePool_4.get();
                                auto* concat5 = exe::NativeString_Concat(exe::NativeString_ConcatFloat(&aiDebug, &local.field_3C, local.field_0), &local.field_44, &string2);
                                const s32 length9 = concat5->length;
                                if (length9 != 0) {
                                    const s32 length10 = string3.length;
                                    exe::NativeString_Resize(&string3, length9 + length10, 1);
                                    std::memcpy(string3.characters.get() + length10, concat5->characters.get(), u32(length9));
                                }
                                as<String>(&local.field_44)->destroy();
                                local.field_3C.destroy();
                                if (sizedStoragePool_47) {
                                    const s32 value17 = aiDebug.field_0 + 1;
                                    auto* singleton6 = exe::SizedStoragePool_GetSingleton(0);
                                    exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, sizedStoragePool_47, value17, 1);
                                }
                                string2.destroy();
                                string2.construct(pointer<char>(game::exe::var::rdata::rdata_CE4390));
                                as<String>(&aiDebug)->construct(pointer<char>(kText_overWeighFactor));
                                auto* sizedStoragePool_48 = aiDebug.sizedStoragePool_4.get();
                                auto* concat6 = exe::NativeString_Concat(exe::NativeString_ConcatFloat(&aiDebug, &local.field_3C, local.field_5C), &local.field_44, &string2);
                                const s32 length11 = concat6->length;
                                if (length11 != 0) {
                                    const s32 length12 = string3.length;
                                    exe::NativeString_Resize(&string3, length11 + length12, 1);
                                    std::memcpy(string3.characters.get() + length12, concat6->characters.get(), u32(length11));
                                }
                                as<String>(&local.field_44)->destroy();
                                local.field_3C.destroy();
                                if (sizedStoragePool_48) {
                                    const s32 value18 = aiDebug.field_0 + 1;
                                    auto* singleton7 = exe::SizedStoragePool_GetSingleton(0);
                                    exe::SizedStoragePool_ReturnBlock(singleton7, singleton7, sizedStoragePool_48, value18, 1);
                                }
                                string2.destroy();
                                local.field_5C = exe::function_9FFF70(&local.field_1C, local.field_5C);
                                local.field_C8 = 0;
                                local.field_CC = 0;
                                local.field_D0 = 0;
                                auto* child_203 = local.field_20.get();
                                const s32 value19 = child_203 ? s32(local.field_24.address - addressOf(child_203)) >> 2 : 0;
                                exe::function_A06260(&local.field_C4, 0, value19, 0, 0, 0, 0, -1, -1.0f, 1.0f, 0);
                                u32 value20 = 0u;
                                s32 value21 = 0;
                                for (;;) {
                                    auto* child_204 = local.field_20.get();
                                    if (!child_204 || value20 >= u32(s32(local.field_24.address - addressOf(child_204)) >> 2)) break;
                                    local.field_4.length = bitsOf(exe::Ai_ClassWeightForClassId(callVirtual<Ai*>(child_204[s32(value20)].get(), 7)));
                                    auto* child_303 = local.field_30.get();
                                    if (!child_303 || value20 >= u32(s32(local.field_34.address - addressOf(child_303)) >> 2)) child_303 = local.field_30.get();
                                    auto* child_205 = local.field_20.get();
                                    auto* p2 = child_303 + s32(value20);
                                    if (!child_205 || value20 >= u32(s32(local.field_24.address - addressOf(child_205)) >> 2)) child_205 = local.field_20.get();
                                    auto* child_2052 = child_205[s32(value20)].get();
                                    const s32 p22 = *p2;
                                    auto* activeModeTuning = exe::Ai_ActiveModeTuning();
                                    const s32 value_54 = activeModeTuning->field_54;
                                    auto* activeModeTuning2 = exe::Ai_ActiveModeTuning();
                                    local.field_F8 = exe::Random_UniformFloatRange(1, activeModeTuning2->field_50, value_54);
                                    s32 value_C8 = local.field_C8;
                                    if (value_C8 == 0 || value20 >= u32(local.field_CC - value_C8 >> 5)) value_C8 = local.field_C8;
                                    Object_11* object2 = pointer<Object_11>(value_C8 + value21);
                                    object2->field_0.address = addressOf(child_2052);
                                    object2->field_4 = 0.0f;
                                    object2->field_8 = 0.0f;
                                    object2->field_14 = floatOf(local.field_4.length);
                                    const float x_F8 = local.field_F8;
                                    ++value20;
                                    object2->field_C = 0;
                                    object2->field_10 = p22;
                                    object2->field_18 = x_F8;
                                    object2->field_1C = 0;
                                    value21 += 32;
                                }
                                local.field_84 = 0;
                                local.field_88 = 0;
                                local.field_8C = 0;
                                exe::AiGroup_MatchFinalWeight(&local.field_80, &local.field_C4, &local.field_70, local.field_0, local.field_5C, game::exe::var::nowhere, 0, 1, 1e+02f);
                                aiDebug.field_0 = 0;
                                aiDebug.sizedStoragePool_4.address = 0;
                                exe::NativeString_Resize(&aiDebug, 27, 1);
                                auto* sizedStoragePool_49 = aiDebug.sizedStoragePool_4.get();
                                const s32 value_03 = aiDebug.field_0;
                                if (sizedStoragePool_49) std::memcpy(sizedStoragePool_49, pointer<void>(kText_RESULT_attackerClasses), u32(value_03 + 1));
                                if (value_03 != 0) {
                                    const s32 length13 = string3.length;
                                    exe::NativeString_Resize(&string3, value_03 + length13, 1);
                                    std::memcpy(string3.characters.get() + length13, sizedStoragePool_49, u32(value_03));
                                }
                                if (sizedStoragePool_49) {
                                    auto* singleton8 = exe::SizedStoragePool_GetSingleton(0);
                                    exe::SizedStoragePool_ReturnBlock(singleton8, singleton8, sizedStoragePool_49, value_03 + 1, 1);
                                }
                                at<s32>(&string3, 8) = 0;
                                u32 value_04 = 0u;
                                s32 value_84{};
                                s32 value_88{};
                                s32 value_842{};
                                for (;;) {
                                    value_84 = local.field_84;
                                    local.field_0 = value_04;
                                    if (value_84 == 0 || value_04 >= u32(local.field_88 - value_84 >> 5)) break;
                                    string2.construct(pointer<char>(game::exe::var::rdata::rdata_CE4390));
                                    do {
                                        value_842 = local.field_84;
                                        if (value_842 != 0) {
                                            value_88 = local.field_88;
                                            if (value_04 < u32(value_88 - value_842 >> 5)) break;
                                        }
                                        value_88 = local.field_88;
                                        value_842 = local.field_84;
                                    } while (false);
                                    Object_12* object3 = pointer<Object_12>(value_842 + at<s32>(&string3, 8));
                                    if (value_842 == 0 || value_04 >= u32(value_88 - value_842 >> 5)) value_842 = local.field_84;
                                    auto* concat7 = exe::NativeString_Concat(exe::AiDebug_DescribeClass(&local.field_3C, at<s32>(pointer<u8>(at<s32>(&string3, 8)), value_842), 0, object3->field_10), &local.field_44, &string2);
                                    const s32 length14 = concat7->length;
                                    if (length14 != 0) {
                                        const s32 length15 = string3.length;
                                        exe::NativeString_Resize(&string3, length14 + length15, 1);
                                        std::memcpy(string3.characters.get() + length15, concat7->characters.get(), u32(length14));
                                        value_04 = local.field_0;
                                    }
                                    as<String>(&local.field_44)->destroy();
                                    local.field_3C.destroy();
                                    string2.destroy();
                                    ++value_04;
                                    at<s32>(&string3, 8) += 32;
                                }
                                auto* aiDebug_D4 = local.aiDebug_D4.get();
                                const s32 length16 = string3.length;
                                aiDebug_D4->field_0 = 0;
                                aiDebug_D4->sizedStoragePool_4.address = 0;
                                if (addressOf(aiDebug_D4) != addressOf(&string3)) {
                                    exe::NativeString_Resize(aiDebug_D4, length16, 1);
                                    if (length16 != 0) std::memcpy(aiDebug_D4->sizedStoragePool_4.get(), string3.characters.get(), u32(aiDebug_D4->field_0));
                                    value_84 = local.field_84;
                                }
                                local.field_B8 = 1;
                                if (value_84 != 0) exe::free(value_84);
                                const s32 value_C82 = local.field_C8;
                                local.field_84 = 0;
                                local.field_88 = 0;
                                local.field_8C = 0;
                                if (value_C82 != 0) exe::free(value_C82);
                                auto* sizedStoragePool_182 = local.sizedStoragePool_18.get();
                                local.field_C8 = 0;
                                local.field_CC = 0;
                                local.field_D0 = 0;
                                if (sizedStoragePool_182) {
                                    const s32 value22 = local.field_14 + 1;
                                    auto* singleton9 = exe::SizedStoragePool_GetSingleton(sizedStoragePool_182);
                                    exe::SizedStoragePool_ReturnBlock(singleton9, singleton9, sizedStoragePool_182, value22, 1);
                                }
                                const u32 value_643 = local.field_64;
                                if (value_643 != 0u) exe::free(value_643);
                                auto* child_504 = local.field_50.get();
                                local.field_64 = 0u;
                                local.field_68 = 0u;
                                local.field_6C = 0;
                                if (child_504) exe::free(child_504);
                                auto* sizedStoragePool_410 = aiDebug2.sizedStoragePool_4.get();
                                local.field_50.address = 0;
                                local.field_54.address = 0;
                                local.field_58 = 0;
                                if (sizedStoragePool_410) {
                                    const s32 value23 = aiDebug2.field_0 + 1;
                                    auto* singleton10 = exe::SizedStoragePool_GetSingleton(sizedStoragePool_410);
                                    exe::SizedStoragePool_ReturnBlock(singleton10, singleton10, sizedStoragePool_410, value23, 1);
                                }
                                auto* child_743 = local.field_74.get();
                                if (child_743) exe::free(child_743);
                                auto* child_304 = local.field_30.get();
                                local.field_74.address = 0;
                                local.field_78 = 0;
                                local.field_7C = 0;
                                if (child_304) exe::free(child_304);
                                auto* child_206 = local.field_20.get();
                                local.field_30.address = 0;
                                local.field_34.address = 0;
                                local.field_38 = 0;
                                if (child_206) exe::free(child_206);
                                auto* characters6 = string3.characters.get();
                                local.field_20.address = 0;
                                local.field_24.address = 0;
                                local.field_28 = 0;
                                if (characters6) {
                                    auto* singleton11 = exe::SizedStoragePool_GetSingleton(0);
                                    exe::SizedStoragePool_ReturnBlock(singleton11, singleton11, characters6, length16 + 1, 1);
                                }
                                return aiDebug_D4;
                            }
                        }
                    }
                } while (false);
                as<String>(self)->construct(pointer<char>(kText_invalid_parameter_sequence));
                auto* sizedStoragePool_183 = local.sizedStoragePool_18.get();
                local.field_B8 = 1;
                if (sizedStoragePool_183) {
                    const s32 value24 = local.field_14 + 1;
                    auto* singleton12 = exe::SizedStoragePool_GetSingleton(sizedStoragePool_183);
                    exe::SizedStoragePool_ReturnBlock(singleton12, singleton12, sizedStoragePool_183, value24, 1);
                }
                const u32 value_644 = local.field_64;
                if (value_644 != 0u) exe::free(value_644);
                auto* child_505 = local.field_50.get();
                local.field_64 = 0u;
                local.field_68 = 0u;
                local.field_6C = 0;
                if (child_505) exe::free(child_505);
                auto* sizedStoragePool_411 = aiDebug2.sizedStoragePool_4.get();
                local.field_50.address = 0;
                local.field_54.address = 0;
                local.field_58 = 0;
                if (sizedStoragePool_411) {
                    const s32 value25 = aiDebug2.field_0 + 1;
                    auto* singleton13 = exe::SizedStoragePool_GetSingleton(sizedStoragePool_411);
                    exe::SizedStoragePool_ReturnBlock(singleton13, singleton13, sizedStoragePool_411, value25, 1);
                }
                auto* child_744 = local.field_74.get();
                if (child_744) exe::free(child_744);
                auto* child_305 = local.field_30.get();
                local.field_74.address = 0;
                local.field_78 = 0;
                local.field_7C = 0;
                if (child_305) exe::free(child_305);
                auto* child_207 = local.field_20.get();
                local.field_30.address = 0;
                local.field_34.address = 0;
                local.field_38 = 0;
                if (child_207) exe::free(child_207);
                local.field_20.address = 0;
                local.field_24.address = 0;
                local.field_28 = 0;
                if (characters2) {
                    const s32 value26 = string3.length + 1;
                    auto* singleton14 = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton14, singleton14, characters2, value26, 1);
                }
                return self;
            }
        }
    }
    exe::NativeString_Assign(self, kText_invalid_parameter_sequence);
    auto* child_745 = local.field_74.get();
    if (child_745) exe::free(child_745);
    auto* child_306 = local.field_30.get();
    local.field_74.address = 0;
    local.field_78 = 0;
    local.field_7C = 0;
    if (child_306) exe::free(child_306);
    auto* child_208 = local.field_20.get();
    local.field_30.address = 0;
    local.field_34.address = 0;
    local.field_38 = 0;
    if (child_208) exe::free(child_208);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::AiDebug_EvaluateAttackerQuery), "lanec_ai", "AiDebug_EvaluateAttackerQuery", GAME_REGISTERS(AiDebug_EvaluateAttackerQuery)},
};
const bool installed = install(rows);
}  // namespace
}
