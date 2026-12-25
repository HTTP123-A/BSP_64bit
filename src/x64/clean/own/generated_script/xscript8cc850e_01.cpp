// xscript8cc850e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/script/dead_unit.h"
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
        auto* players2 = ::script::noPlayer(s32(addressOf(sizedStoragePool_44)), "DisplayWarning") ? nullptr : g_E188A8->players[s32(addressOf(sizedStoragePool_44))].get();
        if (players2 && players2[8] != 0 && (players2[9] == 0 || players2[10] != 0) && at<s32>(players2, 80) != 0) {
            s32 value_4 = local.field_4;
            checked::checkIndexShift<3>(&local, 0);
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
    {EXE_ROW(fn::script::LuaBinding_DisplayMessage), "auto_script", "LuaBinding_DisplayMessage", GAME_MEMBER(LuaBinding_DisplayMessage)},
    {EXE_ROW(fn::script::MissionLua_Blackout), "auto_script", "MissionLua_Blackout", GAME_MEMBER(MissionLua_Blackout)},
};
const bool installed = install(rows);
}  // namespace
}
