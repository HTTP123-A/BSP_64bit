// xscript921360_lc1g_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript921360_lc1g_calls.h"

namespace game::xscript921360_lc1g {
namespace {
// 921360
// to polish: 16 places without a name, block left with break, long
void LuaWatchList_FormatValues(LuaWatchList* self, u32) {
    struct { String part; u8 rest[4]; } string5_{};
    String& string5 = string5_.part;
    at<s32>(&string5, 8) = addressOf(self);
    String string{};
    string.construct(pointer<char>(game::exe::var::strings::empty));
    auto* characters = string.characters.get();
    auto* child_0 = self->field_4.field_4->field_0.get();
    auto* object = &self->field_4;
    OnGameStack<LuaObject, 24> luaObject_;
    LuaObject& luaObject = *luaObject_.get();
    Object_5 local{};
    String string2{};
    String string3{};
    struct { String part; u8 rest[4]; } string4_{};
    String& string4 = string4_.part;
    String string6{};
    String string7{};
    String string8{};
    String string9{};
    String string10{};
    String string11{};
    String string12{};
    String string13{};
    String string14{};
    String string15{};
    String string16{};
    String string17{};
    String string18{};
    String string19{};
    String string20{};
    String string21{};
    String string22{};
    String string23{};
    String string24{};
    String string25{};
    String string26{};
    String string27{};
    String string28{};
    String string29{};
    String string30{};
    String string31{};
    String string32{};
    String string33{};
    String string34{};
    String string35{};
    String string36{};
    String string37{};
    LuaValue luaValue{};
    LuaObject luaObject2{};
    LuaObject luaObject3{};
    s32 value_0{};
    char* characters2{};
    String* concat{};
    String* resize{};
    s32 length2{};
    String* concat2{};
    char* characters3{};
    LuaObject* globals{};
    SizedStoragePool* singleton{};
    s32 length3{};
    Object_9* formatSummary{};
    SizedStoragePool* singleton2{};
    s32 value{};
    String* concat3{};
    s32 value_02{};
    s32 value_4{};
    LuaWatchList* luaWatchList{};
    Object_10* toUserdata{};
    s32 value2{};
    String* concat4{};
    String* formatSourceText{};
    SizedStoragePool* singleton3{};
    s32 length4{};
    String* concat5{};
    char* characters4{};
    String* concat6{};
    s32 value_03{};
    LuaWatchList* luaWatchList2{};
    char* characters5{};
    for (;;) {
        auto* child_4 = object->field_4.get();
        luaValue.field_C.address = addressOf(child_0);
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_4) break;
        do {
            globals = exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &luaObject3);
            checked::checkIterator(child_0 != object->field_4.get());
            luaWatchList = as<LuaWatchList>(advance(child_0, 8));
            at<s32>(&string4, 8) = addressOf(luaWatchList);
            exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_ResolveDotPath(globals, &luaObject2, luaWatchList, &local.field_3));
            if (local.field_3 == 0) {
                string4.construct(pointer<char>(kText_invalid));
                characters5 = string4.characters.get();
                checked::checkIterator(child_0 != object->field_4.get());
                value2 = at<s32>(pointer<u8>(at<s32>(&string4, 8)), 4);
                if (value2 == 0) value2 = game::exe::var::data::data_F899A1;
                string5.length = 0;
                string5.characters.address = 0;
                exe::NativeString_Resize(&string5, s32(std::strlen(as<char>(pointer<void>(value2)))), 1);
                characters3 = string5.characters.get();
                length3 = string5.length;
                if (characters3) std::memcpy(characters3, pointer<void>(value2), u32(length3 + 1));
                concat4 = exe::NativeString_Concat(exe::NativeString_Concat(&string, &string21, &string5), &string18, &string4);
                if (&string == concat4) {
                    resize = &string;
                }
                else {
                    resize = exe::NativeString_Resize(&string, concat4->length, 1);
                    if (concat4->length != 0) {
                        resize = as<String>(std::memcpy(string.characters.get(), concat4->characters.get(), u32(string.length)));
                    }
                }
                string18.destroy();
                string21.destroy();
                if (characters3) {
                    singleton2 = exe::SizedStoragePool_GetSingleton(0);
                    resize = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters3, length3 + 1, 1);
                }
                if (!characters5) break;
                luaObject.owned = 1;
                luaObject.tracked = string4.length + 1;
                luaObject.accuracy20percentRange.address = addressOf(characters5);
            }
            else {
                if (!exe::LuaObject_IsTable(&luaObject2)) {
                    if (!exe::LuaObject_IsLightUserdata(&luaObject2)) {
                        exe::NativeString_Assign(&string17, s32(game::exe::var::rdata::rdata_CE4390));
                        exe::NativeString_Assign(&string15, kText_x);
                        checked::checkIterator(child_0 != object->field_4.get());
                        value_02 = luaWatchList->field_4.field_0;
                        if (value_02 == 0) value_02 = game::exe::var::data::data_F899A1;
                        exe::NativeString_Assign(&string13, value_02);
                        formatSourceText = exe::LuaValue_FormatSourceText(&luaValue, &luaObject2);
                        concat = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(&string, &string36, &string13), &string34, &string15), &string30, formatSourceText), &string28, &string17);
                        if (&string == concat) {
                            resize = concat;
                        }
                        else {
                            resize = exe::NativeString_Resize(&string, concat->length, 1);
                            if (concat->length != 0) resize = as<String>(std::memcpy(string.characters.get(), concat->characters.get(), u32(string.length)));
                        }
                        string28.destroy();
                        string30.destroy();
                        string34.destroy();
                        string36.destroy();
                        as<String>(&luaValue)->destroy();
                        string13.destroy();
                        string15.destroy();
                        characters4 = string17.characters.get();
                        if (!characters4) break;
                        length4 = string17.length;
                    }
                    else {
                        toUserdata = exe::LuaObject_ToUserdata(&luaObject2);
                        if (!toUserdata) {
                            exe::NativeString_Assign(&string11, s32(game::exe::var::rdata::rdata_CE4390));
                            exe::NativeString_Assign(&string9, kText_ptr_x_invalid);
                            checked::checkIterator(child_0 != object->field_4.get());
                            value_0 = luaWatchList->field_4.field_0;
                            if (value_0 == 0) value_0 = game::exe::var::data::data_F899A1;
                            exe::NativeString_Assign(&string8, value_0);
                            concat3 = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(&string, &string26, &string8), &string24, &string9), &string22, &string11);
                            if (&string == concat3) {
                                resize = &string;
                            }
                            else {
                                resize = exe::NativeString_Resize(&string, concat3->length, 1);
                                if (concat3->length != 0) {
                                    resize = as<String>(std::memcpy(string.characters.get(), concat3->characters.get(), u32(string.length)));
                                }
                            }
                            string22.destroy();
                            string24.destroy();
                            string26.destroy();
                            string8.destroy();
                            string9.destroy();
                            characters4 = string11.characters.get();
                            if (!characters4) break;
                            length4 = string11.length;
                        }
                        else {
                            exe::NativeString_Assign(&string12, kText_x_);
                            exe::NativeString_Assign(&string14, callVirtual<s32>(toUserdata, 4));
                            exe::NativeString_Assign(&string10, kText_x__);
                            exe::NativeString_Assign(&string16, kText_ptr);
                            checked::checkIterator(child_0 != object->field_4.get());
                            value_03 = luaWatchList->field_4.field_0;
                            if (value_03 == 0) value_03 = game::exe::var::data::data_F899A1;
                            exe::NativeString_Assign(&string7, value_03);
                            concat2 = exe::NativeString_Concat(exe::NativeString_Concat(&string, &string20, &string7), &string19, &string16);
                            concat6 = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_ConcatInt(concat2, &string31, toUserdata->field_174), &string29, &string10), &string35, &string14), &string27, &string12);
                            if (&string == concat6) {
                                resize = &string;
                            }
                            else {
                                resize = exe::NativeString_Resize(&string, concat6->length, 1);
                                if (concat6->length != 0) {
                                    resize = as<String>(std::memcpy(string.characters.get(), concat6->characters.get(), u32(string.length)));
                                }
                            }
                            string27.destroy();
                            string35.destroy();
                            string29.destroy();
                            string31.destroy();
                            string19.destroy();
                            string20.destroy();
                            string7.destroy();
                            string16.destroy();
                            string10.destroy();
                            string14.destroy();
                            characters4 = string12.characters.get();
                            if (!characters4) break;
                            length4 = string12.length;
                        }
                    }
                }
                else {
                    string2.construct(pointer<char>(kText_x_));
                    luaObject.owned = 3;
                    exe::LuaObject_CopyConstruct(&luaObject, &luaObject2);
                    luaWatchList2 = pointer<LuaWatchList>(at<s32>(&string5, 8));
                    formatSummary = exe::LuaTable_FormatSummary_placed(luaWatchList2, &string37, &luaObject);
                    value_4 = formatSummary->field_4;
                    if (value_4 == 0) value_4 = game::exe::var::data::data_F899A1;
                    local.field_4.construct(pointer<char>(value_4));
                    string3.construct(pointer<char>(kText_table));
                    checked::checkIterator(child_0 != object->field_4.get());
                    value = at<s32>(pointer<u8>(at<s32>(&string4, 8)), 4);
                    if (value == 0) value = game::exe::var::data::data_F899A1;
                    string6.length = 0;
                    string6.characters.address = 0;
                    exe::NativeString_Resize(&string6, s32(std::strlen(as<char>(pointer<void>(value)))), 1);
                    characters2 = string6.characters.get();
                    length2 = string6.length;
                    if (characters2) std::memcpy(characters2, pointer<void>(value), u32(length2 + 1));
                    concat5 = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(&string, &string25, &string6), &string33, &string3), &string23, &local.field_4), &string32, &string2);
                    if (&string == concat5) {
                        resize = &string;
                    }
                    else {
                        resize = exe::NativeString_Resize(&string, concat5->length, 1);
                        if (concat5->length != 0) {
                            resize = as<String>(std::memcpy(string.characters.get(), concat5->characters.get(), u32(string.length)));
                        }
                    }
                    string32.destroy();
                    string23.destroy();
                    string33.destroy();
                    string25.destroy();
                    if (characters2) {
                        singleton = exe::SizedStoragePool_GetSingleton(0);
                        resize = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, length2 + 1, 1);
                    }
                    string3.destroy();
                    local.field_4.destroy();
                    string37.destroy();
                    characters4 = string2.characters.get();
                    if (!characters4) break;
                    length4 = string2.length;
                }
                luaObject.owned = 1;
                luaObject.tracked = length4 + 1;
                luaObject.accuracy20percentRange.address = addressOf(characters4);
            }
            singleton3 = exe::SizedStoragePool_GetSingleton(0);
            resize = exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, luaObject.accuracy20percentRange, luaObject.tracked, luaObject.owned);
        } while (false);
        exe::LuaObject_Destruct(&luaObject2, resize);
        auto* child_C = luaValue.field_C.get();
        object = pointer<Object_2>(at<s32>(&string5, 8) + 4);
        checked::checkIterator(child_C != object->field_4.get());
        child_0 = child_C->field_0.get();
        characters = string.characters.get();
    }
    if (characters) {
        const s32 value3 = string.length + 1;
        auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters, value3, 1);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaWatchList_FormatValues), "lanec_script", "LuaWatchList_FormatValues", GAME_MEMBER(LuaWatchList_FormatValues)},
};
const bool installed = install(rows);
}  // namespace
}
