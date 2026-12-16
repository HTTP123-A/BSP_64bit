// xscript8b1010e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8b1010e_calls.h"

namespace game::xscript8b1010e {
namespace {
// 8B1010
s32 LuaBinding_MissionNarrativeOverride(LuaBinding* self) {
    String string2{};
    string2.construct(pointer<char>(kText_luaMW_MissionNarrativeOverride_failed));
    string2.destroy();
    if (!(g_F882E4 & 1)) {
        global<u32>(game::exe::var::data::data_F882E4) |= 1;
        exe::NativeString_Assign(&string2, kText_luakod);
        auto* characters = string2.characters.get();
        g_F882E0 = 0;
        if (characters) {
            const s32 value = string2.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateHolder part; u8 rest[8]; } luaStateHolder_{};
    LuaStateHolder& luaStateHolder = luaStateHolder_.part;
    exe::LuaStateHolder_Construct(&luaStateHolder, self);
    struct { LuaScriptOverrideList part; u8 rest[4]; } luaScriptOverrideList_{};
    LuaScriptOverrideList& luaScriptOverrideList = luaScriptOverrideList_.part;
    exe::LuaScriptOverrideList_Construct(&luaScriptOverrideList, &luaStateHolder);
    exe::result_sink_collect(&luaScriptOverrideList, -1, 4);
    String string{};
    string.length = 0;
    string.characters.address = 0;
    bool leave = false;
    LuaVariantVector* allocate2{};
    if (luaScriptOverrideList.field_C >= 2) {
        const float x_1C = luaScriptOverrideList.field_8->field_1C;
        string.assign(*as<String>(pointer<void>(bitsOf(x_1C))));
        if (luaScriptOverrideList.field_C >= 3) {
            allocate2 = as<LuaVariantVector>(allocate(12u));
            if (!allocate2) {
                allocate2 = nullptr;
            }
            else {
                allocate2->data = 0;
                allocate2->size = 0;
                allocate2->capacity = 0;
            }
            if (luaScriptOverrideList.field_C <= 2) {
                leave = true;
            }
            else {
                s32 value2 = 40;
                s32 value3 = 2;
                for (;;) {
                    exe::LuaVariantVector_PushBack(allocate2, advance(luaScriptOverrideList.field_8.get(), value2));
                    ++value3;
                    value2 += 20;
                    if (value3 >= luaScriptOverrideList.field_C) {
                        leave = true;
                        break;
                    }
                }
            }
        }
    }
    if (!leave) allocate2 = nullptr;
    exe::NarrativeList_ReplaceAll(g_E188A8->narrativeList_21E8, luaScriptOverrideList.field_8->field_8, &string, allocate2);
    string.destroy();
    exe::LuaVariantVector_Tidy(&luaScriptOverrideList);
    exe::LuaStateHolder_Destruct(&luaStateHolder);
    return 0;
}

// 8B15B0
s32 LuaBinding_MissionNarrativeClear(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_MissionNarrativeClear_failed));
    string.destroy();
    if (!(g_F882FC & 1)) {
        global<u32>(game::exe::var::data::data_F882FC) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F882F8 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateHolder part; u8 rest[8]; } luaStateHolder_{};
    LuaStateHolder& luaStateHolder = luaStateHolder_.part;
    exe::LuaStateHolder_Construct(&luaStateHolder, self);
    struct { LuaScriptOverrideList part; u8 rest[4]; } luaScriptOverrideList_{};
    LuaScriptOverrideList& luaScriptOverrideList = luaScriptOverrideList_.part;
    exe::LuaScriptOverrideList_Construct(&luaScriptOverrideList, &luaStateHolder);
    exe::result_sink_collect(&luaScriptOverrideList, -1, 4);
    exe::MissionNarrative_Clear(g_E188A8->narrativeList_21E8);
    exe::LuaVariantVector_Tidy(&luaScriptOverrideList);
    exe::LuaStateHolder_Destruct(&luaStateHolder);
    return 0;
}

// 8B16E0
s32 LuaBinding_Countdown(LuaBinding* self) {
    String string2{};
    string2.construct(pointer<char>(kText_luaMW_Countdown_failed));
    string2.destroy();
    if (!(g_F88304 & 1)) {
        global<u32>(game::exe::var::data::data_F88304) |= 1;
        exe::NativeString_Assign(&string2, kText_luakod);
        auto* characters = string2.characters.get();
        g_F88300 = 0;
        if (characters) {
            const s32 value = string2.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateHolder part; u8 rest[8]; } luaStateHolder_{};
    LuaStateHolder& luaStateHolder = luaStateHolder_.part;
    exe::LuaStateHolder_Construct(&luaStateHolder, self);
    struct { LuaScriptOverrideList part; u8 rest[4]; } luaScriptOverrideList_{};
    LuaScriptOverrideList& luaScriptOverrideList = luaScriptOverrideList_.part;
    exe::LuaScriptOverrideList_Construct(&luaScriptOverrideList, &luaStateHolder);
    exe::result_sink_collect(&luaScriptOverrideList, -1, 4);
    String string3{};
    string3.length = 0;
    string3.characters.address = 0;
    bool leave = false;
    LuaVariantVector* allocate2{};
    if (luaScriptOverrideList.field_C >= 4) {
        auto* child_44 = luaScriptOverrideList.field_8->field_44.get();
        string3.assign(*child_44);
        if (luaScriptOverrideList.field_C >= 5) {
            allocate2 = as<LuaVariantVector>(allocate(12u));
            if (!allocate2) {
                allocate2 = nullptr;
            }
            else {
                allocate2->data = 0;
                allocate2->size = 0;
                allocate2->capacity = 0;
            }
            if (luaScriptOverrideList.field_C <= 4) {
                leave = true;
            }
            else {
                s32 value2 = 80;
                s32 value3 = 4;
                for (;;) {
                    exe::LuaVariantVector_PushBack(allocate2, advance(luaScriptOverrideList.field_8.get(), value2));
                    ++value3;
                    value2 += 20;
                    if (value3 >= luaScriptOverrideList.field_C) {
                        leave = true;
                        break;
                    }
                }
            }
        }
    }
    if (!leave) allocate2 = nullptr;
    auto* child_8 = luaScriptOverrideList.field_8.get();
    auto* child_82 = child_8->field_8.get();
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    at<float>(&string, 8) = child_8->field_30;
    string.length = 0;
    string.characters.address = 0;
    string.assign(*child_82);
    exe::HudCounters_ShowCountdown(g_E198C4->hudCounters_C8, string.length, string.characters, at<s32>(&string, 8));
    auto* child_83 = luaScriptOverrideList.field_8.get();
    const float x_30 = child_83->field_30;
    auto* child_84 = child_83->field_8.get();
    string2.length = bitsOf(child_83->field_1C);
    exe::MissionCountdown_Start(g_E188A8->narrativeList_21E8, child_84, string2.length, x_30, &string3, allocate2);
    auto* object_7 = g_E188A8.get();
    const s32 value_1FE4 = object_7->field_1FE4;
    if (value_1FE4 != 0 && value_1FE4 == 1) {
        auto* child_85 = luaScriptOverrideList.field_8.get();
        string2.length = bitsOf(child_85->field_30);
        exe::Session_BroadcastCountdownText(&object_7->field_1EF0, child_85->field_8, child_85->field_1C, string2.length);
    }
    string3.destroy();
    exe::LuaVariantVector_Tidy(&luaScriptOverrideList);
    exe::LuaStateHolder_Destruct(&luaStateHolder);
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_MissionNarrativeOverride), "auto_script", "LuaBinding_MissionNarrativeOverride", GAME_MEMBER(LuaBinding_MissionNarrativeOverride)},
    {EXE_ROW(fn::script::LuaBinding_MissionNarrativeClear), "auto_script", "LuaBinding_MissionNarrativeClear", GAME_MEMBER(LuaBinding_MissionNarrativeClear)},
    {EXE_ROW(fn::script::LuaBinding_Countdown), "auto_script", "LuaBinding_Countdown", GAME_MEMBER(LuaBinding_Countdown)},
};
const bool installed = install(rows);
}  // namespace
}
