// xscript8cc850e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8cc850e_calls.h"

namespace game::xscript8cc850e {
namespace {
// 8CC850
// to polish: 2 places without a name
char* LuaBinding_Loading_Start(LuaBinding* self) {
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = addressOf(self);
    string.construct(pointer<char>(kText_luaMW_Loading_Start_failed));
    string.destroy();
    if (!(g_F88888 & 1)) {
        global<u32>(game::exe::var::data::data_F88888) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F88884 = 0;
        if (characters) {
            char* p = pointer<char>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
        }
    }
    struct { Object_6 part; u8 rest[1220]; } local2_{};
    Object_6& local2 = local2_.part;
    exe::LuaStateOwner_ConstructBorrowed(&local2.field_40, at<s32>(&string, 8));
    LuaObject luaObject{};
    exe::LuaObject_OpenCallFrame(&local2.field_40, &luaObject);
    if (g_E188A8->running <= 0) {
        exe::WarningManager_ClearWaitingQueue(g_F8A0C4);
        exe::Game_SetCinematicMode(g_E188A8, 1, 0, 1);
        Object_3 local{};
        exe::Interface_GetSoundListener(g_E198C4, &local2, &local);
        auto* singleton2 = exe::EffectManager_GetSingleton(0);
        exe::EffectManager_Update(singleton2, 0, g_E188A8->players[76]);
        callVirtual(g_F8BBD8.get(), 1, {&local2, local.field_0, local.field_4, local.field_8});
        exe::PleaseWaitScreen_ShowWithWorker(g_E19698, 1);
    }
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&local2.field_40);
    return resultCount;
}

// 8CD440
// to polish: 36 places without a name, block left with break, long
char* LuaObjectives_Add(LuaObjectives* self) {
    LuaObjectVector luaObjectVector{};
    luaObjectVector.field_10.construct(pointer<char>(kText_luaMW_Objectives_Add_failed));
    luaObjectVector.field_10.destroy();
    if (!(g_F88898 & 1)) {
        global<u32>(game::exe::var::data::data_F88898) |= 1;
        exe::NativeString_Assign(&luaObjectVector.field_10, kText_luakod);
        auto* characters = luaObjectVector.field_10.characters.get();
        g_F88894 = 0;
        if (characters) {
            char* p = pointer<char>(luaObjectVector.field_10.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
        }
    }
    struct { String part; u8 rest[1316]; } string3_{};
    String& string3 = string3_.part;
    exe::LuaStateOwner_ConstructBorrowed(advance(&string3, 96), self);
    exe::LuaObject_OpenCallFrame(advance(&string3, 96), &luaObjectVector.field_18);
    LuaObject luaObject{};
    const bool isInteger = exe::LuaObject_IsInteger(exe::LuaObject_ArgumentAt(&luaObjectVector.field_18, &luaObject, 0));
    exe::LuaObject_Destruct(&luaObject, isInteger);
    char* p2{};
    if (!isInteger) {
        p2 = nullptr;
    }
    else {
        s32 value = 6348;
        u32 value2 = 0u;
        p2 = nullptr;
        do {
            auto* argumentAt = exe::LuaObject_ArgumentAt(&luaObjectVector.field_18, &luaObject, 0);
            char* p3 = pointer<char>(at<s32>(pointer<u8>(at<s32>(g_E188A8, value)), 40));
            auto* integer = exe::LuaObject_GetInteger(argumentAt);
            exe::LuaObject_Destruct(&luaObject, integer);
            if (p3 == integer) p2 = pointer<char>(u16(addressOf(p2) | u16(1u << s32(value2 & 0x1Fu))));
            value += 4;
            ++value2;
        } while (value < 6380);
    }
    const bool isInteger2 = exe::LuaObject_IsInteger(exe::LuaObject_ArgumentAt(&luaObjectVector.field_18, &luaObject, 1));
    exe::LuaObject_Destruct(&luaObject, isInteger2);
    if (isInteger2) {
        p2 = pointer<char>(u16(1u << s32(addressOf(exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObjectVector.field_18, &luaObject, 1))) & 0x1Fu)));
        exe::LuaObject_Destruct(&luaObject, p2);
    }
    const s32 string4 = exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObjectVector.field_18, advance(&string3, 56), 2));
    String string2{};
    string2.construct(pointer<char>(string4));
    auto* characters2 = string2.characters.get();
    exe::LuaObject_Destruct(advance(&string3, 56), characters2);
    const s32 string5 = exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObjectVector.field_18, advance(&string3, 76), 3));
    string3.construct(pointer<char>(string5));
    auto* characters3 = string3.characters.get();
    exe::LuaObject_Destruct(advance(&string3, 76), characters3);
    const s32 string6 = exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObjectVector.field_18, &luaObject, 4));
    String string{};
    string.construct(pointer<char>(string6));
    char* dword0C{};
    u32 value3{};
    u32 value4{};
    do {
        auto* fromName = exe::ObjectiveKind_FromName(string.length, string.characters);
        at<s32>(&string3, 8) = addressOf(fromName);
        exe::LuaObject_Destruct(&luaObject, fromName);
        at<u8>(&string3, 12) = 0;
        dword0C = exe::NativeTaggedB6_ReadDword0C(&luaObjectVector.field_18);
        if (s32(addressOf(dword0C)) <= 5) {
            value4 = 0u;
        }
        else {
            dword0C = pointer<char>(exe::LuaObject_IsBoolean(exe::LuaObject_ArgumentAt(&luaObjectVector.field_18, &luaObject, 5)));
            if (u8(addressOf(dword0C)) != 0) {
                value4 = 1u;
                value3 = 0x1000000u;
                break;
            }
            value4 = 1u;
        }
        value3 = 0u;
    } while (false);
    if (value4 & 1) {
        value4 &= 0xFEu;
        exe::LuaObject_Destruct(&luaObject, dword0C);
    }
    s32 i{};
    if (value3 >> 24 == 0u) {
        i = 5;
    }
    else {
        const bool boolean = exe::LuaObject_GetBoolean(exe::LuaObject_ArgumentAt(&luaObjectVector.field_18, &luaObject, 5));
        at<u8>(&string3, 12) = boolean;
        exe::LuaObject_Destruct(&luaObject, boolean);
        i = 6;
    }
    luaObjectVector.luaObject_4.address = 0;
    luaObjectVector.luaObject_8.address = 0;
    luaObjectVector.field_C = 0;
    LuaObject* argumentAt2{};
    char* isEntityHandle{};
    LuaObject* argumentAt3{};
    bool isUnbound{};
    for (; i < s32(addressOf(exe::NativeTaggedB6_ReadDword0C(&luaObjectVector.field_18))); ++i) {
        do {
            argumentAt2 = exe::LuaObject_ArgumentAt(&luaObjectVector.field_18, advance(&string3, 36), i);
            value4 = u8(value4 | 2);
            isEntityHandle = pointer<char>(exe::LuaValue_IsEntityHandle(argumentAt2));
            if (u8(addressOf(isEntityHandle)) == 0) {
                argumentAt3 = exe::LuaObject_ArgumentAt(&luaObjectVector.field_18, &luaObject, i);
                value4 = u8(value4 | 4);
                isEntityHandle = pointer<char>(exe::LuaObject_IsVector3Table(argumentAt3));
                value3 &= 0xFFFFFFu;
                if (u8(addressOf(isEntityHandle)) == 0) break;
            }
            value3 = (value3 & 0xFFFFFFu) | 0x1000000u;
        } while (false);
        if (value4 & 4) {
            value4 &= 0xFBu;
            isEntityHandle = exe::LuaObject_Destruct(&luaObject, isEntityHandle);
        }
        if (value4 & 2) {
            value4 &= 0xFDu;
            exe::LuaObject_Destruct(advance(&string3, 36), isEntityHandle);
        }
        if (value3 >> 24 == 0u) {
            exe::LuaObject_Construct(advance(&string3, 16));
            exe::LuaObject_Construct(advance(&string3, 36));
            exe::LuaObject_Destruct(&luaObject, exe::LuaObject_IterateFirst(exe::LuaObject_ArgumentAt(&luaObjectVector.field_18, &luaObject, i), advance(&string3, 16), advance(&string3, 36)));
            exe::LuaObject_ArgumentAt(&luaObjectVector.field_18, &luaObject, i);
            const bool isUnbound2 = exe::LuaObject_IsUnbound(advance(&string3, 16));
            auto* destruct = exe::LuaObject_Destruct(&luaObject, isUnbound2);
            if (!isUnbound2) {
                do {
                    exe::LuaObjectVector_PushBack(&luaObjectVector, advance(&string3, 36));
                    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_IterateNext(exe::LuaObject_ArgumentAt(&luaObjectVector.field_18, &luaObject, i), advance(&string3, 16), advance(&string3, 36)));
                    exe::LuaObject_ArgumentAt(&luaObjectVector.field_18, &luaObject, i);
                    isUnbound = exe::LuaObject_IsUnbound(advance(&string3, 16));
                    destruct = exe::LuaObject_Destruct(&luaObject, isUnbound);
                } while (!isUnbound);
            }
            exe::LuaObject_Destruct(advance(&string3, 16), exe::LuaObject_Destruct(advance(&string3, 36), destruct));
        }
        else {
            exe::LuaObject_Destruct(&luaObject, exe::LuaObjectVector_PushBack(&luaObjectVector, exe::LuaObject_ArgumentAt(&luaObjectVector.field_18, &luaObject, i)));
        }
    }
    const u32 value5 = u16(addressOf(p2));
    u32 value6 = 0u;
    s32 value7 = 8612;
    LuaObject* luaObject_4{};
    u32 value8{};
    bool isEntityHandle2{};
    u32 value9{};
    LuaObject* luaObject_42{};
    char* toUserdata{};
    u32 value10{};
    do {
        if (value5 & (1u << s32(value6 & 0x1Fu))) {
            exe::ObjectiveSet_Add(at<s32>(g_E188A8, value7), &string2, &string3, at<s32>(&string3, 8), at<s32>(&string3, 12));
            u32 value11 = 0u;
            s32 value12 = 0;
            for (;;) {
                luaObject_4 = luaObjectVector.luaObject_4.get();
                if (!luaObject_4) break;
                value8 = s32(luaObjectVector.luaObject_8.address - addressOf(luaObject_4)) / 20;
                if (value11 >= value8) break;
                isEntityHandle2 = exe::LuaValue_IsEntityHandle(&luaObject_4->words[value12]);
                luaObject_42 = luaObjectVector.luaObject_4.get();
                if (!isEntityHandle2) {
                    do {
                        if (luaObject_42) {
                            value10 = s32(luaObjectVector.luaObject_8.address - addressOf(luaObject_42)) / 20;
                            if (value11 < value10) break;
                        }
                        luaObject_42 = luaObjectVector.luaObject_4.get();
                    } while (false);
                    exe::LuaObject_ReadVector3(advance(&string3, 16), &luaObject_42->words[value12]);
                    exe::ObjectiveSet_AddPositionToNamedObjective(at<s32>(g_E188A8, value7), &string2, at<s32>(&string3, 16), at<s32>(&string3, 20), at<s32>(&string3, 24));
                    ++value11;
                    value12 += 20;
                }
                else {
                    do {
                        if (luaObject_42) {
                            value9 = s32(luaObjectVector.luaObject_8.address - addressOf(luaObject_42)) / 20;
                            if (value11 < value9) break;
                        }
                        luaObject_42 = luaObjectVector.luaObject_4.get();
                    } while (false);
                    toUserdata = exe::LuaObject_ToUserdata(exe::LuaObject_GetByName(&luaObject_42->words[value12], &luaObject, kText_Ptr));
                    exe::LuaObject_Destruct(&luaObject, toUserdata);
                    exe::ObjectiveSet_AddUnitExpandingGroups(at<s32>(g_E188A8, value7), &string2, toUserdata);
                    ++value11;
                    value12 += 20;
                }
            }
        }
        ++value6;
        value7 += 4;
    } while (value7 < 8644);
    auto* resultCount = exe::LuaObject_ResultCount(&luaObjectVector.field_18);
    auto* luaObject_43 = luaObjectVector.luaObject_4.get();
    char* free{};
    if (!luaObject_43) {
        free = resultCount;
    }
    else {
        auto* luaObject_8 = luaObjectVector.luaObject_8.get();
        if (luaObject_43 != luaObject_8) {
            auto* destruct2 = resultCount;
            do {
                destruct2 = exe::LuaObject_Destruct(luaObject_43, destruct2);
                luaObject_43 = advance(luaObject_43, 20);
            } while (luaObject_43 != luaObject_8);
            luaObject_43 = luaObjectVector.luaObject_4.get();
        }
        free = exe::free(luaObject_43);
    }
    auto* characters4 = string3.characters.get();
    luaObjectVector.luaObject_4.address = 0;
    luaObjectVector.luaObject_8.address = 0;
    luaObjectVector.field_C = 0;
    if (characters4) {
        char* p4 = pointer<char>(string3.length + 1);
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters4);
        free = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters4, p4, 1);
    }
    string2.destroy();
    exe::LuaObject_Destruct(&luaObjectVector.field_18, free);
    exe::LuaStateOwner_Close(advance(&string3, 96));
    return resultCount;
}

// 8CDD60
// to polish: 30 places without a name, block left with break, long
char* LuaObjectives_AddUnit(LuaObjectives* self) {
    LuaObjectVector luaObjectVector{};
    luaObjectVector.field_10.construct(pointer<char>(kText_luaMW_Objectives_AddUnit_failed));
    luaObjectVector.field_10.destroy();
    if (!(g_F888A0 & 1)) {
        global<u32>(game::exe::var::data::data_F888A0) |= 1;
        exe::NativeString_Assign(&luaObjectVector.field_10, kText_luakod);
        auto* characters = luaObjectVector.field_10.characters.get();
        g_F8889C = 0;
        if (characters) {
            char* p = pointer<char>(luaObjectVector.field_10.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1224]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObjectVector.field_34);
    const bool isInteger = exe::LuaObject_IsInteger(exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, advance(&luaObjectVector.field_18, 8), 0));
    exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), isInteger);
    char* p2{};
    if (!isInteger) {
        p2 = nullptr;
    }
    else {
        s32 value = 6348;
        u32 value2 = 0u;
        p2 = nullptr;
        do {
            auto* argumentAt = exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, advance(&luaObjectVector.field_18, 8), 0);
            char* p3 = pointer<char>(at<s32>(pointer<u8>(at<s32>(g_E188A8, value)), 40));
            auto* integer = exe::LuaObject_GetInteger(argumentAt);
            exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), integer);
            if (p3 == integer) p2 = pointer<char>(u16(addressOf(p2) | u16(1u << s32(value2 & 0x1Fu))));
            value += 4;
            ++value2;
        } while (value < 6380);
    }
    LuaObject luaObject2{};
    char* isInteger2{};
    u32 value3{};
    u32 value4{};
    do {
        isInteger2 = pointer<char>(exe::LuaObject_IsInteger(exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, &luaObject2, 1)));
        if (u8(addressOf(isInteger2)) == 0) {
            value4 = 1u;
        }
        else {
            auto* integer2 = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, advance(&luaObjectVector.field_18, 8), 1));
            isInteger2 = g_E188A8->players[s32(addressOf(integer2))].get();
            if (isInteger2[8] != 0 && isInteger2[9] == 0) {
                value4 = 3u;
                value3 = 0x1000000u;
                break;
            }
            value4 = 3u;
        }
        value3 = 0u;
    } while (false);
    if (value4 & 2) {
        value4 &= 0xFDu;
        isInteger2 = exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), isInteger2);
    }
    if (value4 & 1) {
        value4 &= 0xFEu;
        exe::LuaObject_Destruct(&luaObject2, isInteger2);
    }
    if (value3 >> 24 != 0u) {
        p2 = pointer<char>(u16(1u << s32(addressOf(exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, advance(&luaObjectVector.field_18, 8), 1))) & 0x1Fu)));
        exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), p2);
    }
    LuaObject luaObject3{};
    const s32 string = exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, &luaObject3, 2));
    as<String>(&luaObjectVector.field_18)->construct(pointer<char>(string));
    char* p4 = pointer<char>(part<s32>(luaObjectVector.field_18.words, 4));
    exe::LuaObject_Destruct(&luaObject3, p4);
    luaObjectVector.luaObject_4.address = 0;
    luaObjectVector.luaObject_8.address = 0;
    luaObjectVector.field_C = 0;
    LuaObject luaObject{};
    bool isUnbound{};
    LuaObject* argumentAt2{};
    char* isEntityHandle{};
    LuaObject* argumentAt3{};
    for (s32 i = 3; i < s32(addressOf(exe::NativeTaggedB6_ReadDword0C(&luaObjectVector.field_34))); ++i) {
        do {
            argumentAt3 = exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, &luaObject2, i);
            value4 = u8(value4 | 4);
            isEntityHandle = pointer<char>(exe::LuaValue_IsEntityHandle(argumentAt3));
            if (u8(addressOf(isEntityHandle)) == 0) {
                argumentAt2 = exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, advance(&luaObjectVector.field_18, 8), i);
                value4 = u8(value4 | 8);
                isEntityHandle = pointer<char>(exe::LuaObject_IsVector3Table(argumentAt2));
                value3 &= 0xFFFFFFu;
                if (u8(addressOf(isEntityHandle)) == 0) break;
            }
            value3 = (value3 & 0xFFFFFFu) | 0x1000000u;
        } while (false);
        if (value4 & 8) {
            value4 &= 0xF7u;
            isEntityHandle = exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), isEntityHandle);
        }
        if (value4 & 4) {
            value4 &= 0xFBu;
            exe::LuaObject_Destruct(&luaObject2, isEntityHandle);
        }
        if (value3 >> 24 == 0u) {
            exe::LuaObject_Construct(&luaObject);
            exe::LuaObject_Construct(&luaObject2);
            exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), exe::LuaObject_IterateFirst(exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, advance(&luaObjectVector.field_18, 8), i), &luaObject, &luaObject2));
            exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, advance(&luaObjectVector.field_18, 8), i);
            const bool isUnbound2 = exe::LuaObject_IsUnbound(&luaObject);
            auto* destruct = exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), isUnbound2);
            if (!isUnbound2) {
                do {
                    exe::LuaObjectVector_PushBack(&luaObjectVector, &luaObject2);
                    exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), exe::LuaObject_IterateNext(exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, advance(&luaObjectVector.field_18, 8), i), &luaObject, &luaObject2));
                    exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, advance(&luaObjectVector.field_18, 8), i);
                    isUnbound = exe::LuaObject_IsUnbound(&luaObject);
                    destruct = exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), isUnbound);
                } while (!isUnbound);
            }
            exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, destruct));
        }
        else {
            exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), exe::LuaObjectVector_PushBack(&luaObjectVector, exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, advance(&luaObjectVector.field_18, 8), i)));
        }
    }
    const u32 value5 = u16(addressOf(p2));
    auto* luaObject_4 = luaObjectVector.luaObject_4.get();
    u32 value6 = 0u;
    s32 value7 = 8612;
    u32 value8{};
    bool isEntityHandle2{};
    LuaObject* luaObject_42{};
    char* toUserdata{};
    u32 value9{};
    u32 value10{};
    do {
        if (value5 & (1u << s32(value6 & 0x1Fu))) {
            u32 value11 = 0u;
            s32 value12 = 0;
            while (luaObject_4) {
                value10 = s32(luaObjectVector.luaObject_8.address - addressOf(luaObject_4)) / 20;
                if (value11 >= value10) break;
                isEntityHandle2 = exe::LuaValue_IsEntityHandle(&luaObject_4->words[value12]);
                luaObject_42 = luaObjectVector.luaObject_4.get();
                if (!isEntityHandle2) {
                    do {
                        if (luaObject_42) {
                            value9 = s32(luaObjectVector.luaObject_8.address - addressOf(luaObject_42)) / 20;
                            if (value11 < value9) break;
                        }
                        luaObject_42 = luaObjectVector.luaObject_4.get();
                    } while (false);
                    exe::LuaObject_ReadVector3(&luaObject, &luaObject_42->words[value12]);
                    exe::ObjectiveSet_AddPositionToNamedObjective(at<s32>(g_E188A8, value7), &luaObjectVector.field_18, part<s32>(luaObject.words, 0), part<s32>(luaObject.words, 4), part<s32>(luaObject.words, 8));
                    luaObject_4 = luaObjectVector.luaObject_4.get();
                    ++value11;
                    value12 += 20;
                }
                else {
                    do {
                        if (luaObject_42) {
                            value8 = s32(luaObjectVector.luaObject_8.address - addressOf(luaObject_42)) / 20;
                            if (value11 < value8) break;
                        }
                        luaObject_42 = luaObjectVector.luaObject_4.get();
                    } while (false);
                    toUserdata = exe::LuaObject_ToUserdata(exe::LuaObject_GetByName(&luaObject_42->words[value12], advance(&luaObjectVector.field_18, 8), kText_Ptr));
                    exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), toUserdata);
                    exe::ObjectiveSet_AddUnitExpandingGroups(at<s32>(g_E188A8, value7), &luaObjectVector.field_18, toUserdata);
                    luaObject_4 = luaObjectVector.luaObject_4.get();
                    ++value11;
                    value12 += 20;
                }
            }
        }
        ++value6;
        value7 += 4;
    } while (value7 < 8644);
    auto* resultCount = exe::LuaObject_ResultCount(&luaObjectVector.field_34);
    auto* luaObject_43 = luaObjectVector.luaObject_4.get();
    char* free{};
    if (!luaObject_43) {
        free = resultCount;
    }
    else {
        auto* luaObject_8 = luaObjectVector.luaObject_8.get();
        if (luaObject_43 != luaObject_8) {
            auto* destruct2 = resultCount;
            do {
                destruct2 = exe::LuaObject_Destruct(luaObject_43, destruct2);
                luaObject_43 = advance(luaObject_43, 20);
            } while (luaObject_43 != luaObject_8);
            luaObject_43 = luaObjectVector.luaObject_4.get();
        }
        free = exe::free(luaObject_43);
    }
    char* p5 = pointer<char>(part<s32>(luaObjectVector.field_18.words, 4));
    luaObjectVector.luaObject_4.address = 0;
    luaObjectVector.luaObject_8.address = 0;
    luaObjectVector.field_C = 0;
    if (p5) {
        char* p6 = pointer<char>(part<s32>(luaObjectVector.field_18.words, 0) + 1);
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(p5);
        free = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, p5, p6, 1);
    }
    exe::LuaObject_Destruct(&luaObjectVector.field_34, free);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8CE510
// to polish: 30 places without a name, block left with break, long
char* LuaObjectives_RemoveUnit(LuaObjectives* self) {
    LuaObjectVector luaObjectVector{};
    luaObjectVector.field_10.construct(pointer<char>(kText_luaMW_Objectives_RemoveUnit_failed));
    luaObjectVector.field_10.destroy();
    if (!(g_F888A8 & 1)) {
        global<u32>(game::exe::var::data::data_F888A8) |= 1;
        exe::NativeString_Assign(&luaObjectVector.field_10, kText_luakod);
        auto* characters = luaObjectVector.field_10.characters.get();
        g_F888A4 = 0;
        if (characters) {
            char* p = pointer<char>(luaObjectVector.field_10.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1224]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObjectVector.field_34);
    const bool isInteger = exe::LuaObject_IsInteger(exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, advance(&luaObjectVector.field_18, 8), 0));
    exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), isInteger);
    char* p2{};
    if (!isInteger) {
        p2 = nullptr;
    }
    else {
        s32 value = 6348;
        u32 value2 = 0u;
        p2 = nullptr;
        do {
            auto* argumentAt = exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, advance(&luaObjectVector.field_18, 8), 0);
            char* p3 = pointer<char>(at<s32>(pointer<u8>(at<s32>(g_E188A8, value)), 40));
            auto* integer = exe::LuaObject_GetInteger(argumentAt);
            exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), integer);
            if (p3 == integer) p2 = pointer<char>(u16(addressOf(p2) | u16(1u << s32(value2 & 0x1Fu))));
            value += 4;
            ++value2;
        } while (value < 6380);
    }
    LuaObject luaObject2{};
    u32 value3{};
    u32 value4{};
    char* isInteger2{};
    do {
        isInteger2 = pointer<char>(exe::LuaObject_IsInteger(exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, &luaObject2, 1)));
        if (u8(addressOf(isInteger2)) == 0) {
            value4 = 1u;
        }
        else {
            auto* integer2 = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, advance(&luaObjectVector.field_18, 8), 1));
            isInteger2 = g_E188A8->players[s32(addressOf(integer2))].get();
            if (isInteger2[8] != 0 && isInteger2[9] == 0) {
                value4 = 3u;
                value3 = 0x1000000u;
                break;
            }
            value4 = 3u;
        }
        value3 = 0u;
    } while (false);
    if (value4 & 2) {
        value4 &= 0xFDu;
        isInteger2 = exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), isInteger2);
    }
    if (value4 & 1) {
        value4 &= 0xFEu;
        exe::LuaObject_Destruct(&luaObject2, isInteger2);
    }
    if (value3 >> 24 != 0u) {
        p2 = pointer<char>(u16(1u << s32(addressOf(exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, advance(&luaObjectVector.field_18, 8), 1))) & 0x1Fu)));
        exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), p2);
    }
    LuaObject luaObject3{};
    const s32 string = exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, &luaObject3, 2));
    as<String>(&luaObjectVector.field_18)->construct(pointer<char>(string));
    char* p4 = pointer<char>(part<s32>(luaObjectVector.field_18.words, 4));
    exe::LuaObject_Destruct(&luaObject3, p4);
    luaObjectVector.luaObject_4.address = 0;
    luaObjectVector.luaObject_8.address = 0;
    luaObjectVector.field_C = 0;
    LuaObject luaObject{};
    LuaObject* argumentAt2{};
    bool isUnbound{};
    LuaObject* argumentAt3{};
    char* isEntityHandle{};
    for (s32 i = 3; i < s32(addressOf(exe::NativeTaggedB6_ReadDword0C(&luaObjectVector.field_34))); ++i) {
        do {
            argumentAt2 = exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, &luaObject2, i);
            value4 = u8(value4 | 4);
            isEntityHandle = pointer<char>(exe::LuaValue_IsEntityHandle(argumentAt2));
            if (u8(addressOf(isEntityHandle)) == 0) {
                argumentAt3 = exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, advance(&luaObjectVector.field_18, 8), i);
                value4 = u8(value4 | 8);
                isEntityHandle = pointer<char>(exe::LuaObject_IsVector3Table(argumentAt3));
                value3 &= 0xFFFFFFu;
                if (u8(addressOf(isEntityHandle)) == 0) break;
            }
            value3 = (value3 & 0xFFFFFFu) | 0x1000000u;
        } while (false);
        if (value4 & 8) {
            value4 &= 0xF7u;
            isEntityHandle = exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), isEntityHandle);
        }
        if (value4 & 4) {
            value4 &= 0xFBu;
            exe::LuaObject_Destruct(&luaObject2, isEntityHandle);
        }
        if (value3 >> 24 == 0u) {
            exe::LuaObject_Construct(&luaObject);
            exe::LuaObject_Construct(&luaObject2);
            exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), exe::LuaObject_IterateFirst(exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, advance(&luaObjectVector.field_18, 8), i), &luaObject, &luaObject2));
            exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, advance(&luaObjectVector.field_18, 8), i);
            const bool isUnbound2 = exe::LuaObject_IsUnbound(&luaObject);
            auto* destruct = exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), isUnbound2);
            if (!isUnbound2) {
                do {
                    exe::LuaObjectVector_PushBack(&luaObjectVector, &luaObject2);
                    exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), exe::LuaObject_IterateNext(exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, advance(&luaObjectVector.field_18, 8), i), &luaObject, &luaObject2));
                    exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, advance(&luaObjectVector.field_18, 8), i);
                    isUnbound = exe::LuaObject_IsUnbound(&luaObject);
                    destruct = exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), isUnbound);
                } while (!isUnbound);
            }
            exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, destruct));
        }
        else {
            exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), exe::LuaObjectVector_PushBack(&luaObjectVector, exe::LuaObject_ArgumentAt(&luaObjectVector.field_34, advance(&luaObjectVector.field_18, 8), i)));
        }
    }
    const u32 value5 = u16(addressOf(p2));
    auto* luaObject_4 = luaObjectVector.luaObject_4.get();
    u32 value6 = 0u;
    s32 value7 = 8612;
    u32 value8{};
    bool isEntityHandle2{};
    u32 value9{};
    LuaObject* luaObject_42{};
    u32 value10{};
    char* toUserdata{};
    do {
        if (value5 & (1u << s32(value6 & 0x1Fu))) {
            u32 value11 = 0u;
            s32 value12 = 0;
            while (luaObject_4) {
                value8 = s32(luaObjectVector.luaObject_8.address - addressOf(luaObject_4)) / 20;
                if (value11 >= value8) break;
                isEntityHandle2 = exe::LuaValue_IsEntityHandle(&luaObject_4->words[value12]);
                luaObject_42 = luaObjectVector.luaObject_4.get();
                if (!isEntityHandle2) {
                    do {
                        if (luaObject_42) {
                            value10 = s32(luaObjectVector.luaObject_8.address - addressOf(luaObject_42)) / 20;
                            if (value11 < value10) break;
                        }
                        luaObject_42 = luaObjectVector.luaObject_4.get();
                    } while (false);
                    exe::LuaObject_ReadVector3(&luaObject, &luaObject_42->words[value12]);
                    exe::ObjectiveSet_RemovePositionFromNamedObjective(at<s32>(g_E188A8, value7), &luaObjectVector.field_18, part<s32>(luaObject.words, 0), part<s32>(luaObject.words, 4), part<s32>(luaObject.words, 8));
                    luaObject_4 = luaObjectVector.luaObject_4.get();
                    ++value11;
                    value12 += 20;
                }
                else {
                    do {
                        if (luaObject_42) {
                            value9 = s32(luaObjectVector.luaObject_8.address - addressOf(luaObject_42)) / 20;
                            if (value11 < value9) break;
                        }
                        luaObject_42 = luaObjectVector.luaObject_4.get();
                    } while (false);
                    toUserdata = exe::LuaObject_ToUserdata(exe::LuaObject_GetByName(&luaObject_42->words[value12], advance(&luaObjectVector.field_18, 8), kText_Ptr));
                    exe::LuaObject_Destruct(advance(&luaObjectVector.field_18, 8), toUserdata);
                    exe::ObjectiveSet_RemoveUnitExpandingGroups(at<s32>(g_E188A8, value7), &luaObjectVector.field_18, toUserdata);
                    luaObject_4 = luaObjectVector.luaObject_4.get();
                    ++value11;
                    value12 += 20;
                }
            }
        }
        ++value6;
        value7 += 4;
    } while (value7 < 8644);
    auto* resultCount = exe::LuaObject_ResultCount(&luaObjectVector.field_34);
    auto* luaObject_43 = luaObjectVector.luaObject_4.get();
    char* free{};
    if (!luaObject_43) {
        free = resultCount;
    }
    else {
        auto* luaObject_8 = luaObjectVector.luaObject_8.get();
        if (luaObject_43 != luaObject_8) {
            auto* destruct2 = resultCount;
            do {
                destruct2 = exe::LuaObject_Destruct(luaObject_43, destruct2);
                luaObject_43 = advance(luaObject_43, 20);
            } while (luaObject_43 != luaObject_8);
            luaObject_43 = luaObjectVector.luaObject_4.get();
        }
        free = exe::free(luaObject_43);
    }
    char* p5 = pointer<char>(part<s32>(luaObjectVector.field_18.words, 4));
    luaObjectVector.luaObject_4.address = 0;
    luaObjectVector.luaObject_8.address = 0;
    luaObjectVector.field_C = 0;
    if (p5) {
        char* p6 = pointer<char>(part<s32>(luaObjectVector.field_18.words, 0) + 1);
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(p5);
        free = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, p5, p6, 1);
    }
    exe::LuaObject_Destruct(&luaObjectVector.field_34, free);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8D08B0
// to polish: 5 places without a name
char* LuaBinding_DisplayMessage(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_DisplayMessage_failed));
    string.destroy();
    if (!(g_F888F0 & 1)) {
        global<u32>(game::exe::var::data::data_F888F0) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F888EC = 0;
        if (characters) {
            char* p = pointer<char>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
        }
    }
    struct { Object_13 part; u8 rest[1224]; } local_{};
    Object_13& local = local_.part;
    exe::LuaStateOwner_ConstructBorrowed(&local.field_90, self);
    exe::LuaObject_OpenCallFrame(&local.field_90, &local.field_14.owned);
    exe::LuaObject_Destruct(&local.field_14, exe::LuaObject_IsInteger(exe::LuaObject_ArgumentAt(&local.field_14.owned, &local.field_14, 0)));
    local.field_4 = 0;
    local.field_8 = 0;
    local.field_C = 0;
    auto* players = g_E188A8->players[8].get();
    local.sizedStoragePool_44.address = addressOf(players);
    local.sizedStoragePool_10.address = addressOf(players);
    at<s32>(&local, 60) = 0;
    local.sizedStoragePool_40.address = 0;
    const bool isInteger = exe::LuaObject_IsInteger(exe::LuaObject_ArgumentAt(&local.field_14.owned, &local.field_14, 0));
    exe::LuaObject_Destruct(&local.field_14, isInteger);
    s32 value{};
    if (!isInteger) {
        value = 0;
    }
    else {
        auto* integer = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&local.field_14.owned, &local.field_70, 0));
        local.sizedStoragePool_44.address = addressOf(integer);
        exe::LuaObject_Destruct(&local.field_70, integer);
        value = 1;
    }
    const bool isString = exe::LuaObject_IsString(exe::LuaObject_ArgumentAt(&local.field_14.owned, &local.field_14, value));
    exe::LuaObject_Destruct(&local.field_14, isString);
    char* destruct{};
    LuaObject* luaObject{};
    if (!isString) {
        exe::LuaObject_Construct(&local.field_48.owned);
        exe::LuaObject_Construct(&local.field_48);
        exe::LuaObject_Destruct(&local.field_14, exe::LuaObject_IterateFirst(exe::LuaObject_ArgumentAt(&local.field_14.owned, &local.field_14, value), &local.field_48.owned, &local.field_48));
        exe::LuaObject_ArgumentAt(&local.field_14.owned, &local.field_14, value);
        const bool isUnbound = exe::LuaObject_IsUnbound(&local.field_48.owned);
        auto* destruct2 = exe::LuaObject_Destruct(&local.field_14, isUnbound);
        if (!isUnbound) {
            bool isUnbound2{};
            do {
                const s32 string2 = exe::LuaObject_GetString(&local.field_48);
                string.length = 0;
                string.characters.address = 0;
                exe::NativeString_Resize(&string, s32(std::strlen(as<char>(pointer<void>(string2)))), 1);
                auto* characters2 = string.characters.get();
                const s32 length2 = string.length;
                if (characters2) std::memcpy(characters2, pointer<void>(string2), u32(length2 + 1));
                exe::STL_CheckedNativeStringVector_Append(&local, &string);
                if (characters2) {
                    auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, length2 + 1, 1);
                }
                exe::LuaObject_Destruct(&local.field_14, exe::LuaObject_IterateNext(exe::LuaObject_ArgumentAt(&local.field_14.owned, &local.field_14, value), &local.field_48.owned, &local.field_48));
                exe::LuaObject_ArgumentAt(&local.field_14.owned, &local.field_14, value);
                isUnbound2 = exe::LuaObject_IsUnbound(&local.field_48.owned);
                destruct2 = exe::LuaObject_Destruct(&local.field_14, isUnbound2);
            } while (!isUnbound2);
        }
        destruct = exe::LuaObject_Destruct(&local.field_48, destruct2);
        luaObject = as<LuaObject>(&local.field_48.owned);
    }
    else {
        exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&local.field_14.owned, &local.field_14, value)));
        exe::STL_CheckedNativeStringVector_Append(&local, &string);
        destruct = string.characters.get();
        if (destruct) {
            char* p2 = pointer<char>(string.length + 1);
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(p2);
            destruct = exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, destruct, p2, 1);
        }
        luaObject = &local.field_14;
    }
    exe::LuaObject_Destruct(luaObject, destruct);
    const s32 value2 = value + 1;
    if (s32(addressOf(exe::NativeTaggedB6_ReadDword0C(&local.field_14.owned))) >= 3) {
        auto* fromLuaTable = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&local.field_14.owned, &local.field_14, value2));
        exe::LuaObject_Destruct(&local.field_14, fromLuaTable);
        at<s32>(&local, 60) = addressOf(fromLuaTable);
    }
    const s32 value3 = value2 + 1;
    if (s32(addressOf(exe::NativeTaggedB6_ReadDword0C(&local.field_14.owned))) >= 4) {
        auto* fromLuaTable2 = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&local.field_14.owned, &local.field_48, value3));
        exe::LuaObject_Destruct(&local.field_48, fromLuaTable2);
        local.sizedStoragePool_40.address = addressOf(fromLuaTable2);
    }
    auto* sizedStoragePool_44 = local.sizedStoragePool_44.get();
    if (sizedStoragePool_44 == local.sizedStoragePool_10.get()) {
        exe::WarningManager_ReportFirstString(g_F8A0C4, &local, at<s32>(&local, 60), local.sizedStoragePool_40);
    }
    else {
        auto* players2 = g_E188A8->players[s32(addressOf(sizedStoragePool_44))].get();
        if (players2[8] != 0 && (players2[9] == 0 || players2[10] != 0) && at<s32>(players2, 80) != 0) {
            s32 value_4 = local.field_4;
            if (value_4 == 0 || local.field_8 - value_4 >> 3 == 0) value_4 = local.field_4;
            const s32 construct = exe::named_message_e7_construct(&local.field_70, value_4);
            exe::Session_SendMessageToNonlocalPeer(&g_E188A8->session, at<s32>(players2, 80), construct);
            exe::SessionMessage_VOICEOVER_Destruct(&local.field_70);
        }
    }
    auto* resultCount = exe::LuaObject_ResultCount(&local.field_14.owned);
    const s32 value_42 = local.field_4;
    char* free{};
    if (value_42 == 0) {
        free = resultCount;
    }
    else {
        exe::STL_NativeStringRange_Destroy(value_42, local.field_8, &local, local.sizedStoragePool_10);
        free = exe::free(local.field_4);
    }
    local.field_4 = 0;
    local.field_8 = 0;
    local.field_C = 0;
    exe::LuaObject_Destruct(&local.field_14.owned, free);
    exe::LuaStateOwner_Close(&local.field_90);
    return resultCount;
}

// 8D1340
// to polish: 30 places without a name
char* MissionLua_Blackout(MissionLua* self) {
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_luaMW_Blackout_failed));
    string.destroy();
    if (!(g_F88900 & 1)) {
        global<u32>(game::exe::var::data::data_F88900) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F888FC = 0;
        if (characters) {
            char* p = pointer<char>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { String part; u8 rest[40]; } string2_{};
    String& string2 = string2_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, advance(&string2, 28));
    const bool boolean = exe::LuaObject_GetBoolean(exe::LuaObject_ArgumentAt(advance(&string2, 28), advance(&string2, 8), 0));
    const u32 value = boolean * 0x1000000;
    exe::LuaObject_Destruct(advance(&string2, 8), boolean);
    string2.length = 0;
    string2.characters.address = 0;
    if (s32(addressOf(exe::NativeTaggedB6_ReadDword0C(advance(&string2, 28)))) >= 2) {
        const s32 string3 = exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(advance(&string2, 28), advance(&string2, 8), 1));
        s32 value2{};
        if (string3 == 0) {
            value2 = 0;
        }
        else {
            value2 = s32(std::strlen(as<char>(pointer<void>(string3))));
        }
        exe::NativeString_Resize(&string2, value2, 0);
        auto* characters2 = string2.characters.get();
        if (characters2) characters2 = as<char>(std::memcpy(characters2, pointer<void>(string3), u32(string2.length)));
        exe::LuaObject_Destruct(advance(&string2, 8), characters2);
    }
    auto* singleton2 = exe::GlobalConfig_GetSingleton(0);
    at<float>(&string, 8) = at<float>(singleton2, 224);
    if (s32(addressOf(exe::NativeTaggedB6_ReadDword0C(advance(&string2, 28)))) >= 3) {
        const bool isBoolean = exe::LuaObject_IsBoolean(exe::LuaObject_ArgumentAt(advance(&string2, 28), advance(&string2, 8), 2));
        exe::LuaObject_Destruct(advance(&string2, 8), isBoolean);
        char* boolean2{};
        if (!isBoolean) {
            at<float>(&string, 8) = exe::LuaObject_GetNumber(exe::LuaObject_ArgumentAt(advance(&string2, 28), advance(&string2, 8), 2));
        }
        else {
            boolean2 = pointer<char>(exe::LuaObject_GetBoolean(exe::LuaObject_ArgumentAt(advance(&string2, 28), advance(&string2, 8), 2)));
            if (u8(addressOf(boolean2)) == 0) {
                boolean2 = exe::GlobalConfig_GetSingleton(0);
                at<float>(&string, 8) = at<float>(boolean2, 224);
            }
            else {
                at<float>(&string, 8) = 0.0f;
            }
        }
        exe::LuaObject_Destruct(advance(&string2, 8), boolean2);
    }
    string.length = bitsOf(1.0f);
    if (s32(addressOf(exe::NativeTaggedB6_ReadDword0C(advance(&string2, 28)))) >= 4) {
        string.length = bitsOf(exe::LuaObject_GetNumber(exe::LuaObject_ArgumentAt(advance(&string2, 28), advance(&string2, 8), 3)));
        exe::LuaObject_Destruct(advance(&string2, 8), 0);
    }
    if (value >> 24 == 0u) string.length = bitsOf(0.0f);
    exe::HudNarrativeScreen_ArmBlackoutFade(g_E198C4->hudNarrativeScreen_A4, string.length, at<s32>(&string, 8), &string2);
    auto* resultCount = exe::LuaObject_ResultCount(advance(&string2, 28));
    auto* characters3 = string2.characters.get();
    char* returnBlock{};
    if (!characters3) {
        returnBlock = resultCount;
    }
    else {
        char* p2 = pointer<char>(string2.length + 1);
        auto* singleton3 = exe::SizedStoragePool_GetSingleton(characters3);
        returnBlock = exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, p2, 1);
    }
    exe::LuaObject_Destruct(advance(&string2, 28), returnBlock);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_Loading_Start), "auto_script", "LuaBinding_Loading_Start", GAME_MEMBER(LuaBinding_Loading_Start)},
    {EXE_ROW(fn::script::LuaObjectives_Add), "auto_script", "LuaObjectives_Add", GAME_MEMBER(LuaObjectives_Add)},
    {EXE_ROW(fn::script::LuaObjectives_AddUnit), "auto_script", "LuaObjectives_AddUnit", GAME_MEMBER(LuaObjectives_AddUnit)},
    {EXE_ROW(fn::script::LuaObjectives_RemoveUnit), "auto_script", "LuaObjectives_RemoveUnit", GAME_MEMBER(LuaObjectives_RemoveUnit)},
    {EXE_ROW(fn::script::LuaBinding_DisplayMessage), "auto_script", "LuaBinding_DisplayMessage", GAME_MEMBER(LuaBinding_DisplayMessage)},
    {EXE_ROW(fn::script::MissionLua_Blackout), "auto_script", "MissionLua_Blackout", GAME_MEMBER(MissionLua_Blackout)},
};
const bool installed = install(rows);
}  // namespace
}
