// xnetwork574a50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork574a50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork574a50e {
namespace {
// 574A50
void TMPL_SessionRecord_IntroSortLoop(s32 value, s32 extra, s32 arg1, s32 arg2) {
    const s32 value2 = (extra - value) / 160;
    s32 value3 = value2;
    Object_1 local{};
    if (value3 <= 32) {
        if (value3 <= 1) return;
    }
    else {
        bool leave = false;
        do {
            if (arg1 <= 0) {
                leave = true;
                break;
            }
            exe::TMPL_SessionRecord_UnguardedPartition(&local, value, extra, arg2);
            const s32 value_4 = local.field_4;
            const s32 value4 = arg1 - (arg1 >> 31) >> 1;
            arg1 = value4 + (value4 - (value4 >> 31) >> 1);
            const s32 value5 = (extra - value_4) / 160;
            const s32 value6 = (local.field_0 - value) / 160;
            if (value6 >= value5) {
                exe::TMPL_SessionRecord_IntroSortLoop(value_4, extra, arg1, arg2);
                extra = local.field_0;
            }
            else {
                exe::TMPL_SessionRecord_IntroSortLoop(value, local.field_0, arg1, arg2);
                value = value_4;
            }
            const s32 value7 = (extra - value) / 160;
            value3 = value7;
        } while (value3 > 32);
        if (!leave) {
            if (value3 <= 1) return;
        }
        else {
            if (value3 > 32) {
                const s32 value8 = (extra - value) / 160;
                if (value8 > 1) exe::TMPL_SessionRecordHeap_MakeHeap(value, extra, arg2, 0, 0);
                exe::TMPL_SessionRecordHeap_SortHeap(value, extra, arg2);
                return;
            }
            if (value3 <= 1) return;
        }
    }
    exe::TMPL_SessionRecord_InsertionSort(value, extra, arg2);
}

// 574BA0
String* function_574BA0(SessionRecordVector* self, String* string, s32 arg2, s32 arg3, s32 arg4) {
    const s32 value_4 = self->field_4;
    s32 value_42{};
    s32 value{};
    s32 value2{};
    if (value_4 != 0) {
        const s32 value_8 = self->field_8;
        const s32 value3 = (value_8 - value_4) / 160;
        if (value3 != 0) {
            const s32 value4 = (arg3 - value_4) / 160;
            value2 = value4;
            exe::SessionRecordVector_InsertN(self, arg2, arg3, 1, arg4);
            value_42 = self->field_4;
            value = value2 * 160 + value_42;
            string->characters.address = value;
            string->length = addressOf(self);
            return string;
        }
    }
    value2 = 0;
    exe::SessionRecordVector_InsertN(self, arg2, arg3, 1, arg4);
    value_42 = self->field_4;
    value = value2 * 160 + value_42;
    string->characters.address = value;
    string->length = addressOf(self);
    return string;
}

// 575940
void function_575940(s32 value, Object_4* object) {
    u32 local[2]{};
    if (object->field_10.field_C.field_1 == 0) {
        for (;;) {
            exe::function_575940(value, object->field_8);
            auto* child_4 = object->field_10.field_4.get();
            auto* child_0 = object->field_0.get();
            auto* object2 = &object->field_10;
            exe::function_572270(object2, local, object2, child_4->field_0, object2, child_4);
            exe::free(object2->field_4);
            object2->field_4.address = 0;
            object2->field_8 = 0;
            exe::free(object);
            if (child_0->field_10.field_C.field_1 != 0) break;
            object = child_0;
        }
    }
}

// 5759B0
void function_5759B0(s32 value, Object_8* object) {
    u32 local[2]{};
    if (object->field_10.field_C.field_1 == 0) {
        for (;;) {
            exe::function_5759B0(value, object->field_8);
            auto* child_4 = object->field_10.field_4.get();
            auto* child_0 = object->field_0.get();
            auto* object2 = &object->field_10;
            exe::function_572400(object2, local, object2, child_4->field_0, object2, child_4);
            exe::free(object2->field_4);
            object2->field_4.address = 0;
            object2->field_8 = 0;
            exe::free(object);
            if (child_0->field_10.field_C.field_1 != 0) break;
            object = child_0;
        }
    }
}

// 575A20
s32 function_575A20(Object_12* self) {
    auto* child_4 = self->field_10.field_4.get();
    auto* object = &self->field_10;
    u32 local[2]{};
    exe::function_4F02E0(object, local, object, *child_4, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    return 0;
}

// 575E80
// to polish: 5 places without a name
Object_5* function_575E80(Object_14* self, String* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_10.field_C.field_1 == 0) {
        const s32 length2 = key->length;
        do {
            if (child_42->field_C >= length2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_10.field_C.field_1 == 0);
    }
    u32 local[2]{};
    u32 local2[2]{};
    Object_5 local3{};
    if (child_4 == self->field_4.get() || key->length < child_4->field_C) {
        auto* result = exe::function_56A2F0();
        local3.field_4.address = addressOf(result);
        result->field_15 = 1;
        auto* child_43 = local3.field_4.get();
        child_43->field_4.address = addressOf(child_43);
        auto* child_44 = local3.field_4.get();
        child_44->field_0.address = addressOf(child_44);
        auto* child_45 = local3.field_4.get();
        child_45->field_8.address = addressOf(child_45);
        local3.field_8 = 0;
        at<s32>(&local3.field_C, 0) = key->length;
        exe::function_573340(advance(&local3, 16), &local3);
        auto* result2 = exe::function_575A60(self, local, self, child_4, &local3.field_C);
        self = result2->field_0.get();
        child_4 = result2->field_4.get();
        auto* child_14 = local3.field_14.get();
        exe::function_572270(advance(&local3, 16), local2, advance(&local3, 16), child_14->field_0, advance(&local3, 16), child_14);
        exe::free(local3.field_14);
        auto* child_46 = local3.field_4.get();
        local3.field_14.address = 0;
        local3.field_18 = 0;
        exe::function_572270(&local3, local2, &local3, child_46->field_0, &local3, child_46);
        exe::free(local3.field_4);
        local3.field_4.address = 0;
        local3.field_8 = 0;
    }
    return &child_4->field_10;
}

// 575FD0
// to polish: 5 places without a name
Object_19* function_575FD0(Object_17* self, String* string) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_1D == 0) {
        const s32 length2 = string->length;
        do {
            if (child_42->field_C >= length2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_1D == 0);
    }
    u32 local[2]{};
    u32 local2[2]{};
    Object_9 local3{};
    if (child_4 == self->field_4.get() || string->length < child_4->field_C) {
        auto* result = exe::function_56A5A0();
        local3.field_4.address = addressOf(result);
        result->field_15 = 1;
        auto* child_43 = local3.field_4.get();
        child_43->field_4.address = addressOf(child_43);
        auto* child_44 = local3.field_4.get();
        child_44->field_0.address = addressOf(child_44);
        auto* child_45 = local3.field_4.get();
        child_45->field_8.address = addressOf(child_45);
        local3.field_8 = 0;
        at<s32>(&local3.field_C, 0) = string->length;
        exe::function_5735B0(advance(&local3, 16), &local3);
        auto* result2 = exe::function_575C20(self, local, self, child_4, &local3.field_C);
        self = result2->field_0.get();
        child_4 = result2->field_4.get();
        auto* child_14 = local3.field_14.get();
        exe::function_572400(advance(&local3, 16), local2, advance(&local3, 16), child_14->field_0, advance(&local3, 16), child_14);
        exe::free(local3.field_14);
        auto* child_46 = local3.field_4.get();
        local3.field_14.address = 0;
        local3.field_18 = 0;
        exe::function_572400(&local3, local2, &local3, child_46->field_0, &local3, child_46);
        exe::free(local3.field_4);
        local3.field_4.address = 0;
        local3.field_8 = 0;
    }
    return &child_4->field_10;
}

// 5769E0
MultiLobbyOptionRegistry* MultiLobbyOptionRegistry_Construct(MultiLobbyOptionRegistry* self) {
    auto* object = &self->field_4;
    self->field_0 = kTable_MultiLobbyOptionRegistry;
    auto* result = exe::function_56A620();
    object->field_4.address = addressOf(result);
    result->field_25 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    auto* object2 = &self->field_10;
    auto* result2 = exe::function_56A670();
    object2->field_4.address = addressOf(result2);
    result2->field_1D = 1;
    auto* child_44 = object2->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object2->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object2->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object2->field_8 = 0;
    auto* object3 = &self->field_1C;
    auto* result3 = exe::function_56A6C0();
    object3->field_4.address = addressOf(result3);
    result3->field_1D = 1;
    auto* child_47 = object3->field_4.get();
    child_47->field_4.address = addressOf(child_47);
    auto* child_48 = object3->field_4.get();
    child_48->field_0.address = addressOf(child_48);
    auto* child_49 = object3->field_4.get();
    child_49->field_8.address = addressOf(child_49);
    object3->field_8 = 0;
    auto* object4 = &self->field_28;
    auto* result4 = exe::function_56A710();
    object4->field_4.address = addressOf(result4);
    result4->field_1D = 1;
    auto* child_410 = object4->field_4.get();
    child_410->field_4.address = addressOf(child_410);
    auto* child_411 = object4->field_4.get();
    child_411->field_0.address = addressOf(child_411);
    auto* child_412 = object4->field_4.get();
    child_412->field_8.address = addressOf(child_412);
    object4->field_8 = 0;
    auto* object5 = &self->field_34;
    auto* result5 = exe::function_56A670();
    object5->field_4.address = addressOf(result5);
    result5->field_1D = 1;
    auto* child_413 = object5->field_4.get();
    child_413->field_4.address = addressOf(child_413);
    auto* child_414 = object5->field_4.get();
    child_414->field_0.address = addressOf(child_414);
    auto* child_415 = object5->field_4.get();
    child_415->field_8.address = addressOf(child_415);
    object5->field_8 = 0;
    return self;
}

// 576BE0
// to polish: 3 places without a name, block left with break
bool MultiSessionBrowserScreen_RecordPassesFilters(char* self, Object_31* object) {
    do {
        const s32 value_54 = object->field_54;
        s32 global_E086C0{};
        if (value_54 == 5) {
            if (self[18] == 0) return false;
            global_E086C0 = g_E086C0;
            if (global_E086C0 == 5) break;
        }
        else if (value_54 == 6) {
            if (self[20] == 0) return false;
            global_E086C0 = g_E086C0;
            if (global_E086C0 == 6) break;
        }
        else if (value_54 == 7) {
            if (self[19] == 0) return false;
            global_E086C0 = g_E086C0;
            if (global_E086C0 == 7) break;
        }
        else if (value_54 == 4) {
            if (self[17] == 0) return false;
            global_E086C0 = g_E086C0;
            if (global_E086C0 == 4) break;
        }
        else {
            if (value_54 > 3 || self[16] == 0) return false;
            global_E086C0 = g_E086C0;
            if (global_E086C0 <= 3) break;
        }
        if (global_E086C0 != -1) return false;
    } while (false);
    if ((self[21] != 0 && object->field_2C < u32(at<s32>(self, 580))) || (self[22] != 0 && u32(s32(object->field_2C) - object->field_28) < u32(at<s32>(self, 584))) || (self[23] != 0 && object->field_30 > u32(at<s32>(self, 588)))) {
        return false;
    }
    if (self[24] != 0) {
        auto* singleton = exe::MultiLobbyOptionRegistry_GetSingleton(self);
        auto* multiLobbyOptionRegistry_90 = object->multiLobbyOptionRegistry_90.get();
        if (addressOf(multiLobbyOptionRegistry_90) > singleton->field_B8) {
            auto* singleton2 = exe::MultiLobbyOptionRegistry_GetSingleton(multiLobbyOptionRegistry_90);
            float x = float(object->field_94);
            if (object->field_94 < 0) x += 4.2949673e+09f;
            float x2 = float(s32(object->multiLobbyOptionRegistry_90.address));
            if (s32(object->multiLobbyOptionRegistry_90.address) < 0) x2 += 4.2949673e+09f;
            if (x / x2 > singleton2->field_BC) return false;
        }
    }
    return true;
}

// 576D20
// to polish: 36 places without a name, long
void MultiSessionBrowserScreen_UpdateSelectedRow(s32 value) {
    const s32 value_1FE4 = g_E188A8->field_1FE4;
    String string2{};
    string2.length = value;
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    String string3{};
    String string4{};
    String string5{};
    String string6{};
    String string7{};
    struct { String part; u8 rest[12]; } string8_{};
    String& string8 = string8_.part;
    Object_34* object{};
    s32 length2{};
    s32 value2{};
    if (value_1FE4 != 0) {
        const s32 value3 = at<s32>(pointer<char>(value), 676);
        SessionRecordVector* sessionRecordVector = pointer<SessionRecordVector>(value + 672);
        if (value3 != 0) {
            const s32 value4 = (sessionRecordVector->field_8 - value3) / 160;
            if (value4 != 0) {
                if (at<s32>(pointer<char>(value), 620) == 0) return;
                auto* result = callVirtual<Object_35*>(g_F8A2FC.get(), 37);
                const s32 value_4 = result->field_4;
                if (value_4 != 0) {
                    const s32 value5 = (result->field_8 - value_4) / 160;
                    if (value5 == 1) {
                        string.length = exe::function_566370(callVirtual<s32>(g_F8A2FC.get(), 37), 0);
                        exe::function_56AB80(sessionRecordVector, &string7);
                        const s32 length3 = string7.length;
                        s32 characters = string7.characters.address;
                        bool leave = false;
                        for (;;) {
                            const s32 value_8 = sessionRecordVector->field_8;
                            at<s32>(&string, 8) = value_8;
                            if (characters == at<s32>(&string, 8)) {
                                leave = true;
                                break;
                            }
                            Object_34* object2 = pointer<Object_34>(at<s32>(pointer<char>(characters), 0));
                            Object_36* object3 = pointer<Object_36>(at<s32>(pointer<u8>(string.length), 0));
                            if (object2->field_4 == object3->field_4 && object2->field_8 == object3->field_8) break;
                            characters += 160;
                        }
                        if (!leave) {
                            const s32 allocate2 = addressOf(allocate(160u));
                            string3.length = allocate2;
                            s32 construct{};
                            if (allocate2 == 0) {
                                construct = 0;
                            }
                            else {
                                construct = exe::SessionRecord_Construct(allocate2);
                            }
                            exe::SessionBrowserRow_Create(construct, string.length);
                            auto* result2 = exe::function_574BA0(sessionRecordVector, &string8, length3, characters, construct);
                            SessionRecordVector* length4 = pointer<SessionRecordVector>(result2->length);
                            const s32 characters2 = result2->characters.address;
                            exe::SessionRecordVector_Erase(sessionRecordVector, &string8, length4, characters2 + 160);
                            value = string2.length;
                        }
                        exe::NativeString_Assign(&string4, kText_server_Text);
                        at<s32>(&string, 8) = exe::GuiWidget_FindChildByName(at<s32>(pointer<char>(value), 620), &string4, 1);
                        string4.destroy();
                        exe::NativeString_Assign(&string5, kText_mode_Text);
                        const s32 childByName = exe::GuiWidget_FindChildByName(at<s32>(pointer<char>(value), 620), &string5, 1);
                        string5.destroy();
                        exe::NativeString_Assign(&string6, kText_players_Text);
                        string2.length = exe::GuiWidget_FindChildByName(at<s32>(pointer<char>(value), 620), &string6, 1);
                        string6.destroy();
                        exe::NativeString_Assign(&string3, kText_Connection_Group);
                        exe::GuiWidget_FindChildByName(at<s32>(pointer<char>(value), 620), &string3, 1);
                        string3.destroy();
                        const s32 length5 = string.length;
                        auto* object4 = pointer<SessionRecord>(length5)->field_20 < 8u ? pointer<Object_39>(length5 + 12) : pointer<SessionRecord>(length5)->field_C.field_0.get();
                        exe::NativeString_ConstructFromWideLowBytes(&string3, object4);
                        exe::GuiText_SetLocalisedSource(at<s32>(&string, 8), 2, &string3, 0);
                        string3.destroy();
                        string.length = pointer<SessionRecord>(length5)->field_54;
                        string3.length = 2;
                        auto* result3 = exe::function_5732C0(exe::function_575E80(&exe::MultiLobbyOptionRegistry_GetSingleton(0)->field_10, &string3), &string);
                        exe::NativeString_Assign(&string7, *result3);
                        exe::GuiText_SetEllipsizedSource(childByName, 2, &string7, -1.0f, 1);
                        string7.destroy();
                        exe::NativeString_Assign(&string7, s32(game::exe::var::rdata::rdata_CE7898));
                        auto* concat = exe::NativeString_Concat(exe::NativeString_FromInt(&string8, pointer<SessionRecord>(length5)->field_28), &string, &string7);
                        auto* concatInt = exe::NativeString_ConcatInt(concat, &string3, pointer<SessionRecord>(length5)->field_2C);
                        exe::GuiText_SetLocalisedSource(string2.length, 9, concatInt, 0);
                        string3.destroy();
                        string.destroy();
                        string8.destroy();
                        string7.destroy();
                        auto* object_33 = g_E188A8.get();
                        const u32 value_88 = pointer<SessionRecord>(length5)->field_88;
                        const u32 value_8C = pointer<SessionRecord>(length5)->field_8C;
                        const u32 value6 = object_33->field_72C & value_8C;
                        if ((object_33->field_728 & value_88) == value_88 && value6 == value_8C) {
                            string8.length = bitsOf(0.976471f);
                            string8.characters.address = bitsOf(0.858824f);
                            at<float>(&string8, 8) = 0.6f;
                            at<float>(&string8, 12) = 1.0f;
                            callVirtual(pointer<void>(at<s32>(&string, 8)), 20, {&string8});
                            string8.length = bitsOf(0.976471f);
                            string8.characters.address = bitsOf(0.858824f);
                            at<float>(&string8, 8) = 0.6f;
                            at<float>(&string8, 12) = 1.0f;
                            callVirtual(pointer<void>(childByName), 20, {&string8});
                            string8.length = bitsOf(0.976471f);
                            string8.characters.address = bitsOf(0.858824f);
                            at<float>(&string8, 8) = 0.6f;
                            at<float>(&string8, 12) = 1.0f;
                            callVirtual(pointer<void>(string2.length), 20, {&string8});
                            return;
                        }
                        if (!(g_E194A8 & 1)) {
                            global<u32>(game::exe::var::data::data_E194A8) |= 1;
                            g_E19498 = 1.0f;
                            g_E1949C = 0.0f;
                            g_E194A0 = 0.0f;
                            g_E194A4 = 1.0f;
                        }
                        callVirtual(pointer<void>(at<s32>(&string, 8)), 20, {game::exe::var::data::data_E19498});
                        if (!(g_E194A8 & 1)) {
                            global<u32>(game::exe::var::data::data_E194A8) |= 1;
                            g_E19498 = 1.0f;
                            g_E1949C = 0.0f;
                            g_E194A0 = 0.0f;
                            g_E194A4 = 1.0f;
                        }
                        callVirtual(pointer<void>(childByName), 20, {game::exe::var::data::data_E19498});
                        if (!(g_E194A8 & 1)) {
                            global<u32>(game::exe::var::data::data_E194A8) |= 1;
                            g_E19498 = 1.0f;
                            g_E1949C = 0.0f;
                            g_E194A0 = 0.0f;
                            g_E194A4 = 1.0f;
                        }
                        length2 = string2.length;
                        object = pointer<Object_34>(at<s32>(pointer<char>(length2), 0));
                        value2 = game::exe::var::data::data_E19498;
                        call(u32(object->field_50), length2, {value2});
                        return;
                    }
                }
            }
        }
    }
    if (at<s32>(pointer<char>(value), 620) == 0) return;
    auto* result4 = callVirtual<Object_40*>(g_F8A2FC.get(), 37);
    const s32 value_42 = result4->field_4;
    if (value_42 != 0) {
        const s32 value7 = (result4->field_8 - value_42) / 160;
        if (value7 == 1) return;
    }
    exe::NativeString_Assign(&string7, kText_server_Text);
    string3.length = exe::GuiWidget_FindChildByName(at<s32>(pointer<char>(value), 620), &string7, 1);
    string7.destroy();
    exe::NativeString_Assign(&string6, kText_mode_Text);
    const s32 childByName2 = exe::GuiWidget_FindChildByName(at<s32>(pointer<char>(value), 620), &string6, 1);
    string6.destroy();
    exe::NativeString_Assign(&string5, kText_players_Text);
    length2 = exe::GuiWidget_FindChildByName(at<s32>(pointer<char>(value), 620), &string5, 1);
    string5.destroy();
    exe::NativeString_Assign(&string2, kText_Connection_Group);
    exe::GuiWidget_FindChildByName(at<s32>(pointer<char>(value), 620), &string2, 1);
    string2.destroy();
    if (!(g_E19494 & 1)) {
        global<u32>(game::exe::var::data::data_E19494) |= 1;
        g_E19484 = 0.5f;
        g_E19488 = 0.5f;
        g_E1948C = 0.5f;
        g_E19490 = 1.0f;
    }
    callVirtual(pointer<void>(string3.length), 20, {game::exe::var::data::data_E19484});
    if (!(g_E19494 & 1)) {
        global<u32>(game::exe::var::data::data_E19494) |= 1;
        g_E19484 = 0.5f;
        g_E19488 = 0.5f;
        g_E1948C = 0.5f;
        g_E19490 = 1.0f;
    }
    callVirtual(pointer<void>(childByName2), 20, {game::exe::var::data::data_E19484});
    if (!(g_E19494 & 1)) {
        global<u32>(game::exe::var::data::data_E19494) |= 1;
        g_E19484 = 0.5f;
        g_E19488 = 0.5f;
        g_E1948C = 0.5f;
        g_E19490 = 1.0f;
    }
    object = pointer<Object_34>(at<s32>(pointer<char>(length2), 0));
    value2 = game::exe::var::data::data_E19484;
    call(u32(object->field_50), length2, {value2});
}

// 577650
// to polish: 210 places without a name, block left with break, long
void MultiSessionBrowserScreen_RefreshRowDetails(char* self, SessionRecord* sessionRecord) {
    GuiListbox* guiListbox = pointer<GuiListbox>(at<s32>(self, 48));
    const s32 value = guiListbox->isPaged == 0 ? 0 : guiListbox->firstOfPage;
    const s32 selectedIndex = exe::GuiListbox_GetSelectedIndex(guiListbox);
    const s32 value2 = at<s32>(self, 676);
    const s32 value3 = selectedIndex + value;
    auto* sessionRecordVector = as<SessionRecordVector>(self + 672);
    struct { String part; u8 rest[68]; } string3_{};
    String& string3 = string3_.part;
    if (value2 != 0) {
        const s32 value4 = (sessionRecordVector->field_8 - value2) / 160;
        if (value4 != 0 && value3 >= 0) {
            const s32 value_4 = sessionRecordVector->field_4;
            if (value_4 != 0) {
                const u32 value5 = (sessionRecordVector->field_8 - value_4) / 160;
                if (u32(value3) < value5) {
                    auto* result = exe::function_5663B0(sessionRecordVector, value3);
                    at<s32>(&string3, 8) = 0;
                    at<s32>(&string3, 12) = 0;
                    String string{};
                    string.length = 1;
                    exe::function_573340(advance(&string3, 44), exe::function_575E80(&exe::MultiLobbyOptionRegistry_GetSingleton(0)->field_34, &string));
                    string.length = result->field_24;
                    at<s32>(&string3, 20) = at<s32>(&string3, 48);
                    auto* result2 = exe::function_56B8C0(advance(&string3, 44), &string3, &string);
                    String string2{};
                    if (addressOf(result2->field_4.get()) == u32(at<s32>(&string3, 20))) {
                        exe::NativeString_AssignCString(advance(&string3, 8), kText_FE_unknown_mapname);
                    }
                    else {
                        string.length = result->field_24;
                        string2.length = 1;
                        auto* result3 = exe::function_5732C0(exe::function_575E80(&exe::MultiLobbyOptionRegistry_GetSingleton(0)->field_34, &string2), &string);
                        exe::NativeString_AssignHeader(advance(&string3, 8), exe::NativeString_Assign(&string3, *result3));
                        string3.destroy();
                    }
                    GuiListbox* guiListbox2 = pointer<GuiListbox>(at<s32>(self, 48));
                    const s32 value6 = guiListbox2->isPaged == 0 ? 0 : guiListbox2->firstOfPage;
                    self[612] = exe::SessionRecord_HasRequiredContent(exe::function_5663B0(sessionRecordVector, exe::GuiListbox_GetSelectedIndex(guiListbox2) + value6));
                    exe::GuiText_SetLocalisedSource(at<s32>(self, 208), result, advance(&string3, 8), 1);
                    const s32 value_24 = result->field_24;
                    string2.length = 1;
                    string.length = value_24;
                    string3.length = 1;
                    auto* result4 = exe::function_575FD0(&exe::MultiLobbyOptionRegistry_GetSingleton(0)->field_1C, &string2);
                    at<s32>(&string3, 20) = result4->field_4.address;
                    auto* result5 = exe::function_56B930(exe::function_575FD0(&exe::MultiLobbyOptionRegistry_GetSingleton(0)->field_1C, &string3), advance(&string3, 28), &string);
                    u32 result6{};
                    if (addressOf(result5->field_4.get()) == u32(at<s32>(&string3, 20))) {
                        callVirtual(pointer<void>(at<s32>(self, 160)), 34, {0, 0, 1.0f});
                        GuiIcon* guiIcon = pointer<GuiIcon>(at<s32>(self, 160));
                        at<float>(&string3, 56) = 0.0f;
                        at<float>(&string3, 60) = 0.0f;
                        at<float>(&string3, 64) = 1.0f;
                        at<float>(&string3, 68) = 1.0f;
                        exe::GuiIcon_SetUvRect(guiIcon, advance(&string3, 56));
                        result6 = callVirtual<u32>(pointer<void>(at<s32>(self, 156)), 13, {1});
                    }
                    else {
                        s32 value7{};
                        do {
                            string3.length = result->field_24;
                            string2.length = 1;
                            const s32 result7 = exe::function_573410(exe::function_575FD0(&exe::MultiLobbyOptionRegistry_GetSingleton(0)->field_1C, &string2), &string3);
                            value7 = at<s32>(pointer<u8>(result7), 0) * 8 - 7;
                            exe::function_56AC70(g_E198AC->field_5C + 36, &string3);
                            if (exe::function_568F00(&string3, exe::function_56ACA0(g_E198AC->field_5C + 36, advance(&string3, 16)))) {
                                s32 characters = string3.characters.address;
                                bool leave = false;
                                u32 value8{};
                                for (;;) {
                                    auto* copyConstruct = exe::NativeString_CopyConstruct(&string2, characters);
                                    s32 value_42 = copyConstruct->field_4;
                                    if (value_42 == 0) value_42 = game::exe::var::data::data_E194AC;
                                    const s32 result8 = exe::function_BF8417(value_42);
                                    const s32 characters2 = string2.characters.address;
                                    value8 = (value8 & 0xFFFFFFu) | (result8 != result->field_24) * 0x1000000;
                                    if (characters2 != 0) {
                                        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string2.length + 1);
                                        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                                        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, sizedStoragePool, 1);
                                    }
                                    if (value8 >> 24 == 0u) break;
                                    characters += 1076;
                                    const s32 value9 = g_E198AC->field_5C + 36;
                                    string3.characters.address = characters;
                                    if (!exe::function_568F00(&string3, exe::function_56ACA0(value9, advance(&string3, 16)))) {
                                        leave = true;
                                        break;
                                    }
                                }
                                if (leave) break;
                                const s32 value_54 = result->field_54;
                                bool leave2 = false;
                                Vec3* p{};
                                switch (value_54) {
                                case 0: case 1: case 2: case 3: {
                                    const s32 value_58 = result->field_58;
                                    switch (value_58) {
                                    case 0: {
                                        auto* result9 = exe::function_569FF0(&string3);
                                        at<float>(&string3, 16) = result9->field_364;
                                        at<float>(&string3, 24) = result9->field_36C;
                                        p = &exe::function_569FF0(&string3)->field_370;
                                        value7 += 6;
                                        break;
                                    }
                                    case 1: {
                                        auto* result10 = exe::function_569FF0(&string3);
                                        at<float>(&string3, 16) = result10->field_37C;
                                        at<float>(&string3, 24) = result10->field_384;
                                        p = &exe::function_569FF0(&string3)->field_388;
                                        value7 += 5;
                                        break;
                                    }
                                    case 2: {
                                        auto* result11 = exe::function_569FF0(&string3);
                                        at<float>(&string3, 16) = result11->field_394;
                                        at<float>(&string3, 24) = result11->field_39C;
                                        p = &exe::function_569FF0(&string3)->field_3A0;
                                        value7 += 4;
                                        break;
                                    }
                                    case 3: {
                                        auto* result12 = exe::function_569FF0(&string3);
                                        at<float>(&string3, 16) = result12->field_3AC;
                                        at<float>(&string3, 24) = result12->field_3B4;
                                        p = &exe::function_569FF0(&string3)->field_3B8;
                                        value7 += 3;
                                        break;
                                    }
                                    default: {
                                        leave2 = true;
                                        break;
                                    }
                                    }
                                    if (leave2) break;
                                    break;
                                }
                                case 4: {
                                    auto* result13 = exe::function_569FF0(&string3);
                                    at<float>(&string3, 16) = result13->field_3F4;
                                    at<float>(&string3, 24) = result13->field_3FC;
                                    p = &exe::function_569FF0(&string3)->field_400;
                                    ++value7;
                                    break;
                                }
                                case 5: {
                                    auto* result14 = exe::function_569FF0(&string3);
                                    at<float>(&string3, 16) = result14->field_40C;
                                    at<float>(&string3, 24) = result14->field_414;
                                    p = &exe::function_569FF0(&string3)->field_418;
                                    value7 += 2;
                                    break;
                                }
                                case 6: {
                                    auto* result15 = exe::function_569FF0(&string3);
                                    at<float>(&string3, 16) = result15->field_3C4;
                                    at<float>(&string3, 24) = result15->field_3CC;
                                    p = &exe::function_569FF0(&string3)->field_3D0;
                                    value7 += 7;
                                    break;
                                }
                                case 7: {
                                    auto* result16 = exe::function_569FF0(&string3);
                                    at<float>(&string3, 16) = result16->field_3DC;
                                    at<float>(&string3, 24) = result16->field_3E4;
                                    p = &exe::function_569FF0(&string3)->field_3E8;
                                    break;
                                }
                                default: {
                                    leave2 = true;
                                    break;
                                }
                                }
                                if (!leave2) {
                                    at<float>(&string3, 28) = p->x;
                                    at<float>(&string3, 36) = p->z;
                                }
                                const float x = at<float>(&string3, 24);
                                GuiIcon* guiIcon2 = pointer<GuiIcon>(at<s32>(self, 160));
                                string3.length = bitsOf((x - -1.5e+04f) / 3e+04f);
                                const float x2 = 0.0f - 1.0f;
                                at<float>(&string3, 60) = floatOf(string3.length) * x2 + 1.0f;
                                const float x3 = at<float>(&string3, 36);
                                string3.length = bitsOf((x3 - -1.5e+04f) / 3e+04f);
                                at<float>(&string3, 68) = x2 * floatOf(string3.length) + 1.0f;
                                const float x4 = at<float>(&string3, 16);
                                string3.length = bitsOf((x4 - -1.5e+04f) / 3e+04f);
                                const float x5 = 1.0f - 0.0f;
                                at<float>(&string3, 56) = floatOf(string3.length) * x5 + 0.0f;
                                string3.length = bitsOf((at<float>(&string3, 28) - -1.5e+04f) / 3e+04f);
                                at<float>(&string3, 64) = 0.0f + x5 * floatOf(string3.length);
                                string3.length = bitsOf(x4 - at<float>(&string3, 28));
                                string3.length = bitsOf(std::fabs(floatOf(string3.length)));
                                string2.length = string3.length;
                                string3.length = bitsOf(x - x3);
                                string3.length = bitsOf(std::fabs(floatOf(string3.length)));
                                string3.length = string3.length;
                                string.length = bitsOf(floatOf(string2.length) / floatOf(string3.length));
                                exe::GuiIcon_SetUvRect(guiIcon2, advance(&string3, 56));
                                const float length2 = floatOf(string.length);
                                if (1.0f > length2) {
                                    string3.length = bitsOf(length2 * 1.5e+02f / 9.6e+02f);
                                }
                                else {
                                    string3.length = bitsOf(0.15625f);
                                    if (floatOf(string.length) > 1.0f) {
                                        GuiIcon* guiIcon3 = pointer<GuiIcon>(at<s32>(self, 160));
                                        string3.characters.address = bitsOf(1.5e+02f / length2 / 7.2e+02f);
                                        callVirtual(guiIcon3, 22 /* SetSize */, {&string3});
                                        break;
                                    }
                                }
                                GuiIcon* guiIcon4 = pointer<GuiIcon>(at<s32>(self, 160));
                                string3.characters.address = bitsOf(0.20833333f);
                                callVirtual(guiIcon4, 22 /* SetSize */, {&string3});
                            }
                        } while (false);
                        callVirtual(pointer<void>(at<s32>(self, 156)), 13, {0});
                        result6 = callVirtual<u32>(pointer<void>(at<s32>(self, 160)), 34, {value7, 0, 1.0f});
                    }
                    const u32 value10 = (result6 & 0xFFFFFF00u) | result->field_48;
                    s32 value11{};
                    if (u8(value10) <= 20 && u8(value10) != 0) {
                        const u32 value12 = (value10 & 0xFFFF0000u) | u8(value10);
                        callVirtual(pointer<void>(at<s32>(self, 220)), 34, {(value12 & 0xFFFF0000u) | u16(u16(value12) - 1), 0, 1.0f});
                        callVirtual(pointer<void>(at<s32>(self, 220)), 13, {1});
                        value11 = 0;
                    }
                    else {
                        exe::GuiText_SetLocalisedCString(at<s32>(self, 196), result, s32(game::exe::var::rdata::rdata_CEED40), 1);
                        callVirtual(pointer<void>(at<s32>(self, 220)), 13, {0});
                        value11 = 1;
                    }
                    const u32 result17 = callVirtual<u32>(pointer<void>(at<s32>(self, 196)), 13, {value11});
                    const u32 value13 = (result17 & 0xFFFFFF00u) | result->field_49;
                    s32 value14{};
                    if (u8(value13) <= 20 && u8(value13) != 0) {
                        const u32 value15 = (value13 & 0xFFFF0000u) | u8(value13);
                        callVirtual(pointer<void>(at<s32>(self, 224)), 34, {(value15 & 0xFFFF0000u) | u16(u16(value15) - 1), 0, 1.0f});
                        callVirtual(pointer<void>(at<s32>(self, 224)), 13, {1});
                        value14 = 0;
                    }
                    else {
                        exe::GuiText_SetLocalisedCString(at<s32>(self, 204), result, s32(game::exe::var::rdata::rdata_CEED40), 1);
                        callVirtual(pointer<void>(at<s32>(self, 224)), 13, {0});
                        value14 = 1;
                    }
                    callVirtual(pointer<void>(at<s32>(self, 204)), 13, {value14});
                    auto* singleton2 = exe::MultiLobbyOptionRegistry_GetSingleton(0);
                    if (u32(result->field_90) <= singleton2->field_B8) {
                        exe::GuiText_SetLocalisedCString(at<s32>(self, 216), result, s32(game::exe::var::rdata::rdata_CEED40), 1);
                        callVirtual(pointer<void>(at<s32>(self, 228)), 13, {0});
                        s32* p2 = pointer<s32>(at<s32>(pointer<u8>(at<s32>(self, 216)), 0) + 52);
                        const s32 result18 = callVirtual<s32>(g_F8A2FC.get(), 102);
                        call(u32(*p2), at<s32>(self, 216), {result18});
                        GuiText* guiText = pointer<GuiText>(at<s32>(self, 216));
                        at<float>(&string3, 56) = 0.976471f;
                        at<float>(&string3, 60) = 0.858824f;
                        at<float>(&string3, 64) = 0.6f;
                        at<float>(&string3, 68) = 1.0f;
                        callVirtual(guiText, 20 /* SetColor */, {advance(&string3, 56)});
                    }
                    else {
                        callVirtual(pointer<void>(at<s32>(self, 228)), 13, {0});
                        exe::NativeString_Assign(&string2, kText_x);
                        float x6 = float(result->field_94);
                        if (result->field_94 < 0) x6 += 4.2949673e+09f;
                        float x7 = float(result->field_90);
                        if (result->field_90 < 0) x7 += 4.2949673e+09f;
                        auto* concat = exe::NativeString_Concat(exe::NativeString_FromInt(advance(&string3, 16), s32(x6 / x7 * 1e+02f)), &string, &string2);
                        exe::GuiText_SetLocalisedSource(at<s32>(self, 216), result, concat, 0);
                        string.destroy();
                        advance(&string3, 16)->destroy();
                        string2.destroy();
                        s32* p3 = pointer<s32>(at<s32>(pointer<u8>(at<s32>(self, 216)), 0) + 52);
                        const s32 result19 = callVirtual<s32>(g_F8A2FC.get(), 102);
                        call(u32(*p3), at<s32>(self, 216), {result19});
                        auto* singleton3 = exe::MultiLobbyOptionRegistry_GetSingleton(0);
                        float x8 = float(result->field_94);
                        if (result->field_94 < 0) x8 += 4.2949673e+09f;
                        float x9 = float(result->field_90);
                        if (result->field_90 < 0) x9 += 4.2949673e+09f;
                        if (x8 / x9 > singleton3->field_BC) {
                            s32* p4 = pointer<s32>(at<s32>(pointer<u8>(at<s32>(self, 216)), 0) + 80);
                            const s32 staticRed = exe::GuiColour_StaticRed();
                            call(u32(*p4), at<s32>(self, 216), {staticRed});
                        }
                        else {
                            GuiText* guiText2 = pointer<GuiText>(at<s32>(self, 216));
                            at<float>(&string3, 56) = 0.976471f;
                            at<float>(&string3, 60) = 0.858824f;
                            at<float>(&string3, 64) = 0.6f;
                            at<float>(&string3, 68) = 1.0f;
                            callVirtual(guiText2, 20 /* SetColor */, {advance(&string3, 56)});
                        }
                    }
                    Object_7* object = pointer<Object_7>(at<s32>(&string3, 48));
                    exe::function_572270(advance(&string3, 44), advance(&string3, 28), advance(&string3, 44), object->field_0, advance(&string3, 44), object);
                    exe::free(at<s32>(&string3, 48));
                    const s32 value16 = at<s32>(&string3, 12);
                    at<s32>(&string3, 48) = 0;
                    at<s32>(&string3, 52) = 0;
                    if (value16 != 0) {
                        SizedStoragePool* sizedStoragePool2 = pointer<SizedStoragePool>(at<s32>(&string3, 8) + 1);
                        auto* singleton4 = exe::SizedStoragePool_GetSingleton(sizedStoragePool2);
                        exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, value16, sizedStoragePool2, 1);
                    }
                    return;
                }
            }
        }
    }
    exe::GuiText_SetLocalisedCString(at<s32>(self, 208), sessionRecord, s32(game::exe::var::rdata::rdata_CEED40), 1);
    callVirtual(pointer<void>(at<s32>(self, 160)), 34, {0, 0, 1.0f});
    GuiIcon* guiIcon5 = pointer<GuiIcon>(at<s32>(self, 160));
    at<float>(&string3, 28) = 0.0f;
    guiIcon5->field_118 = at<s32>(&string3, 28);
    at<float>(&string3, 32) = 0.0f;
    guiIcon5->field_11C = at<s32>(&string3, 32);
    at<float>(&string3, 36) = 1.0f;
    at<float>(&string3, 40) = 1.0f;
    const s32 value17 = at<s32>(&string3, 40);
    guiIcon5->field_120 = at<s32>(&string3, 36);
    guiIcon5->field_124 = value17;
    callVirtual(guiIcon5, 35 /* RebuildCurrentState */);
    callVirtual(pointer<void>(at<s32>(self, 156)), 13, {1});
    exe::GuiText_SetLocalisedCString(at<s32>(self, 196), sessionRecord, s32(game::exe::var::rdata::rdata_CEED40), 1);
    callVirtual(pointer<void>(at<s32>(self, 220)), 13, {0});
    callVirtual(pointer<void>(at<s32>(self, 196)), 13, {1});
    exe::GuiText_SetLocalisedCString(at<s32>(self, 204), sessionRecord, s32(game::exe::var::rdata::rdata_CEED40), 1);
    callVirtual(pointer<void>(at<s32>(self, 224)), 13, {0});
    callVirtual(pointer<void>(at<s32>(self, 204)), 13, {1});
    exe::GuiText_SetLocalisedCString(at<s32>(self, 216), sessionRecord, s32(game::exe::var::rdata::rdata_CEED40), 1);
    callVirtual(pointer<void>(at<s32>(self, 228)), 13, {0});
    s32* p5 = pointer<s32>(at<s32>(pointer<u8>(at<s32>(self, 216)), 0) + 52);
    const s32 result20 = callVirtual<s32>(g_F8A2FC.get(), 102);
    call(u32(*p5), at<s32>(self, 216), {result20});
}

// 578320
// to polish: 8 places without a name
void SessionBrowserRow_SetConnectionIcons(SessionBrowserRow* self, s32 value) {
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    string.length = value;
    at<s32>(&string, 8) = addressOf(self);
    auto* object = pointer<Object_50>(game::exe::var::data::data_E08738);
    s32 value2 = 0;
    String string2{};
    String string3{};
    Object_51* object2{};
    Object_51* object3{};
    do {
        auto* singleton = exe::MultiLobbyOptionRegistry_GetSingleton(0);
        auto* child_0 = object->field_0.get();
        const s32 value3 = addressOf(advance(child_0, 1));
        if (at<s32>(singleton, s32(addressOf(object)) + -0xE086A8) > string.length) {
            string3.length = 0;
            string3.characters.address = 0;
            auto* object4 = child_0;
            for (;;) {
                object3 = advance(object4, 1);
                if (object4->field_0 == 0) break;
                object4 = object3;
            }
            exe::NativeString_Resize(&string3, s32(addressOf(object3)) - value3, 1);
            const s32 characters = string3.characters.address;
            if (characters != 0) std::memcpy(pointer<void>(characters), child_0, u32(string3.length + 1));
            callVirtual(pointer<void>(exe::GuiWidget_FindChildByName(self, &string3, 1)), 13, {0});
            string3.destroy();
        }
        else {
            string2.length = 0;
            string2.characters.address = 0;
            auto* object5 = child_0;
            for (;;) {
                object2 = advance(object5, 1);
                if (object5->field_0 == 0) break;
                object5 = object2;
            }
            exe::NativeString_Resize(&string2, s32(addressOf(object2)) - value3, 1);
            const s32 characters2 = string2.characters.address;
            if (characters2 != 0) std::memcpy(pointer<void>(characters2), child_0, u32(string2.length + 1));
            callVirtual(pointer<void>(exe::GuiWidget_FindChildByName(self, &string2, 1)), 13, {1});
            string2.destroy();
            ++value2;
        }
        object = advance(object, 4);
    } while (s32(addressOf(object)) < s32(game::exe::var::data::data_E0874C));
    const s32 value4 = value2 >= 2 ? value2 < 4 : 2;
    auto* object6 = pointer<Object_52>(game::exe::var::data::data_E08738);
    for (;;) {
        const s32 value_0 = object6->field_0;
        string.construct(pointer<char>(value_0));
        callVirtual(pointer<void>(exe::GuiWidget_FindChildByName(at<s32>(&string, 8), &string, 1)), 34, {value4, 0, 1.0f});
        string.destroy();
        object6 = advance(object6, 4);
        if (s32(addressOf(object6)) >= s32(game::exe::var::data::data_E0874C)) return;
    }
}

// ---- functions whose arguments come in registers
void enter_577650(Cpu& c) { enterPrivate(c, 0, [&] { return MultiSessionBrowserScreen_RefreshRowDetails(incoming<char*>(c.ecx), incoming<SessionRecord*>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::network::TMPL_SessionRecord_IntroSortLoop_00574a50), "auto_network", "TMPL_SessionRecord_IntroSortLoop", GAME_REGISTERS(TMPL_SessionRecord_IntroSortLoop)},
    {EXE_ROW(fn::network::fn_574BA0), "auto_network", "function_574BA0", GAME_MEMBER(function_574BA0)},
    {EXE_ROW(fn::network::fn_575940), "auto_network", "function_575940", GAME_MEMBER(function_575940)},
    {EXE_ROW(fn::network::fn_5759B0), "auto_network", "function_5759B0", GAME_MEMBER(function_5759B0)},
    {EXE_ROW(fn::network::function_575A20), "auto_network", "function_575A20", GAME_MEMBER(function_575A20)},
    {EXE_ROW(fn::network::fn_575E80), "auto_network", "function_575E80", GAME_MEMBER(function_575E80)},
    {EXE_ROW(fn::network::fn_575FD0), "auto_network", "function_575FD0", GAME_MEMBER(function_575FD0)},
    {EXE_ROW(fn::network::MultiLobbyOptionRegistry_Construct), "auto_network", "MultiLobbyOptionRegistry_Construct", GAME_MEMBER(MultiLobbyOptionRegistry_Construct)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_RecordPassesFilter), "auto_network", "MultiSessionBrowserScreen_RecordPassesFilters", GAME_MEMBER(MultiSessionBrowserScreen_RecordPassesFilters)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_UpdateSelectedRow), "auto_network", "MultiSessionBrowserScreen_UpdateSelectedRow", GAME_MEMBER(MultiSessionBrowserScreen_UpdateSelectedRow)},
    {s32(game::exe::fn::network::BSP_MultiSessionBrowserScreen_RefreshRowDetails), "auto_network", "MultiSessionBrowserScreen_RefreshRowDetails", enter_577650},
    {EXE_ROW(fn::hud::BSP_SessionBrowserRow_SetConnectionIcons), "auto_network", "SessionBrowserRow_SetConnectionIcons", GAME_REGISTERS(SessionBrowserRow_SetConnectionIcons)},
};
extern "C" const x32::Fn k3a_00574A50 = GAME_REGISTERS(TMPL_SessionRecord_IntroSortLoop); extern "C" void k3_00574A50(x32::Cpu& c) { k3a_00574A50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00576BE0 = GAME_MEMBER(MultiSessionBrowserScreen_RecordPassesFilters); extern "C" void k3_00576BE0(x32::Cpu& c) { k3a_00576BE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00576D20 = GAME_MEMBER(MultiSessionBrowserScreen_UpdateSelectedRow); extern "C" void k3_00576D20(x32::Cpu& c) { k3a_00576D20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00574BA0 = GAME_MEMBER(function_574BA0); extern "C" void k3_00574BA0(x32::Cpu& c) { k3a_00574BA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00575940 = GAME_MEMBER(function_575940); extern "C" void k3_00575940(x32::Cpu& c) { k3a_00575940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005759B0 = GAME_MEMBER(function_5759B0); extern "C" void k3_005759B0(x32::Cpu& c) { k3a_005759B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00575E80 = GAME_MEMBER(function_575E80); extern "C" void k3_00575E80(x32::Cpu& c) { k3a_00575E80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00575FD0 = GAME_MEMBER(function_575FD0); extern "C" void k3_00575FD0(x32::Cpu& c) { k3a_00575FD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00578320 = GAME_REGISTERS(SessionBrowserRow_SetConnectionIcons); extern "C" void k3_00578320(x32::Cpu& c) { k3a_00578320(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00577650 = &::game::xnetwork574a50e::enter_577650; extern "C" void k3_00577650(x32::Cpu& c) { k3a_00577650(c); }   // K3 direct target (batch 6: adapter of this module)
