// xscript88c3e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript88c3e0e_calls.h"

namespace game::xscript88c3e0e {
namespace {
// 88C3E0
// to polish: block left with break
s32 LuaBinding_Assert(LuaBinding* self) {
    String string{};
    string.length = 0;
    string.construct(pointer<char>(kText_luaMW_Assert_failed));
    string.destroy();
    if (!(g_F87934 & 1)) {
        global<u32>(game::exe::var::data::data_F87934) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F87930 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    u32 value2{};
    s32 value3{};
    s32 dword0C{};
    do {
        exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
        exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
        dword0C = exe::NativeTaggedB6_ReadDword0C(&luaObject);
        if (dword0C == 1) {
            auto* argumentAt = exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0);
            string.length = 1;
            dword0C = exe::LuaObject_IsBoolean(argumentAt);
            if (u8(dword0C) != 0) {
                value3 = 1;
                value2 = 0x1000000u;
                break;
            }
            value3 = 1;
        }
        else {
            value3 = 0;
        }
        value2 = 0u;
    } while (false);
    if (value3 & 1) {
        value3 &= 0xFFFFFFFEu;
        exe::LuaObject_Destruct(&luaObject2, dword0C);
    }
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    if (value2 >> 24 == 0u) {
        s32 dword0C2 = exe::NativeTaggedB6_ReadDword0C(&luaObject);
        if (dword0C2 == 2) {
            auto* argumentAt2 = exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 0);
            value3 |= 2;
            string.length = value3;
            dword0C2 = exe::LuaObject_IsBoolean(argumentAt2);
            if (u8(dword0C2) != 0) {
                auto* argumentAt3 = exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 1);
                value3 |= 4;
                string.length = value3;
                dword0C2 = exe::LuaObject_IsString(argumentAt3);
            }
        }
        if (value3 & 4) {
            value3 &= 0xFFFFFFFBu;
            string.length = value3;
            dword0C2 = exe::LuaObject_Destruct(&luaObject2, dword0C2);
        }
        if (value3 & 2) exe::LuaObject_Destruct(&luaObject3, dword0C2);
    }
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 88C620
// to polish: 2 places without a name
s32 LuaBinding_SETLOG(LuaBinding* self) {
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = addressOf(self);
    string.construct(pointer<char>(kText_luaMW_SETLOG_failed));
    string.destroy();
    if (!(g_F8793C & 1)) {
        global<u32>(game::exe::var::data::data_F8793C) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F87938 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, at<s32>(&string, 8));
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 88CBB0
s32 LuaBinding_SupportManagerEnable(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_SupportManagerEnable_failed));
    string.destroy();
    if (!(g_F8795C & 1)) {
        global<u32>(game::exe::var::data::data_F8795C) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F87958 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    const s32 fromLuaTable = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
    exe::LuaObject_Destruct(&luaObject2, fromLuaTable);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    const bool boolean = exe::LuaObject_GetBoolean(exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 1));
    exe::LuaObject_Destruct(&luaObject3, boolean);
    if (!boolean) {
        exe::STL_List_PushBack(g_E198C4->hudSupportManagerScreen_BC, fromLuaTable);
    }
    else {
        exe::HudSupportManagerScreen_ListRemove(g_E198C4->hudSupportManagerScreen_BC, fromLuaTable);
    }
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 88D130
s32 LuaBinding_AddWatch(LuaBinding* self) {
    String string2{};
    string2.construct(pointer<char>(kText_luaMW_AddWatch_failed));
    string2.destroy();
    if (!(g_F8797C & 1)) {
        global<u32>(game::exe::var::data::data_F8797C) |= 1;
        exe::NativeString_Assign(&string2, kText_luakod);
        auto* characters = string2.characters.get();
        g_F87978 = 0;
        if (characters) {
            const s32 value = string2.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    String string{};
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0)));
    exe::LuaObject_Destruct(&luaObject2, exe::WatchList_Add(g_E188A8->watchList_21CC, string.length, string.characters));
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 88D420
// to polish: 2 places without a name
s32 LuaBinding_LogToConsole(LuaBinding* self) {
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = addressOf(self);
    string.construct(pointer<char>(kText_luaMW_LogToConsole_failed));
    string.destroy();
    if (!(g_F8798C & 1)) {
        global<u32>(game::exe::var::data::data_F8798C) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F87988 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, at<s32>(&string, 8));
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    exe::NativeTaggedB6_ReadDword0C(&luaObject);
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 88D560
s32 LuaBinding_RemoveWatch(LuaBinding* self) {
    String string2{};
    string2.construct(pointer<char>(kText_luaMW_RemoveWatch_failed));
    string2.destroy();
    if (!(g_F87994 & 1)) {
        global<u32>(game::exe::var::data::data_F87994) |= 1;
        exe::NativeString_Assign(&string2, kText_luakod);
        auto* characters = string2.characters.get();
        g_F87990 = 0;
        if (characters) {
            const s32 value = string2.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    String string{};
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0)));
    exe::LuaObject_Destruct(&luaObject2, exe::WatchRegistryRemove(g_E188A8->watchList_21CC, string.length, string.characters));
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_Assert), "auto_script", "LuaBinding_Assert", GAME_MEMBER(LuaBinding_Assert)},
    {EXE_ROW(fn::script::LuaBinding_SETLOG), "auto_script", "LuaBinding_SETLOG", GAME_MEMBER(LuaBinding_SETLOG)},
    {EXE_ROW(fn::script::LuaBinding_SupportManagerEnable), "auto_script", "LuaBinding_SupportManagerEnable", GAME_MEMBER(LuaBinding_SupportManagerEnable)},
    {EXE_ROW(fn::script::LuaBinding_AddWatch), "auto_script", "LuaBinding_AddWatch", GAME_MEMBER(LuaBinding_AddWatch)},
    {EXE_ROW(fn::script::LuaBinding_LogToConsole), "auto_script", "LuaBinding_LogToConsole", GAME_MEMBER(LuaBinding_LogToConsole)},
    {EXE_ROW(fn::script::LuaBinding_RemoveWatch), "auto_script", "LuaBinding_RemoveWatch", GAME_MEMBER(LuaBinding_RemoveWatch)},
};
const bool installed = install(rows);
}  // namespace
}
