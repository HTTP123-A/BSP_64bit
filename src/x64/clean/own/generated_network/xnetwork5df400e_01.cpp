// xnetwork5df400e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5df400e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork5df400e {
namespace {
// 5DF400
void function_5DF400(LobbyMapEntry* self, u32 extra, LobbyMapEntry* lobbyMapEntry, u32, u32, u32) {
    for (;;) {
        if (extra == 0u) return;
        if (self) {
            self->field_0 = lobbyMapEntry->field_0;
            exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_4, &lobbyMapEntry->field_4);
            exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_14, &lobbyMapEntry->field_14);
        }
        --extra;
        self = advance(self, 36);
    }
}

// 5E09A0
LobbyMapEntry* function_5E09A0(Object_3* self, LobbyMapEntry* lobbyMapEntry, u32 arg2, LobbyMapEntry* lobbyMapEntry2) {
    exe::function_5DF400(lobbyMapEntry, arg2, lobbyMapEntry2, self, lobbyMapEntry2, addressOf(self) & 0xFFFFFF00u);
    return advance(lobbyMapEntry, s32(arg2) * 36);
}

// 5E09E0
void function_5E09E0(LobbyMapEntry* lobbyMapEntry, LobbyMapEntry* lobbyMapEntry2) {
    for (; lobbyMapEntry != lobbyMapEntry2; lobbyMapEntry = advance(lobbyMapEntry, 36)) exe::LobbyMapEntry_Destruct(lobbyMapEntry);
}

// 5E0AC0
void thunk_STL_Vector_TidyDestroy(Object_4* self) {
    auto* lobbyMapEntry_4 = self->lobbyMapEntry_4.get();
    if (lobbyMapEntry_4) {
        auto* lobbyMapEntry_8 = self->lobbyMapEntry_8.get();
        for (; lobbyMapEntry_4 != lobbyMapEntry_8; lobbyMapEntry_4 = advance(lobbyMapEntry_4, 36)) {
            exe::LobbyMapEntry_Destruct(lobbyMapEntry_4);
        }
        exe::free(self->lobbyMapEntry_4);
    }
    self->lobbyMapEntry_4.address = 0;
    self->lobbyMapEntry_8.address = 0;
    self->field_C = 0;
}

// 5E0AD0
// to polish: 7 places without a name
void function_5E0AD0(Object_3* self, u32, LobbyMapEntry* lobbyMapEntry, u32 arg3, s32 arg4) {
    struct { LobbyMapEntry part; u8 rest[4]; } lobbyMapEntry2_{};
    LobbyMapEntry& lobbyMapEntry2 = lobbyMapEntry2_.part;
    lobbyMapEntry2.field_28.address = addressOf(self);
    exe::LobbyMapEntry_CopyConstruct(&lobbyMapEntry2, arg4);
    auto* lobbyMapEntry_4 = self->lobbyMapEntry_4.get();
    u32 value{};
    if (!lobbyMapEntry_4) {
        value = 0u;
    }
    else {
        const u32 value2 = s32(self->lobbyMapEntry_C.address - addressOf(lobbyMapEntry_4)) / 36;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (!lobbyMapEntry_4) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->lobbyMapEntry_8.address - addressOf(lobbyMapEntry_4)) / 36;
            value3 = value4;
        }
        if (u32(s32(maxItems(36)) - value3) < arg3) exe::function_5DA4C0();
        s32 value5{};
        if (!lobbyMapEntry_4) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->lobbyMapEntry_8.address - addressOf(lobbyMapEntry_4)) / 36;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            auto* lobbyMapEntry_8 = self->lobbyMapEntry_8.get();
            const u32 value7 = s32(addressOf(lobbyMapEntry_8) - addressOf(lobbyMapEntry)) / 36;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 36;
                LobbyMapEntry* lobbyMapEntry3 = pointer<LobbyMapEntry>(s32(addressOf(lobbyMapEntry_8)) - value8);
                self->lobbyMapEntry_8.address = addressOf(exe::function_5E0A90(self, lobbyMapEntry3, lobbyMapEntry_8, lobbyMapEntry_8));
                exe::function_5DF3D0(lobbyMapEntry, lobbyMapEntry3, lobbyMapEntry_8);
                exe::function_5DEF80(lobbyMapEntry, advance(lobbyMapEntry, value8), &lobbyMapEntry2);
            }
            else {
                const s32 value9 = arg3 * 36;
                exe::function_5E0A90(self, lobbyMapEntry, lobbyMapEntry_8, advance(lobbyMapEntry, value9));
                auto* lobbyMapEntry_82 = self->lobbyMapEntry_8.get();
                const s32 value10 = s32(addressOf(lobbyMapEntry_82) - addressOf(lobbyMapEntry)) / 36;
                exe::function_5E09A0(self, lobbyMapEntry_82, s32(arg3) - value10, &lobbyMapEntry2);
                self->lobbyMapEntry_8.address = addressOf(advance(self->lobbyMapEntry_8.get(), value9));
                exe::function_5DEF80(lobbyMapEntry, s32(self->lobbyMapEntry_8.address) - value9, &lobbyMapEntry2);
            }
        }
        else {
            const s32 value11 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(36)) - value11) >= value ? pointer<Bad_alloc_std>(s32(value) + value11) : nullptr;
            s32 value12{};
            if (!lobbyMapEntry_4) {
                value12 = 0;
            }
            else {
                const s32 value13 = s32(self->lobbyMapEntry_8.address - addressOf(lobbyMapEntry_4)) / 36;
                value12 = value13;
            }
            if (addressOf(bad_alloc_std) < u32(value12 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_5D4AD0(self) + s32(arg3));
            }
            auto* result = exe::function_5D4E70(bad_alloc_std);
            auto* lobbyMapEntry_42 = self->lobbyMapEntry_4.get();
            lobbyMapEntry2.field_24.field_0 = 0;
            auto* result2 = exe::function_5E09A0(self, exe::function_5DF0F0(lobbyMapEntry_42, lobbyMapEntry, result, self, result, at<s32>(&lobbyMapEntry2.field_24, 0)), arg3, &lobbyMapEntry2);
            auto* lobbyMapEntry_83 = self->lobbyMapEntry_8.get();
            lobbyMapEntry2.field_24.field_0 = 0;
            exe::function_5DF0F0(lobbyMapEntry, lobbyMapEntry_83, result2, self, result2, at<s32>(&lobbyMapEntry2.field_24, 0));
            auto* lobbyMapEntry_43 = self->lobbyMapEntry_4.get();
            s32 value14{};
            if (!lobbyMapEntry_43) {
                value14 = 0;
            }
            else {
                const s32 value15 = s32(self->lobbyMapEntry_8.address - addressOf(lobbyMapEntry_43)) / 36;
                value14 = value15;
            }
            const s32 value16 = s32(arg3) + value14;
            if (lobbyMapEntry_43) {
                exe::function_5E09E0(lobbyMapEntry_43, self->lobbyMapEntry_8);
                exe::free(self->lobbyMapEntry_4);
            }
            self->lobbyMapEntry_C.address = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 36));
            self->lobbyMapEntry_8.address = addressOf(advance(result, value16 * 36));
            self->lobbyMapEntry_4.address = addressOf(result);
        }
    }
    exe::LobbyMapEntry_Destruct(&lobbyMapEntry2);
}

// 5E10A0
s32 MultiGameLobbyScreen_GetScreenId() {
    return 22;
}

// 5E10C0
// to be polished: plain form, because: plain form asked for
void enter_5E10C0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = esi;
    esi = ecx;
    ecx = esi - 0xC;
    enter(c, entry - 4, game::exe::fn::network::BSP_MultiGameLobbyScreen_BuildMapPreview, game::exe::fn::network::BSP_MultiGameLobbyScreen_OnLayoutChanged + 0xB);  // MultiGameLobbyScreen_BuildMapPreview
    ecx = esi + 0x14C;
    enter(c, entry - 4, game::exe::fn::screen::recaptureScroller, game::exe::fn::network::BSP_MultiGameLobbyScreen_OnLayoutChanged + 0x16);  // GuiScroller_RecaptureBasePositions
    ecx = esi + 0xC0;
    enter(c, entry - 4, game::exe::fn::screen::recaptureScroller, game::exe::fn::network::BSP_MultiGameLobbyScreen_OnLayoutChanged + 0x21);  // GuiScroller_RecaptureBasePositions
    ecx = esi + 0x24;
    esi = word4;
    { leaveTo(c, entry, game::exe::fn::screen::recaptureScroller); return; }  // GuiScroller_RecaptureBasePositions
}

// 5E12A0
// to polish: 71 places without a name
void MultiGameLobby_LoadWeatherTable(MultiGameLobby* self) {
    struct { String part; u8 rest[184]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 28) = addressOf(self);
    struct { LuaStateOwner part; u8 rest[1224]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_Construct(&luaStateOwner);
    exe::LuaStateOwner_Open(&luaStateOwner, 4);
    string.construct(pointer<char>(kText_SCRIPTS_datatables_Weather_lua));
    exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, &string, 0);
    string.destroy();
    exe::LuaObject_Destruct(advance(&string, 172), exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, advance(&string, 172)), advance(&string, 132), kText_Weathers));
    at<s32>(&string, 16) = 1;
    const bool isNil = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(advance(&string, 132), advance(&string, 36), 1));
    auto* destruct = exe::LuaObject_Destruct(advance(&string, 36), isNil);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    if (!isNil) {
        s32 value = 1;
        s32 string2{};
        SizedStoragePool* singleton{};
        SizedStoragePool* singleton2{};
        LuaObject* append{};
        s32 value2{};
        s32 value3{};
        LuaObject* append2{};
        s32 value4{};
        s32 value5{};
        s32 string3{};
        bool isNil2{};
        bool isNil3{};
        do {
            exe::LuaObject_GetByIndex(advance(&string, 132), advance(&string, 112), value);
            exe::LuaObject_GetByName(advance(&string, 112), advance(&string, 92), kText_UniqueID);
            const bool isNil4 = exe::LuaObject_IsNil(advance(&string, 92));
            if (!isNil4) {
                const s32 integer = exe::LuaObject_GetInteger(advance(&string, 92));
                at<s32>(&string, 44) = 0;
                at<s32>(&string, 48) = 0;
                at<s32>(&string, 52) = 0;
                at<s32>(&string, 60) = 0;
                at<s32>(&string, 64) = 0;
                at<s32>(&string, 68) = 0;
                Object_7* object = pointer<Object_7>(at<s32>(&string, 28) + 736);
                exe::function_5E11F0(object, advance(&string, 36));
                exe::LobbyMapEntry_Destruct(advance(&string, 36));
                const s32 value_4 = object->field_4;
                s32 value6{};
                if (value_4 == 0) {
                    value6 = 0;
                }
                else {
                    const s32 value7 = (object->field_8 - value_4) / 36;
                    value6 = value7;
                }
                const s32 value8 = value6 - 1;
                const s32 value_42 = object->field_4;
                Object_12* object2 = pointer<Object_12>(object->field_4 + value8 * 36);
                object2->field_0 = integer;
                exe::LuaObject_GetByName(advance(&string, 112), advance(&string, 72), kText_SubScenes);
                LuaObject* isNil5 = pointer<LuaObject>(exe::LuaObject_IsNil(advance(&string, 72)));
                if (u8(addressOf(isNil5)) == 0) {
                    const bool isNil6 = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(advance(&string, 72), advance(&string, 36), 1));
                    isNil5 = exe::LuaObject_Destruct(advance(&string, 36), isNil6);
                    if (!isNil6) {
                        at<s32>(&string, 32) = addressOf(&object2->field_4);
                        string.length = addressOf(&object2->field_14);
                        s32 value9 = 1;
                        do {
                            exe::LuaObject_GetByIndex(advance(&string, 72), advance(&string, 152), value9);
                            string2 = exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&string, 152), advance(&string, 36), kText_ID));
                            at<s32>(&string, 8) = 0;
                            at<s32>(&string, 12) = 0;
                            exe::NativeString_Resize(advance(&string, 8), s32(std::strlen(as<char>(pointer<void>(string2)))), 1);
                            value4 = at<s32>(&string, 12);
                            value5 = at<s32>(&string, 8);
                            if (value4 != 0) std::memcpy(pointer<void>(value4), pointer<void>(string2), u32(value5 + 1));
                            append2 = exe::STL_CheckedNativeStringVector_Append(at<s32>(&string, 32), advance(&string, 8));
                            if (value4 != 0) {
                                singleton2 = exe::SizedStoragePool_GetSingleton(0);
                                append2 = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, value4, value5 + 1, 1);
                            }
                            exe::LuaObject_Destruct(advance(&string, 36), append2);
                            string3 = exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&string, 152), &luaObject, kText_Text));
                            at<s32>(&string, 20) = 0;
                            at<s32>(&string, 24) = 0;
                            exe::NativeString_Resize(advance(&string, 20), s32(std::strlen(as<char>(pointer<void>(string3)))), 1);
                            value2 = at<s32>(&string, 24);
                            value3 = at<s32>(&string, 20);
                            if (value2 != 0) std::memcpy(pointer<void>(value2), pointer<void>(string3), u32(value3 + 1));
                            append = exe::STL_CheckedNativeStringVector_Append(string.length, advance(&string, 20));
                            if (value2 != 0) {
                                singleton = exe::SizedStoragePool_GetSingleton(0);
                                append = exe::SizedStoragePool_ReturnBlock(singleton, singleton, value2, value3 + 1, 1);
                            }
                            exe::LuaObject_Destruct(advance(&string, 152), exe::LuaObject_Destruct(&luaObject, append));
                            ++value9;
                            isNil2 = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(advance(&string, 72), advance(&string, 36), value9));
                            isNil5 = exe::LuaObject_Destruct(advance(&string, 36), isNil2);
                        } while (!isNil2);
                    }
                }
                exe::LuaObject_Destruct(advance(&string, 112), exe::LuaObject_Destruct(advance(&string, 92), exe::LuaObject_Destruct(advance(&string, 72), isNil5)));
                value = at<s32>(&string, 16);
            }
            else {
                exe::LuaObject_Destruct(advance(&string, 112), exe::LuaObject_Destruct(advance(&string, 92), isNil4));
            }
            ++value;
            at<s32>(&string, 16) = value;
            isNil3 = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(advance(&string, 132), advance(&string, 36), value));
            destruct = exe::LuaObject_Destruct(advance(&string, 36), isNil3);
        } while (!isNil3);
    }
    exe::LuaObject_Destruct(advance(&string, 132), destruct);
    exe::LuaStateOwner_Close(&luaStateOwner);
}

// 5E1820
void MultiGameLobbyScreen_Register(MultiGameLobbyScreen* self) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_FE_lobby));
    self->field_14 = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0);
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_FE_lobby_settings));
    self->field_18 = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string2, 1, 0);
    string2.destroy();
    callVirtual(self, 5 /* OnListSelect */);
    exe::MultiGameLobby_LoadWeatherTable(self);
    self->field_2F4 = -1;
    self->field_2F0 = -1;
    self->field_2FC = -1;
    self->field_2F8 = -1;
    self->field_2C8 = 0;
    self->field_2CC = 0;
    self->field_2C0 = 0;
    self->field_2C4 = 0;
    self->field_2DC = 0;
    self->field_274 = 1;
}

// 5E1990
void* LobbySettings_GetOptionTable() {
    auto* object_16 = g_E198AC.get();
    if (object_16 && object_16->field_5C != 0) {
        const s32 value = object_16->field_5C + 36;
        auto* result = exe::function_4B4E60(value, exe::MenuRecords_FindForEntryKind(g_E19594));
        if (result->field_424 != 0) return &result->field_428;
    }
    return pointer<void>(exe::MultiLobbyOptionRegistry_GetSingleton(0) + 40);
}

// 5E19E0
// to polish: 2 places without a name
GuiListbox* MultiGameLobbyScreen_ShowSelectionHint(MultiGameLobbyScreen* self, u32, GuiListbox* guiListbox) {
    auto* guiListbox_220 = self->guiListbox_220.get();
    if ((guiListbox_220->field_85 != 0 && guiListbox != guiListbox_220) || guiListbox == self->guiListbox_8C.get() || guiListbox != guiListbox_220) {
        return guiListbox_220;
    }
    auto* selectedIndex = exe::GuiListbox_GetSelectedIndex(guiListbox);
    self->guiListbox_26C.address = addressOf(selectedIndex);
    if (selectedIndex == pointer<GuiListbox>(0xFFFFFFFF)) return selectedIndex;
    MultiLobbyOptionRegistry* multiLobbyOptionRegistry = pointer<MultiLobbyOptionRegistry>(at<s32>(self, s32(addressOf(selectedIndex)) * 4 + 436));
    String string2{};
    string2.length = addressOf(multiLobbyOptionRegistry);
    String string{};
    if (multiLobbyOptionRegistry != pointer<MultiLobbyOptionRegistry>(0x1)) {
        s32 result2{};
        if (multiLobbyOptionRegistry == pointer<MultiLobbyOptionRegistry>(0xD)) {
            result2 = kText_FE_multi_weather_desc;
        }
        else if (multiLobbyOptionRegistry == pointer<MultiLobbyOptionRegistry>(0x8) && g_E19564 <= 3u) {
            result2 = kText_FE_multi_victorypointlimit_desc;
        }
        else {
            auto* entry_E1955C = table_E1955C[s32(addressOf(multiLobbyOptionRegistry))].get();
            string.length = addressOf(entry_E1955C);
            auto* result = exe::function_5732C0(exe::function_575E80(exe::MultiLobbyOptionRegistry_GetSingleton(entry_E1955C) + 52, &string2), &string);
            result2 = *result;
        }
        auto* setLocalisedCString = exe::GuiText_SetLocalisedCString(self->guiText_224, 0, result2, 1);
        return setLocalisedCString;
    }
    exe::NativeString_CopyConstruct(&string2, exe::function_5D86B0() + 152);
    const u32 global_E19564 = g_E19564;
    if (global_E19564 > 3u) {
        const s32 value = global_E19564 - 4;
        switch (value) {
        case 0: {
            exe::NativeString_AssignCString(&string2, kText_mp_hint_duel_desc_map);
            exe::GuiText_SetLocalisedSource(self->guiText_224, 0, &string2, 1);
            return exe::NativeString_DestroyStorage(&string2);
        }
        case 1: {
            exe::NativeString_Assign(&string, kText_escort_desc_map);
            break;
        }
        case 2: {
            exe::NativeString_Assign(&string, kText_siege_desc_map);
            break;
        }
        case 3: {
            exe::NativeString_Assign(&string, kText_comp_desc_map);
            break;
        }
        default: {
            exe::GuiText_SetLocalisedSource(self->guiText_224, 0, &string2, 1);
            return exe::NativeString_DestroyStorage(&string2);
        }
        }
        exe::NativeString_Append(&string2, &string);
        exe::NativeString_DestroyStorage(&string);
        exe::GuiText_SetLocalisedSource(self->guiText_224, 0, &string2, 1);
        return exe::NativeString_DestroyStorage(&string2);
    }
    const s32 global_E19568 = g_E19568;
    switch (global_E19568) {
    case 0: case 1: case 2: case 3: {
        exe::NativeString_AssignCString(&string2, kText_mp_hint_ic_desc_map);
        exe::GuiText_SetLocalisedSource(self->guiText_224, 0, &string2, 1);
        return exe::NativeString_DestroyStorage(&string2);
    }
    default: {
        exe::GuiText_SetLocalisedSource(self->guiText_224, 0, &string2, 1);
        return exe::NativeString_DestroyStorage(&string2);
    }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_5DF400), "auto_network", "function_5DF400", GAME_REGISTERS(function_5DF400)},
    {EXE_ROW(fn::network::fn_5E09A0), "auto_network", "function_5E09A0", GAME_MEMBER(function_5E09A0)},
    {EXE_ROW(fn::network::fn_5E09E0), "auto_network", "function_5E09E0", GAME_STDCALL(function_5E09E0)},
    {EXE_ROW(fn::network::thunk_STL_Vector_TidyDestroy), "auto_network", "thunk_STL_Vector_TidyDestroy", GAME_MEMBER(thunk_STL_Vector_TidyDestroy)},
    {EXE_ROW(fn::network::function_5E0AD0), "auto_network", "function_5E0AD0", GAME_MEMBER(function_5E0AD0)},
    {EXE_ROW(fn::network::MultiGameLobbyScreen_GetScreenId), "auto_network", "MultiGameLobbyScreen_GetScreenId", GAME_STDCALL(MultiGameLobbyScreen_GetScreenId)},
    {s32(game::exe::fn::network::BSP_MultiGameLobbyScreen_OnLayoutChanged), "auto_network", "MultiGameLobbyScreen_OnLayoutChanged", enter_5E10C0},
    {EXE_ROW(fn::ocean::BSP_MultiGameLobby_LoadWeatherTable), "auto_network", "MultiGameLobby_LoadWeatherTable", GAME_MEMBER(MultiGameLobby_LoadWeatherTable)},
    {EXE_ROW(fn::network::MultiGameLobbyScreen_Register), "auto_network", "MultiGameLobbyScreen_Register", GAME_MEMBER(MultiGameLobbyScreen_Register)},
    {EXE_ROW(fn::network::BSP_LobbySettings_GetOptionTable), "auto_network", "LobbySettings_GetOptionTable", GAME_STDCALL(LobbySettings_GetOptionTable)},
    {EXE_ROW(fn::network::MultiGameLobbyScreen_ShowSelectionHint), "auto_network", "MultiGameLobbyScreen_ShowSelectionHint", GAME_MEMBER(MultiGameLobbyScreen_ShowSelectionHint)},
};
extern "C" const x32::Fn k3a_005DF400 = GAME_REGISTERS(function_5DF400); extern "C" void k3_005DF400(x32::Cpu& c) { k3a_005DF400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005E09A0 = GAME_MEMBER(function_5E09A0); extern "C" void k3_005E09A0(x32::Cpu& c) { k3a_005E09A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005E09E0 = GAME_STDCALL(function_5E09E0); extern "C" void k3_005E09E0(x32::Cpu& c) { k3a_005E09E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005E12A0 = GAME_MEMBER(MultiGameLobby_LoadWeatherTable); extern "C" void k3_005E12A0(x32::Cpu& c) { k3a_005E12A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005E1990 = GAME_STDCALL(LobbySettings_GetOptionTable); extern "C" void k3_005E1990(x32::Cpu& c) { k3a_005E1990(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
