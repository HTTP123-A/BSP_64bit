// xmixed8b4270r_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmixed8b4270r_calls.h"

namespace game::xmixed8b4270r {
namespace {
// 8B4270
// to polish: 24 places without a name, block left with break, long
char* LuaBinding_MovCam_RefPos_Radius(LuaBinding* self) {
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    at<s32>(&string2, 8) = 0;
    String string{};
    string.construct(pointer<char>(kText_luaMW_MovCam_RefPos_Radius_failed));
    string.destroy();
    if (!(g_F8838C & 1)) {
        global<u32>(game::exe::var::data::data_F8838C) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F88388 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[8]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, advance(&luaObject, 24));
    luaObject.accuracy10percentRange.address = 0;
    const bool isEntityHandle = exe::LuaValue_IsEntityHandle(exe::LuaObject_ArgumentAt(advance(&luaObject, 24), &luaObject, 0));
    exe::LuaObject_Destruct(&luaObject, isEntityHandle);
    if (isEntityHandle) {
        LuaObject luaObject2{};
        auto* fromLuaTable = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(advance(&luaObject, 24), &luaObject2, 0));
        luaObject.accuracy10percentRange.address = addressOf(fromLuaTable);
        exe::LuaObject_Destruct(&luaObject2, fromLuaTable);
    }
    u32 value2{};
    u32 value3{};
    char* dword0C{};
    do {
        string.length = bitsOf(exe::LuaObject_GetNumber(exe::LuaObject_ArgumentAt(advance(&luaObject, 24), &luaObject, 1)));
        exe::LuaObject_Destruct(&luaObject, 0);
        luaObject.accuracy100percentRange = 1;
        dword0C = exe::NativeTaggedB6_ReadDword0C(advance(&luaObject, 24));
        if (s32(addressOf(dword0C)) < 3) {
            value2 = at<s32>(&string2, 8);
        }
        else {
            auto* argumentAt = exe::LuaObject_ArgumentAt(advance(&luaObject, 24), &luaObject, 2);
            at<s32>(&string2, 8) = 1;
            dword0C = pointer<char>(exe::LuaObject_IsBoolean(argumentAt));
            if (u8(addressOf(dword0C)) != 0) {
                value2 = 1u;
                value3 = 0x1000000u;
                break;
            }
            value2 = 1u;
        }
        value3 = 0u;
    } while (false);
    if (value2 & 1) {
        value2 &= 0xFFFFFFFEu;
        exe::LuaObject_Destruct(&luaObject, dword0C);
    }
    if (value3 >> 24 != 0u) {
        const bool boolean = exe::LuaObject_GetBoolean(exe::LuaObject_ArgumentAt(advance(&luaObject, 24), &luaObject, 2));
        luaObject.accuracy100percentRange = boolean;
        exe::LuaObject_Destruct(&luaObject, boolean);
    }
    char* dword0C2{};
    do {
        luaObject.owned = 0.0f;
        dword0C2 = exe::NativeTaggedB6_ReadDword0C(advance(&luaObject, 24));
        if (s32(addressOf(dword0C2)) >= 4) {
            auto* argumentAt2 = exe::LuaObject_ArgumentAt(advance(&luaObject, 24), &luaObject, 3);
            value2 |= 2;
            at<s32>(&string2, 8) = value2;
            dword0C2 = pointer<char>(exe::LuaObject_IsNumber(argumentAt2));
            value3 = (value3 & 0xFFFFFFu) | 0x1000000u;
            if (u8(addressOf(dword0C2)) != 0) break;
        }
        value3 &= 0xFFFFFFu;
    } while (false);
    if (value2 & 2) {
        value2 &= 0xFFFFFFFDu;
        exe::LuaObject_Destruct(&luaObject, dword0C2);
    }
    if (value3 >> 24 != 0u) {
        luaObject.owned = exe::LuaObject_GetNumber(exe::LuaObject_ArgumentAt(advance(&luaObject, 24), &luaObject, 3));
        exe::LuaObject_Destruct(&luaObject, 0);
    }
    string2.construct(pointer<char>(game::exe::var::strings::empty));
    char* dword0C3{};
    do {
        dword0C3 = exe::NativeTaggedB6_ReadDword0C(advance(&luaObject, 24));
        if (s32(addressOf(dword0C3)) >= 5) {
            auto* argumentAt3 = exe::LuaObject_ArgumentAt(advance(&luaObject, 24), &luaObject, 4);
            value2 |= 4;
            at<s32>(&string2, 8) = value2;
            dword0C3 = pointer<char>(exe::LuaObject_IsString(argumentAt3));
            value3 = (value3 & 0xFFFFFFu) | 0x1000000u;
            if (u8(addressOf(dword0C3)) != 0) break;
        }
        value3 &= 0xFFFFFFu;
    } while (false);
    if (value2 & 4) exe::LuaObject_Destruct(&luaObject, dword0C3);
    if (value3 >> 24 != 0u) {
        const s32 string3 = exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(advance(&luaObject, 24), &luaObject, 4));
        s32 value4{};
        if (string3 == 0) {
            value4 = 0;
        }
        else {
            value4 = s32(std::strlen(as<char>(pointer<void>(string3))));
        }
        exe::NativeString_Resize(&string2, value4, 0);
        auto* characters2 = string2.characters.get();
        if (characters2) characters2 = as<char>(std::memcpy(characters2, pointer<void>(string3), u32(string2.length)));
        exe::LuaObject_Destruct(&luaObject, characters2);
    }
    LuaVariantVector* allocate2{};
    if (s32(addressOf(exe::NativeTaggedB6_ReadDword0C(advance(&luaObject, 24)))) < 6) {
        allocate2 = nullptr;
    }
    else {
        exe::LuaStateHolder_Construct(&luaObject.field_34, self);
        exe::LuaScriptOverrideList_Construct(&luaObject, &luaObject.field_34);
        exe::result_sink_collect_range(&luaObject, 6, -1, 4);
        allocate2 = as<LuaVariantVector>(allocate(12u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            allocate2->data = 0;
            allocate2->size = 0;
            allocate2->capacity = 0;
        }
        const s32 value5 = 0;
        for (s32 i = 0; i < luaObject.accuracy20percentRange; ++i) exe::LuaVariantVector_PushBack(allocate2, i * 20 + luaObject.index);
        exe::LuaVariantVector_Tidy(&luaObject);
        exe::LuaStateHolder_Destruct(&luaObject.field_34);
    }
    const s32 value6 = at<s32>(&luaObject, 44);
    auto* accuracy10percentRange = luaObject.accuracy10percentRange.get();
    const s32 owned = bitsOf(luaObject.owned);
    const s32 length2 = string.length;
    exe::MovCam_SetRefPosRadius(exe::MovCam_EnsureTarget(g_E198C4->movCam_98), accuracy10percentRange, length2, value6, owned, &string2, allocate2);
    auto* object_10 = g_E188A8.get();
    const s32 value_1FE4 = object_10->field_1FE4;
    if (value_1FE4 != 0 && value_1FE4 == 1) {
        exe::Session_BroadcastMovCamRefPosModeRadius(&object_10->field_1EF0, accuracy10percentRange, string.length, value6, luaObject.owned);
    }
    auto* resultCount = exe::LuaObject_ResultCount(advance(&luaObject, 24));
    auto* characters3 = string2.characters.get();
    char* returnBlock{};
    if (!characters3) {
        returnBlock = resultCount;
    }
    else {
        const s32 value7 = string2.length + 1;
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters3);
        returnBlock = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters3, value7, 1);
    }
    exe::LuaObject_Destruct(advance(&luaObject, 24), returnBlock);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_MovCam_RefPos_Radius), "auto_script", "LuaBinding_MovCam_RefPos_Radius", GAME_MEMBER(LuaBinding_MovCam_RefPos_Radius)},
};
const bool installed = install(rows);
}  // namespace
}
