// xsave6aedc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/script/lua_handles.h"
#include "xsave6aedc0e_calls.h"

namespace game::xsave6aedc0e {
namespace {
// 6AEDC0
void MissionSave_EncodeEntityRefByIntKey(MissionSave* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(1);
    LuaObject luaObject{};
    exe::LuaObject_GetByIndex(&luaObject2, &luaObject, self);
    auto* toUserdata = script::unitOnly(exe::LuaObject_ToUserdata(&luaObject));      // the exe took an effect for a unit, too, and saved a wrong number
    String string{};
    String string2{};
    String string3{};
    s32 characters{};
    s32 length2{};
    s32 characters2{};
    if (!toUserdata) {
        exe::NativeString_Assign(&string, s32(game::exe::var::rdata::rdata_CEB488));
        exe::LuaObject_SetLStringAtIndex(&luaObject2, self, exe::NativeString_Concat(exe::NativeString_Assign(&string3, kText_p), &string2, &string));
        characters = string2.characters.address;
        if (characters != 0) {
            const s32 value = string2.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(value);
            characters = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
        string3.destroy();
        characters2 = string.characters.address;
        if (characters2 == 0) {
            exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, characters));
            return;
        }
        length2 = string.length;
    }
    else {
        auto* assign = exe::NativeString_Assign(&string2, kText_p);
        exe::LuaObject_SetLStringAtIndex(&luaObject2, self, exe::NativeString_ConcatInt(assign, &string, toUserdata->field_174));
        characters = string.characters.address;
        if (characters != 0) {
            const s32 value2 = string.length + 1;
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(value2);
            characters = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, value2, 1);
        }
        characters2 = string2.characters.address;
        if (characters2 == 0) {
            exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, characters));
            return;
        }
        length2 = string2.length;
    }
    auto* singleton3 = exe::SizedStoragePool_GetSingleton(characters2);
    characters = exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters2, length2 + 1, 1);
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, characters));
}

// 6AEF70
void MissionSave_EncodeEntityRefByNumberKey(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(1);
    MissionSave* missionSave = pointer<MissionSave>(s32(floatOf(luaObject2.owned.length)));
    LuaObject luaObject{};
    exe::LuaObject_GetByIndex(&luaObject2, &luaObject, missionSave);
    auto* toUserdata = script::unitOnly(exe::LuaObject_ToUserdata(&luaObject));      // the exe took an effect for a unit, too, and saved a wrong number
    String string{};
    String string2{};
    String string3{};
    s32 length2{};
    s32 characters{};
    s32 characters2{};
    if (!toUserdata) {
        exe::NativeString_Assign(&string, s32(game::exe::var::rdata::rdata_CEB488));
        exe::LuaObject_SetLStringAtIndex(&luaObject2, missionSave, exe::NativeString_Concat(exe::NativeString_Assign(&string3, kText_p), &string2, &string));
        characters2 = string2.characters.address;
        if (characters2 != 0) {
            const s32 value = string2.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(value);
            characters2 = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, value, 1);
        }
        string3.destroy();
        characters = string.characters.address;
        if (characters == 0) {
            exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, characters2));
            return;
        }
        length2 = string.length;
    }
    else {
        auto* assign = exe::NativeString_Assign(&string2, kText_p);
        exe::LuaObject_SetLStringAtIndex(&luaObject2, missionSave, exe::NativeString_ConcatInt(assign, &string, toUserdata->field_174));
        characters2 = string.characters.address;
        if (characters2 != 0) {
            const s32 value2 = string.length + 1;
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(value2);
            characters2 = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, value2, 1);
        }
        characters = string2.characters.address;
        if (characters == 0) {
            exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, characters2));
            return;
        }
        length2 = string2.length;
    }
    auto* singleton3 = exe::SizedStoragePool_GetSingleton(characters);
    characters2 = exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters, length2 + 1, 1);
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, characters2));
}

// 6B0650
// to polish: 93 places without a name
void MissionSave_NameTablesByIntKey(MissionSave* self, MissionSave* missionSave, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(1);
    struct { String part; u8 rest[140]; } string_{};
    String& string = string_.part;
    exe::LuaObject_GetByIndex(&luaObject2, advance(&string, 92), missionSave);
    const bool isNil = exe::LuaObject_IsNil(exe::LuaObject_GetByName(advance(&string, 92), advance(&string, 128), kText_x));
    s32 destruct = exe::LuaObject_Destruct(advance(&string, 128), isNil);
    OnGameStack<LuaObject, 28> luaObject_;
    LuaObject& luaObject = *luaObject_.get();
    if (isNil) {
        const s32 value = part<u8>(luaObject2.owned.length, 0) != 0 ? s32(game::exe::var::strings::empty) : s32(game::exe::var::rdata::rdata_CF828C);
        exe::NativeString_Assign(advance(&string, 8), value);
        exe::NativeString_Assign(&string, s32(game::exe::var::rdata::rdata_CF100C));
        exe::NativeString_ConcatInt(exe::NativeString_Concat(exe::NativeString_Concat(self, advance(&string, 120), &string), advance(&string, 112), advance(&string, 8)), advance(&string, 16), missionSave);
        advance(&string, 112)->destroy();
        advance(&string, 120)->destroy();
        string.destroy();
        advance(&string, 8)->destroy();
        exe::LuaObject_SetString(advance(&string, 92), kText_x, advance(&string, 16));
        exe::LuaObject_Construct(advance(&string, 72));
        exe::LuaObject_Construct(advance(&string, 128));
        at<s32>(&string, 28) = 0;
        at<s32>(&string, 32) = 0;
        at<s32>(&string, 36) = 0;
        at<s32>(&string, 44) = 0;
        at<s32>(&string, 48) = 0;
        at<s32>(&string, 52) = 0;
        at<s32>(&string, 60) = 0;
        at<s32>(&string, 64) = 0;
        at<s32>(&string, 68) = 0;
        exe::LuaObject_IterateFirst(advance(&string, 92), advance(&string, 72), advance(&string, 128));
        while (!exe::LuaObject_IsUnbound(advance(&string, 72))) {
            if (exe::LuaObject_IsTable(advance(&string, 128))) {
                if (!exe::LuaObject_IsString(advance(&string, 72))) {
                    if (!exe::LuaObject_IsInteger(advance(&string, 72))) {
                        if (exe::LuaObject_IsNumber(advance(&string, 72))) {
                            at<float>(&string, 8) = exe::LuaObject_GetNumber(advance(&string, 72));
                            exe::function_45AFD0(advance(&string, 56), advance(&string, 8));
                        }
                    }
                    else {
                        at<s32>(&string, 8) = exe::LuaObject_GetInteger(advance(&string, 72));
                        exe::function_442190(advance(&string, 40), advance(&string, 8));
                    }
                }
                else {
                    exe::NativeString_Assign(&string, exe::LuaObject_GetString(advance(&string, 72)));
                    exe::STL_CheckedNativeStringVector_Append(advance(&string, 24), &string);
                    string.destroy();
                }
            }
            exe::LuaObject_IterateNext(advance(&string, 92), advance(&string, 72), advance(&string, 128));
        }
        u32 value2 = 0u;
        for (;;) {
            String* string2 = pointer<String>(at<s32>(&string, 28));
            if (!string2 || value2 >= u32(at<s32>(&string, 32) - s32(addressOf(string2)) >> 3)) break;
            auto* string3 = string2 + s32(value2);
            luaObject.owned.length = 0;
            luaObject.owned.characters.address = 0;
            luaObject.owned.assign(*string3);
            exe::LuaObject_CopyConstruct(&luaObject, advance(&string, 92));
            exe::MissionSave_NameTablesByStringKey_placed(advance(&string, 16), 1, &luaObject);
            ++value2;
        }
        u32 value3 = 0u;
        for (;;) {
            const s32 value4 = at<s32>(&string, 44);
            if (value4 == 0 || value3 >= u32(at<s32>(&string, 48) - value4 >> 2)) break;
            MissionSave* missionSave2 = pointer<MissionSave>(at<s32>(pointer<char>(value4), s32(value3) * 4));
            luaObject.owned.characters.address = 0;
            exe::LuaObject_CopyConstruct(&luaObject.kind, advance(&string, 92));
            exe::MissionSave_NameTablesByIntKey_placed(advance(&string, 16), missionSave2, &luaObject.kind);
            ++value3;
        }
        u32 value5 = 0u;
        bool leave = false;
        float* p{};
        for (;;) {
            p = pointer<float>(at<s32>(&string, 60));
            if (!p) {
                leave = true;
                break;
            }
            const u32 count = u32((at<s32>(&string, 64) - s32(addressOf(p))) >> 2);
            if (value5 >= count) break;
            checked::checkIterator(value5 < count);
            luaObject.owned.characters.address = bitsOf(p[s32(value5)]);
            exe::LuaObject_CopyConstruct(&luaObject.kind, advance(&string, 92));
            exe::MissionSave_NameTablesByNumberKey_placed(advance(&string, 16), 0, &luaObject.kind);
            ++value5;
        }
        if (!leave) exe::free(p);
        const s32 value6 = at<s32>(&string, 44);
        at<s32>(&string, 60) = 0;
        at<s32>(&string, 64) = 0;
        at<s32>(&string, 68) = 0;
        if (value6 != 0) exe::free(value6);
        String* string4 = pointer<String>(at<s32>(&string, 28));
        at<s32>(&string, 44) = 0;
        at<s32>(&string, 48) = 0;
        at<s32>(&string, 52) = 0;
        if (string4) {
            String* string5 = pointer<String>(at<s32>(&string, 32));
            if (string4 != string5) {
                do {
                    string4->destroy();
                    ++string4;
                } while (string4 != string5);
                string4 = pointer<String>(at<s32>(&string, 28));
            }
            exe::free(string4);
        }
        at<s32>(&string, 28) = 0;
        at<s32>(&string, 32) = 0;
        at<s32>(&string, 36) = 0;
        exe::LuaObject_Destruct(advance(&string, 72), exe::LuaObject_Destruct(advance(&string, 128), 0));
        destruct = at<s32>(&string, 20);
        if (destruct != 0) {
            const s32 value7 = at<s32>(&string, 16) + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(value7);
            destruct = exe::SizedStoragePool_ReturnBlock(singleton, singleton, destruct, value7, 1);
        }
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(advance(&string, 92), destruct));
}

// 6B1190
// to polish: 52 places without a name
void MissionSave_StripTableNames(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(1);
    struct { String part; u8 rest[80]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_x));
    exe::LuaObject_SetNil(&luaObject2, &string);
    string.destroy();
    exe::LuaObject_Construct(advance(&string, 48));
    exe::LuaObject_Construct(advance(&string, 68));
    at<s32>(&string, 20) = 0;
    at<s32>(&string, 24) = 0;
    at<s32>(&string, 28) = 0;
    at<s32>(&string, 36) = 0;
    at<s32>(&string, 40) = 0;
    at<s32>(&string, 44) = 0;
    exe::LuaObject_IterateFirst(&luaObject2, advance(&string, 48), advance(&string, 68));
    s32 isUnbound = exe::LuaObject_IsUnbound(advance(&string, 48));
    while (u8(isUnbound) == 0) {
        if (exe::LuaObject_IsTable(advance(&string, 68))) {
            if (!exe::LuaObject_IsString(advance(&string, 48))) {
                if (exe::LuaObject_IsNumber(advance(&string, 48))) {
                    string.length = bitsOf(exe::LuaObject_GetNumber(advance(&string, 48)));
                    exe::function_45AFD0(advance(&string, 32), &string);
                }
            }
            else {
                const s32 string2 = exe::LuaObject_GetString(advance(&string, 48));
                at<s32>(&string, 8) = 0;
                at<s32>(&string, 12) = 0;
                exe::NativeString_Resize(advance(&string, 8), s32(std::strlen(as<char>(pointer<void>(string2)))), 1);
                const s32 value = at<s32>(&string, 12);
                const s32 value2 = at<s32>(&string, 8);
                if (value != 0) std::memcpy(pointer<void>(value), pointer<void>(string2), u32(value2 + 1));
                exe::STL_CheckedNativeStringVector_Append(advance(&string, 16), advance(&string, 8));
                if (value != 0) {
                    auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, value, value2 + 1, 1);
                }
            }
        }
        exe::LuaObject_IterateNext(&luaObject2, advance(&string, 48), advance(&string, 68));
        isUnbound = exe::LuaObject_IsUnbound(advance(&string, 48));
    }
    u32 value3 = 0u;
    OnGameStack<LuaObject, 20> luaObject_;
    LuaObject& luaObject = *luaObject_.get();
    for (;;) {
        const s32 value4 = at<s32>(&string, 20);
        if (value4 == 0) break;
        isUnbound = at<s32>(&string, 24) - value4 >> 3;
        if (value3 >= u32(isUnbound)) break;
        exe::LuaObject_GetByNativeString(&luaObject2, &luaObject, value4 + s32(value3 * 8));
        isUnbound = exe::MissionSave_StripTableNames_placed(&luaObject);
        ++value3;
    }
    u32 value5 = 0u;
    bool leave = false;
    float* p{};
    for (;;) {
        p = pointer<float>(at<s32>(&string, 36));
        if (!p) {
            leave = true;
            break;
        }
        if (value5 >= u32(at<s32>(&string, 40) - s32(addressOf(p)) >> 2)) break;
        exe::LuaObject_GetByIndex(&luaObject2, &luaObject, s32(p[s32(value5)]));
        isUnbound = exe::MissionSave_StripTableNames_placed(&luaObject);
        ++value5;
    }
    if (!leave) isUnbound = exe::free(p);
    s32 value6 = at<s32>(&string, 20);
    at<s32>(&string, 36) = 0;
    at<s32>(&string, 40) = 0;
    at<s32>(&string, 44) = 0;
    if (value6 != 0) {
        const s32 value7 = at<s32>(&string, 24);
        if (value6 != value7) {
            do {
                as<String>(pointer<void>(value6))->destroy();
                value6 += 8;
            } while (value6 != value7);
            value6 = at<s32>(&string, 20);
        }
        isUnbound = exe::free(value6);
    }
    at<s32>(&string, 20) = 0;
    at<s32>(&string, 24) = 0;
    at<s32>(&string, 28) = 0;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(advance(&string, 48), exe::LuaObject_Destruct(advance(&string, 68), isUnbound)));
}

// 6B2D30
void MissionSave_EncodeFunctionRefByStringKey(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(1);
    String& string3 = argumentObject<String>(6);
    LuaObject luaObject{};
    exe::LuaObject_GetByNativeString(&luaObject2, &luaObject, &string3);
    float local{};
    local = floatOf(exe::Lua_ToPointerThunk(&luaObject));
    String string{};
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 3, 1);
    const s32 characters = string.characters.address;
    const s32 length2 = string.length;
    if (characters != 0) std::memcpy(pointer<void>(characters), pointer<void>(kText_f), u32(length2 + 1));
    String string2{};
    exe::LuaObject_SetStringField(&luaObject2, &string3, exe::NativeString_Concat(&string, &string2, exe::function_5FF5D0(exe::MissionLuaFunctionNames_Get(0) + 4, &local)));
    s32 characters2 = string2.characters.address;
    if (characters2 != 0) {
        const s32 value = string2.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(value);
        characters2 = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, value, 1);
    }
    if (characters != 0) {
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        characters2 = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, length2 + 1, 1);
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, characters2));
    string3.destroy();
}

// 6B2E90
void MissionSave_EncodeFunctionRefByIntKey(MissionSave* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(1);
    LuaObject luaObject{};
    exe::LuaObject_GetByIndex(&luaObject2, &luaObject, self);
    float local{};
    local = floatOf(exe::Lua_ToPointerThunk(&luaObject));
    String string{};
    string.construct(pointer<char>(kText_f));
    const s32 characters = string.characters.address;
    String string2{};
    exe::LuaObject_SetLStringAtIndex(&luaObject2, self, exe::NativeString_Concat(&string, &string2, exe::function_5FF5D0(exe::MissionLuaFunctionNames_Get(0) + 4, &local)));
    s32 characters2 = string2.characters.address;
    if (characters2 != 0) {
        const s32 value = string2.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(value);
        characters2 = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, value, 1);
    }
    if (characters != 0) {
        const s32 value2 = string.length + 1;
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        characters2 = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, value2, 1);
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, characters2));
}

// 6B2FC0
void MissionSave_EncodeFunctionRefByNumberKey(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(1);
    float local{};
    local = floatOf(arg6);
    MissionSave* missionSave = pointer<MissionSave>(s32(local));
    LuaObject luaObject{};
    exe::LuaObject_GetByIndex(&luaObject2, &luaObject, missionSave);
    local = floatOf(exe::Lua_ToPointerThunk(&luaObject));
    String string{};
    string.construct(pointer<char>(kText_f));
    const s32 characters = string.characters.address;
    String string2{};
    exe::LuaObject_SetLStringAtIndex(&luaObject2, missionSave, exe::NativeString_Concat(&string, &string2, exe::function_5FF5D0(exe::MissionLuaFunctionNames_Get(0) + 4, &local)));
    s32 characters2 = string2.characters.address;
    if (characters2 != 0) {
        const s32 value = string2.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(value);
        characters2 = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, value, 1);
    }
    if (characters != 0) {
        const s32 value2 = string.length + 1;
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        characters2 = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, value2, 1);
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, characters2));
}

// 6B4CB0
// to polish: 245 places without a name, block left with break, long
void MissionSave_EncodeTableByNumberKey(MissionSave* self, s32 extra, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(1);
    struct { String part; u8 rest[256]; } string_{};
    String& string = string_.part;
    s32 byIndex{};
    u32 value{};
    u32 value2{};
    MissionSave* missionSave{};
    do {
        at<u8>(&string, 16) = u8(extra);
        string.length = 0;
        missionSave = pointer<MissionSave>(s32(floatOf(luaObject2.owned.length)));
        byIndex = exe::LuaObject_GetByIndex(&luaObject2, advance(&string, 48), missionSave);
        if (part<u8>(luaObject2.owned.characters, 0) == 0) {
            auto* byName = exe::LuaObject_GetByName(advance(&string, 48), advance(&string, 236), kText_x);
            string.length = 1;
            byIndex = exe::LuaObject_IsNil(byName);
            if (u8(byIndex) == 0) {
                value2 = 1u;
                value = 0u;
                break;
            }
            value2 = 1u;
        }
        else {
            value2 = 0u;
        }
        value = 0x1000000u;
    } while (false);
    if (value2 & 1) exe::LuaObject_Destruct(advance(&string, 236), byIndex);
    OnGameStack<LuaObject, 32> luaObject_;
    LuaObject& luaObject = *luaObject_.get();
    s32 destruct{};
    if (value >> 24 == 0u) {
        exe::NativeString_Assign(advance(&string, 40), exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&string, 48), advance(&string, 236), kText_x)));
        exe::LuaObject_SetLStringAtIndex(&luaObject2, missionSave, exe::NativeString_Concat(exe::NativeString_Assign(advance(&string, 132), kText_t), advance(&string, 124), advance(&string, 40)));
        s32 returnBlock = at<s32>(&string, 128);
        if (returnBlock != 0) {
            const s32 value3 = at<s32>(&string, 124) + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(value3);
            returnBlock = exe::SizedStoragePool_ReturnBlock(singleton, singleton, returnBlock, value3, 1);
        }
        advance(&string, 132)->destroy();
        advance(&string, 40)->destroy();
        destruct = exe::LuaObject_Destruct(advance(&string, 236), returnBlock);
    }
    else {
        const s32 value4 = at<u8>(&string, 16) != 0 ? s32(game::exe::var::strings::empty) : s32(game::exe::var::rdata::rdata_CF828C);
        exe::NativeString_Assign(&string, value4);
        exe::NativeString_Assign(advance(&string, 8), s32(game::exe::var::rdata::rdata_CF100C));
        auto* concat = exe::NativeString_Concat(exe::NativeString_Concat(self, advance(&string, 124), advance(&string, 8)), advance(&string, 132), &string);
        at<float>(&luaObject, 28) = floatOf(luaObject2.owned.length);
        exe::NativeString_ConcatFloat(concat, advance(&string, 68), at<s32>(&luaObject, 28));
        advance(&string, 132)->destroy();
        advance(&string, 124)->destroy();
        advance(&string, 8)->destroy();
        string.destroy();
        exe::LuaObject_SetString(advance(&string, 48), kText_x, advance(&string, 68));
        exe::LuaObject_Construct(advance(&string, 20));
        exe::LuaObject_Construct(advance(&string, 236));
        at<s32>(&string, 96) = 0;
        at<s32>(&string, 100) = 0;
        at<s32>(&string, 104) = 0;
        at<s32>(&string, 80) = 0;
        at<s32>(&string, 84) = 0;
        at<s32>(&string, 88) = 0;
        at<s32>(&string, 112) = 0;
        at<s32>(&string, 116) = 0;
        at<s32>(&string, 120) = 0;
        at<s32>(&string, 176) = 0;
        at<s32>(&string, 180) = 0;
        at<s32>(&string, 184) = 0;
        at<s32>(&string, 160) = 0;
        at<s32>(&string, 164) = 0;
        at<s32>(&string, 168) = 0;
        at<s32>(&string, 144) = 0;
        at<s32>(&string, 148) = 0;
        at<s32>(&string, 152) = 0;
        at<s32>(&string, 192) = 0;
        at<s32>(&string, 196) = 0;
        at<s32>(&string, 200) = 0;
        at<s32>(&string, 208) = 0;
        at<s32>(&string, 212) = 0;
        at<s32>(&string, 216) = 0;
        at<s32>(&string, 224) = 0;
        at<s32>(&string, 228) = 0;
        at<s32>(&string, 232) = 0;
        exe::LuaObject_IterateFirst(advance(&string, 48), advance(&string, 20), advance(&string, 236));
        if (!exe::LuaObject_IsUnbound(advance(&string, 20))) {
            value2 = (value2 & 0xFFFFFF00u) | 0x19u;
            void* p{};
            char* singleton2{};
            s32 value5{};
            float number{};
            s32 value6{};
            do {
                bool leave = false;
                do {
                    if (!exe::LuaObject_IsTable(advance(&string, 236))) {
                        if (!exe::LuaObject_IsLightUserdata(advance(&string, 236))) {
                            if (!exe::LuaObject_IsFunction(advance(&string, 236))) {
                                leave = true;
                                break;
                            }
                            if (!exe::LuaObject_IsString(advance(&string, 20))) {
                                if (exe::LuaObject_IsInteger(advance(&string, 20))) {
                                    string.length = exe::LuaObject_GetInteger(advance(&string, 20));
                                    exe::function_442190(advance(&string, 140), &string);
                                    leave = true;
                                    break;
                                }
                                if (!exe::LuaObject_IsNumber(advance(&string, 20))) {
                                    leave = true;
                                    break;
                                }
                                number = exe::LuaObject_GetNumber(advance(&string, 20));
                                p = as<void>(advance(&string, 220));
                                break;
                            }
                            exe::NativeString_Assign(advance(&string, 40), exe::LuaObject_GetString(advance(&string, 20)));
                            exe::STL_CheckedNativeStringVector_Append(advance(&string, 108), advance(&string, 40));
                            value6 = at<s32>(&string, 44);
                            if (value6 == 0) {
                                leave = true;
                                break;
                            }
                            value5 = at<s32>(&string, 40);
                        }
                        else {
                            if (!exe::LuaObject_IsString(advance(&string, 20))) {
                                if (exe::LuaObject_IsInteger(advance(&string, 20))) {
                                    string.length = exe::LuaObject_GetInteger(advance(&string, 20));
                                    exe::function_442190(advance(&string, 156), &string);
                                    leave = true;
                                    break;
                                }
                                if (!exe::LuaObject_IsNumber(advance(&string, 20))) {
                                    leave = true;
                                    break;
                                }
                                number = exe::LuaObject_GetNumber(advance(&string, 20));
                                p = as<void>(advance(&string, 204));
                                break;
                            }
                            exe::NativeString_Assign(advance(&string, 256), exe::LuaObject_GetString(advance(&string, 20)));
                            exe::STL_CheckedNativeStringVector_Append(advance(&string, 76), advance(&string, 256));
                            value6 = at<s32>(&string, 260);
                            if (value6 == 0) {
                                leave = true;
                                break;
                            }
                            value5 = at<s32>(&string, 256);
                        }
                    }
                    else {
                        if (!exe::LuaObject_IsString(advance(&string, 20))) {
                            if (exe::LuaObject_IsInteger(advance(&string, 20))) {
                                string.length = exe::LuaObject_GetInteger(advance(&string, 20));
                                exe::function_442190(advance(&string, 172), &string);
                                leave = true;
                                break;
                            }
                            if (!exe::LuaObject_IsNumber(advance(&string, 20))) {
                                leave = true;
                                break;
                            }
                            number = exe::LuaObject_GetNumber(advance(&string, 20));
                            p = as<void>(advance(&string, 188));
                            break;
                        }
                        exe::NativeString_Assign(advance(&string, 8), exe::LuaObject_GetString(advance(&string, 20)));
                        exe::STL_CheckedNativeStringVector_Append(advance(&string, 92), advance(&string, 8));
                        value6 = at<s32>(&string, 12);
                        if (value6 == 0) {
                            leave = true;
                            break;
                        }
                        value5 = at<s32>(&string, 8);
                    }
                    singleton2 = exe::SizedStoragePool_GetSingleton(value6);
                    exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, value6, value5 + 1, 1);
                    leave = true;
                    break;
                } while (false);
                if (!leave) {
                    string.length = bitsOf(number);
                    exe::function_45AFD0(p, &string);
                }
                exe::LuaObject_IterateNext(advance(&string, 48), advance(&string, 20), advance(&string, 236));
            } while (!exe::LuaObject_IsUnbound(advance(&string, 20)));
        }
        u32 value7 = 0u;
        for (;;) {
            String* string2 = pointer<String>(at<s32>(&string, 96));
            if (!string2 || value7 >= u32(at<s32>(&string, 100) - s32(addressOf(string2)) >> 3)) break;
            at<s32>(&luaObject, 28) = 0;
            auto* string3 = string2 + s32(value7);
            value2 = (value2 & 0xFFFFFF00u) | 1;
            luaObject.owned.length = 0;
            luaObject.owned.characters.address = 0;
            luaObject.owned.assign(*string3);
            exe::LuaObject_CopyConstruct(&luaObject, advance(&string, 48));
            exe::MissionSave_EncodeTableByStringKey_placed(advance(&string, 68), u8(value2), &luaObject);
            ++value7;
        }
        u32 value8 = 0u;
        for (;;) {
            const s32 value9 = at<s32>(&string, 176);
            if (value9 == 0 || value8 >= u32(at<s32>(&string, 180) - value9 >> 2)) break;
            MissionSave* missionSave2 = pointer<MissionSave>(at<s32>(pointer<char>(value9), s32(value8) * 4));
            at<s32>(&luaObject, 28) = 0;
            luaObject.owned.characters.address = 0;
            exe::LuaObject_CopyConstruct(&luaObject.kind, advance(&string, 48));
            exe::MissionSave_EncodeTableByIntKey_placed(advance(&string, 68), missionSave2, &luaObject.kind);
            ++value8;
        }
        u32 value10 = 0u;
        for (;;) {
            float* p2 = pointer<float>(at<s32>(&string, 192));
            if (!p2) break;
            const u32 count = u32((at<s32>(&string, 196) - s32(addressOf(p2))) >> 2);
            if (value10 >= count) break;
            checked::checkIterator(value10 < count);
            value2 &= 0xFFFFFF00u;
            at<s32>(&luaObject, 28) = 0;
            luaObject.owned.characters.address = bitsOf(p2[s32(value10)]);
            exe::LuaObject_CopyConstruct(&luaObject.kind, advance(&string, 48));
            exe::MissionSave_EncodeTableByNumberKey_placed(advance(&string, 68), u8(value2), &luaObject.kind);
            ++value10;
        }
        const s32 value11 = (value2 & 0xFFFFFF00u) | 0x1Bu;
        u32 value12 = 0u;
        for (;;) {
            String* string4 = pointer<String>(at<s32>(&string, 80));
            if (!string4 || value12 >= u32(at<s32>(&string, 84) - s32(addressOf(string4)) >> 3)) break;
            auto* string5 = string4 + s32(value12);
            luaObject.owned.characters.address = 0;
            at<s32>(&luaObject, 28) = 0;
            as<String>(&luaObject.owned.characters)->assign(*string5);
            exe::LuaObject_CopyConstruct(&luaObject.kind, advance(&string, 48));
            exe::MissionSave_EncodeEntityRefByStringKey_placed(value11, &luaObject.kind);
            ++value12;
        }
        u32 value13 = 0u;
        for (;;) {
            Ref<MissionSave>* p3 = pointer<Ref<MissionSave>>(at<s32>(&string, 160));
            if (!p3 || value13 >= u32(at<s32>(&string, 164) - s32(addressOf(p3)) >> 2)) break;
            auto* p32 = p3[s32(value13)].get();
            exe::LuaObject_CopyConstruct(&luaObject.accuracy20percentRange, advance(&string, 48));
            exe::MissionSave_EncodeEntityRefByIntKey_placed(p32, value11, &luaObject.accuracy20percentRange);
            ++value13;
        }
        u32 value14 = 0u;
        for (;;) {
            float* p4 = pointer<float>(at<s32>(&string, 208));
            if (!p4 || value14 >= u32(at<s32>(&string, 212) - s32(addressOf(p4)) >> 2)) break;
            at<float>(&luaObject, 28) = p4[s32(value14)];
            exe::LuaObject_CopyConstruct(&luaObject.index, advance(&string, 48));
            exe::MissionSave_EncodeEntityRefByNumberKey_placed(value11, &luaObject.index);
            ++value14;
        }
        u32 value15 = 0u;
        for (;;) {
            String* string6 = pointer<String>(at<s32>(&string, 112));
            if (!string6 || value15 >= u32(at<s32>(&string, 116) - s32(addressOf(string6)) >> 3)) break;
            auto* string7 = string6 + s32(value15);
            luaObject.owned.characters.address = 0;
            at<s32>(&luaObject, 28) = 0;
            as<String>(&luaObject.owned.characters)->assign(*string7);
            exe::LuaObject_CopyConstruct(&luaObject.kind, advance(&string, 48));
            exe::MissionSave_EncodeFunctionRefByStringKey_placed(&luaObject.kind);
            ++value15;
        }
        u32 value16 = 0u;
        for (;;) {
            Ref<MissionSave>* p5 = pointer<Ref<MissionSave>>(at<s32>(&string, 144));
            if (!p5 || value16 >= u32(at<s32>(&string, 148) - s32(addressOf(p5)) >> 2)) break;
            auto* p52 = p5[s32(value16)].get();
            exe::LuaObject_CopyConstruct(&luaObject.accuracy20percentRange, advance(&string, 48));
            exe::MissionSave_EncodeFunctionRefByIntKey_placed(p52, &luaObject.accuracy20percentRange);
            ++value16;
        }
        u32 value17 = 0u;
        for (;;) {
            float* p6 = pointer<float>(at<s32>(&string, 224));
            if (!p6) break;
            if (value17 >= u32(at<s32>(&string, 228) - s32(addressOf(p6)) >> 2)) {
                exe::free(p6);
                break;
            }
            at<float>(&luaObject, 28) = p6[s32(value17)];
            exe::LuaObject_CopyConstruct(&luaObject.index, advance(&string, 48));
            exe::MissionSave_EncodeFunctionRefByNumberKey_placed(&luaObject.index);
            ++value17;
        }
        float* p7 = pointer<float>(at<s32>(&string, 208));
        at<s32>(&string, 224) = 0;
        at<s32>(&string, 228) = 0;
        at<s32>(&string, 232) = 0;
        if (p7) exe::free(p7);
        float* p8 = pointer<float>(at<s32>(&string, 192));
        at<s32>(&string, 208) = 0;
        at<s32>(&string, 212) = 0;
        at<s32>(&string, 216) = 0;
        if (p8) exe::free(p8);
        Ref<MissionSave>* p9 = pointer<Ref<MissionSave>>(at<s32>(&string, 144));
        at<s32>(&string, 192) = 0;
        at<s32>(&string, 196) = 0;
        at<s32>(&string, 200) = 0;
        if (p9) exe::free(p9);
        Ref<MissionSave>* p10 = pointer<Ref<MissionSave>>(at<s32>(&string, 160));
        at<s32>(&string, 144) = 0;
        at<s32>(&string, 148) = 0;
        at<s32>(&string, 152) = 0;
        if (p10) exe::free(p10);
        s32 free = at<s32>(&string, 176);
        at<s32>(&string, 160) = 0;
        at<s32>(&string, 164) = 0;
        at<s32>(&string, 168) = 0;
        if (free != 0) free = exe::free(free);
        String* string8 = pointer<String>(at<s32>(&string, 112));
        at<s32>(&string, 176) = 0;
        at<s32>(&string, 180) = 0;
        at<s32>(&string, 184) = 0;
        if (string8) {
            String* string9 = pointer<String>(at<s32>(&string, 116));
            if (string8 != string9) {
                do {
                    string8->destroy();
                    ++string8;
                } while (string8 != string9);
                string8 = pointer<String>(at<s32>(&string, 112));
            }
            free = exe::free(string8);
        }
        String* string10 = pointer<String>(at<s32>(&string, 80));
        at<s32>(&string, 112) = 0;
        at<s32>(&string, 116) = 0;
        at<s32>(&string, 120) = 0;
        if (string10) {
            String* string11 = pointer<String>(at<s32>(&string, 84));
            if (string10 != string11) {
                do {
                    string10->destroy();
                    ++string10;
                } while (string10 != string11);
                string10 = pointer<String>(at<s32>(&string, 80));
            }
            free = exe::free(string10);
        }
        String* string12 = pointer<String>(at<s32>(&string, 96));
        at<s32>(&string, 80) = 0;
        at<s32>(&string, 84) = 0;
        at<s32>(&string, 88) = 0;
        if (string12) {
            String* string13 = pointer<String>(at<s32>(&string, 100));
            if (string12 != string13) {
                do {
                    string12->destroy();
                    ++string12;
                } while (string12 != string13);
                string12 = pointer<String>(at<s32>(&string, 96));
            }
            free = exe::free(string12);
        }
        at<s32>(&string, 96) = 0;
        at<s32>(&string, 100) = 0;
        at<s32>(&string, 104) = 0;
        exe::LuaObject_Destruct(advance(&string, 20), exe::LuaObject_Destruct(advance(&string, 236), free));
        destruct = at<s32>(&string, 72);
        if (destruct != 0) {
            const s32 value18 = at<s32>(&string, 68) + 1;
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(value18);
            destruct = exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, destruct, value18, 1);
        }
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(advance(&string, 48), destruct));
}

// 6E4A60
s32 MBombPlatform_Serialize(MMultipleBombPlatform* self, Object_6* object) {
    exe::Gun_DebugDumpFields(self, object);
    callVirtual(object, 1, {0, kText_bombPlatform});
    callVirtual(object, 3, {0, kText_ammo, 1, self->field_484});
    callVirtual(object, 3, {0, kText_orgAmmo, 1, self->field_488});
    callVirtual(object, 3, {0, kText_toRepeatTime, 2, self->field_494});
    callVirtual(object, 3, {0, kText_dropBombs, 3, self->field_498});
    return callVirtual<s32>(object, 2);
}

// 6E63A0
void SkillLevel_Write(SkillLevel* self, Object_8* object) {
    callVirtual(object, 3, {0, kText_skilllevel, 1, self->field_4});
}

// 700870
s32 DummyTargetVehicle_Serialize(DummyTargetVehicle* self, Object_10* archiveWriter) {
    exe::VehicleUnit_LoadArchiveCommon(self, archiveWriter);
    callVirtual(archiveWriter, 1, {0, kText_dummyTargetVehicle});
    Object_12 local{};
    local.field_0 = 2;
    TaggedValue taggedValue{};
    taggedValue.tag = 2;
    local.field_4 = 1.0f;
    taggedValue.value = self->field_730;
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) {
        callVirtual(archiveWriter, 3, {0, kText_openState, taggedValue.tag, taggedValue.value});
    }
    callVirtual(archiveWriter, 3, {0, kText_velocity, 5, &self->field_734});
    return callVirtual<s32>(archiveWriter, 2);
}

// 703380
s32 MessageRef_WriteArchive(VoiceLine* self, Object_14* object) {
    auto* keyByValue = exe::MessageRefMap_FindKeyByValue(g_E188A8->messageRefMap_21DC, self->speaker);
    Object_15 local{};
    local.field_0 = 0;
    s32 value_4 = keyByValue->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_E19AC3;
    local.field_4 = value_4;
    callVirtual(object, 3, {0, kText_msg, local.field_0, local.field_4});
    return callVirtual<s32>(object, 3, {0, kText_whoSaysThat, 1, self->field_8});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionSave_EncodeEntityRefByIntKey), "auto_save", "MissionSave_EncodeEntityRefByIntKey", GAME_MEMBER(MissionSave_EncodeEntityRefByIntKey)},
    {EXE_ROW(fn::script::BSP_MissionSave_EncodeEntityRefByNumberKey), "auto_save", "MissionSave_EncodeEntityRefByNumberKey", GAME_STDCALL(MissionSave_EncodeEntityRefByNumberKey)},
    {EXE_ROW(fn::script::BSP_MissionSave_NameTablesByIntKey), "auto_save", "MissionSave_NameTablesByIntKey", GAME_REGISTERS(MissionSave_NameTablesByIntKey)},
    {EXE_ROW(fn::script::BSP_MissionSave_StripTableNames), "auto_save", "MissionSave_StripTableNames", GAME_STDCALL(MissionSave_StripTableNames)},
    {EXE_ROW(fn::script::BSP_MissionSave_EncodeFunctionRefByStringKey), "auto_save", "MissionSave_EncodeFunctionRefByStringKey", GAME_STDCALL(MissionSave_EncodeFunctionRefByStringKey)},
    {EXE_ROW(fn::script::BSP_MissionSave_EncodeFunctionRefByIntKey), "auto_save", "MissionSave_EncodeFunctionRefByIntKey", GAME_MEMBER(MissionSave_EncodeFunctionRefByIntKey)},
    {EXE_ROW(fn::script::BSP_MissionSave_EncodeFunctionRefByNumberKey), "auto_save", "MissionSave_EncodeFunctionRefByNumberKey", GAME_STDCALL(MissionSave_EncodeFunctionRefByNumberKey)},
    {EXE_ROW(fn::script::BSP_MissionSave_EncodeTableByNumberKey), "auto_save", "MissionSave_EncodeTableByNumberKey", GAME_REGISTERS(MissionSave_EncodeTableByNumberKey)},
    {EXE_ROW(fn::save::MBombPlatform_Serialize), "auto_save", "MBombPlatform_Serialize", GAME_MEMBER(MBombPlatform_Serialize)},
    {EXE_ROW(fn::save::SkillLevel_Write), "auto_save", "SkillLevel_Write", GAME_MEMBER(SkillLevel_Write)},
    {EXE_ROW(fn::save::DummyTargetVehicle_Serialize), "auto_save", "DummyTargetVehicle_Serialize", GAME_MEMBER(DummyTargetVehicle_Serialize)},
    {EXE_ROW(fn::save::MessageRef_WriteArchive), "auto_save", "MessageRef_WriteArchive", GAME_MEMBER(MessageRef_WriteArchive)},
};
const bool installed = install(rows);
}  // namespace
}
