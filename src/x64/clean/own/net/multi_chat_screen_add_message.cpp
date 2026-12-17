// by hand: fix_network, 15.12.2026; the judge: proven
#include "multi_chat_screen_add_message_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::net_multi_chat_screen_add_message {
namespace {
// 5D0050
// to polish: 15 places without a name, block left with break, long
void MultiChatScreen_AddMessage(MultiChatScreen* self, String* string, s32 arg2, String* string2, String* string3) {
    auto* object_5 = g_E188A8.get();
    if (object_5->field_1FE4 != 0) {
        auto* warningManager = g_F8A0C4.get();
        if (warningManager) {
            exe::WarningManager_DispatchChatChannel(warningManager, string, arg2, string2);
            object_5 = g_E188A8.get();
        }
    }
    String string4{};
    String string5{};
    String string6{};
    String string7{};
    struct { LuaObject part; u8 rest[4]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    do {
        string4.length = 0;
        string4.characters.address = 0;
        if (arg2 == 6) {
            exe::LuaObject_SetString(exe::LuaStateOwner_GetGlobals(&object_5->field_1A0C, &luaObject), game::exe::var::text::SwapPlayer1, string2);
            exe::LuaObject_Destruct(&luaObject);
            exe::LuaObject_SetString(exe::LuaStateOwner_GetGlobals(&g_E188A8->field_1A0C, &luaObject), game::exe::var::text::SwapPlayer2, string3);
            exe::LuaObject_Destruct(&luaObject);
            exe::NativeString_Assign(&string5, game::exe::var::text::globals_swapmessage);
        }
        else if (arg2 == 7) {
            exe::LuaObject_SetString(exe::LuaStateOwner_GetGlobals(&object_5->field_1A0C, &luaObject), game::exe::var::text::SwapPlayer1, string2);
            exe::LuaObject_Destruct(&luaObject);
            exe::NativeString_Assign(&string5, game::exe::var::text::globals_joinmessage);
        }
        else if (arg2 == 8) {
            exe::LuaObject_SetString(exe::LuaStateOwner_GetGlobals(&object_5->field_1A0C, &luaObject), game::exe::var::text::SwapPlayer1, string2);
            exe::LuaObject_Destruct(&luaObject);
            exe::NativeString_Assign(&string5, game::exe::var::text::globals_leftmessage);
        }
        else {
            if (arg2 != 9) {
                if (arg2 == 10) {
                    exe::LuaObject_SetString(exe::LuaStateOwner_GetGlobals(&object_5->field_1A0C, &luaObject), game::exe::var::text::SwapPlayer1, string2);
                    exe::LuaObject_Destruct(&luaObject);
                    exe::NativeString_Assign(&string5, game::exe::var::text::ingame_multi_notsurrender);
                    exe::Localization_ResolveKeyList(g_F8BC4C, &string4, &string5);
                    exe::NativeString_DestroyStorage(&string5);
                    break;
                }
                String* string8{};
                if (arg2 == 5) {
                    string5.length = 0;
                    string5.characters.address = 0;
                    exe::Localization_ResolveKeyList(g_F8BC4C, &string5, string3);
                    auto* characters = string5.characters.get();
                    if (!characters) characters = pointer<char>(game::exe::var::data::data_E19534);
                    exe::NativeString_ConstructFromWideLowBytes(&string7, characters);
                    exe::LuaObject_SetString(exe::LuaStateOwner_GetGlobals(&g_E188A8->field_1A0C, &luaObject), game::exe::var::text::lostunitplayername, &string7);
                    exe::LuaObject_Destruct(&luaObject);
                    auto* characters2 = string2->characters.get();
                    if (!characters2) characters2 = pointer<char>(game::exe::var::data::data_E19530);
                    exe::NativeString_Assign(&string6, characters2);
                    exe::Localization_ResolveKeyList(g_F8BC4C, &string4, &string6);
                    exe::NativeString_DestroyStorage(&string6);
                    exe::NativeString_DestroyStorage(&string7);
                    string8 = &string5;
                }
                else {
                    const bool result = exe::NativeString_EqualsCStringInsensitive(string, s32(game::exe::var::strings::empty));
                    auto* characters3 = string2->characters.get();
                    if (result) {
                        if (!characters3) characters3 = pointer<char>(game::exe::var::data::data_E19530);
                        exe::NativeString_Assign(&string7, characters3);
                        exe::Localization_ResolveKeyList(g_F8BC4C, &string4, &string7);
                        exe::NativeString_DestroyStorage(&string7);
                        break;
                    }
                    if (!characters3) characters3 = pointer<char>(game::exe::var::data::data_E19530);
                    exe::WideString_Assign(&string4, exe::WideString_ConstructFromCString(&string7, characters3));
                    string8 = &string7;
                }
                exe::WideString_Destruct(string8);
                break;
            }
            exe::LuaObject_SetString(exe::LuaStateOwner_GetGlobals(&object_5->field_1A0C, &luaObject), game::exe::var::text::SwapPlayer1, string2);
            exe::LuaObject_Destruct(&luaObject);
            exe::NativeString_Assign(&string5, game::exe::var::text::ingame_multi_surrender);
        }
        exe::Localization_ResolveKeyList(g_F8BC4C, &string4, &string5);
        string5.destroy();
    } while (false);
    if (self->field_70 > 6u) {
        auto* child_4 = self->field_68.field_4.get();
        auto* child_42 = child_4->field_4.get();
        auto* length_error_std = &self->field_68;
        exe::STL_ChatOverlayList_Erase(length_error_std, &string7, length_error_std, child_42);
    }
    luaObject.kind = 0;
    luaObject.index = 0;
    luaObject.accuracy20percentRange = 0;
    luaObject.tracked = 0;
    auto* child_0 = self->field_68.field_4->field_0.get();
    auto* length_error_std2 = &self->field_68;
    auto* buyNode = exe::STL_ChatOverlayList_BuyNode(child_0, child_0->field_4, &luaObject);
    exe::function_5CF6C0(length_error_std2, 1);
    child_0->field_4.address = addressOf(buyNode);
    (*buyNode->field_4.get()).address = addressOf(buyNode);
    exe::STL_ChatOverlayList_DestroyNodeValue(&luaObject);
    auto* child_43 = length_error_std2->field_4.get();
    auto* child_02 = child_43->field_0.get();
    auto* string9 = as<String>(advance(child_02, 20));
    child_02->field_1C = arg2;
    string9->assign(*string);
    auto* string10 = as<String>(&child_02->field_8.characters);
    if (string10 != &string4) {
        exe::WideString_Resize(string10, string4.length, 1);
        if (string4.length != 0) {
            auto* characters4 = string4.characters.get();
            auto* characters5 = string10->characters.get();
            s32 value{};
            do {
                value = at<u16>(characters4, 0);
                at<u16>(characters5, 0) = u16(value);
                characters4 += 2;
                characters5 += 2;
            } while (u16(value) != 0);
        }
    }
    child_02->field_8.length = bitsOf(6.0f);
    if (self->field_7C > 14u) {
        auto* child_44 = self->field_74.field_4.get();
        auto* child_45 = child_44->field_4.get();
        auto* length_error_std3 = &self->field_74;
        exe::STL_ChatHistoryList_Erase(length_error_std3, &string7, length_error_std3, child_45);
    }
    luaObject.words = 0;
    luaObject.kind = 0;
    luaObject.index = 0;
    luaObject.accuracy20percentRange = 0;
    auto* child_03 = self->field_74.field_4->field_0.get();
    auto* length_error_std4 = &self->field_74;
    auto* buyNode2 = exe::STL_ChatHistoryList_BuyNode(child_03, child_03->field_4, &luaObject);
    exe::function_5CF760(length_error_std4, 1);
    child_03->field_4.address = addressOf(buyNode2);
    (*buyNode2->field_4.get()).address = addressOf(buyNode2);
    exe::STL_ChatHistoryList_DestroyNodeValue(&luaObject);
    auto* child_46 = length_error_std4->field_4.get();
    auto* child_04 = child_46->field_0.get();
    auto* string11 = &child_04->field_8;
    auto* string12 = advance(string11, 8);
    at<s32>(string11, 16) = arg2;
    string12->assign(*string);
    if (string11 != &string4) {
        exe::WideString_Resize(string11, string4.length, 1);
        if (string4.length != 0) {
            auto* characters6 = string4.characters.get();
            auto* characters7 = string11->characters.get();
            s32 value2{};
            do {
                value2 = at<u16>(characters6, 0);
                at<u16>(characters7, 0) = u16(value2);
                characters6 += 2;
                characters7 += 2;
            } while (u16(value2) != 0);
        }
    }
    if (self->field_88 > 42u) {
        auto* length_error_std5 = &self->field_80;
        exe::STL_ChatHistoryList_Erase(length_error_std5, &string7, length_error_std5, self->field_80.field_4->field_0);
    }
    luaObject.words = 0;
    luaObject.kind = 0;
    luaObject.index = 0;
    luaObject.accuracy20percentRange = 0;
    auto* child_47 = self->field_80.field_4.get();
    auto* length_error_std6 = &self->field_80;
    auto* buyNode3 = as<Object_9>(exe::STL_ChatHistoryList_BuyNode(child_47, child_47->field_4, &luaObject));
    exe::function_5CF760(length_error_std6, 1);
    child_47->field_4.address = addressOf(buyNode3);
    (*buyNode3->field_4.get()).address = addressOf(buyNode3);
    exe::STL_ChatHistoryList_DestroyNodeValue(&luaObject);
    auto* child_48 = length_error_std6->field_4.get();
    auto* child_49 = child_48->field_4.get();
    auto* string13 = as<String>(advance(child_49, 8));
    auto* string14 = advance(string13, 8);
    at<s32>(string13, 16) = arg2;
    string14->assign(*string);
    if (string13 != &string4) {
        exe::WideString_Resize(string13, string4.length, 1);
        if (string4.length != 0) {
            auto* characters8 = string4.characters.get();
            auto* characters9 = string13->characters.get();
            s32 value3{};
            do {
                value3 = at<u16>(characters8, 0);
                at<u16>(characters9, 0) = u16(value3);
                characters8 += 2;
                characters9 += 2;
            } while (u16(value3) != 0);
        }
    }
    self->field_8D = 1;
    auto* characters10 = string4.characters.get();
    if (characters10) {
        const s32 value4 = string4.length * 2 + 2;
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters10), characters10, value4, 1);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_MultiChatScreen_AddMessage), "net_multi_chat_screen_add_message", "MultiChatScreen_AddMessage", GAME_MEMBER(MultiChatScreen_AddMessage)},
};
extern "C" const x32::Fn k3a_005D0050 = GAME_MEMBER(MultiChatScreen_AddMessage); extern "C" void k3_005D0050(x32::Cpu& c) { k3a_005D0050(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
