// xnetworka45d90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka45d90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetworka45d90e {
namespace {
// A45D90
void XLiveSystem_ClearList168(XLiveSystem* self) {
    auto* object = &self->field_168;
    auto* child_4 = object->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    object->field_8 = 0;
    if (child_0 != object->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            if (child_0->field_28 >= 16u) exe::free(child_0->field_14);
            child_0->field_28 = 15u;
            child_0->field_24 = 0;
            part<u8>(child_0->field_14, 0) = 0;
            exe::free(child_0);
            if (child_02 == object->field_4.get()) break;
            child_0 = child_02;
        }
    }
}

// A45E70
void function_A45E70(Object_2* self, Object_10* xuid) {
    const u32 value_4 = xuid->field_4;
    Object_11 local{};
    local.field_8 = xuid->field_0;
    local.field_C = value_4;
    struct { LegacySboString part; u8 rest[4]; } legacySboString_{};
    LegacySboString& legacySboString = legacySboString_.part;
    legacySboString.field_18 = 15u;
    legacySboString.field_14 = 0;
    legacySboString.field_4 = 0;
    exe::LegacySboString_AssignSubstring(&legacySboString, &xuid->field_8, 0, -1);
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    auto* child_02 = self;
    while (child_0 != child_4) {
        if (child_0->field_8 == local.field_8 && child_0->field_C == local.field_C) {
            auto* result = exe::function_A45620(self, &local, child_02, child_0);
            child_02 = result->field_0.get();
            child_0 = result->field_4.get();
        }
        else {
            child_0 = child_0->field_0.get();
        }
    }
    if (legacySboString.field_18 >= 16u) exe::free(at<s32>(&legacySboString, 4));
}

// A45F70
Object_14* function_A45F70(s32 arg1, s32 arg2, s32 arg3) {
    auto* allocate2 = as<Object_14>(allocate(72u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* legacySboStringPair = &allocate2->field_8;
    if (legacySboStringPair) exe::LegacySboStringPair_Construct(legacySboStringPair, arg3);
    return allocate2;
}

// A46010
void function_A46010(Length_error_std* self, u32, Object_17* object, s32 arg3, s32 arg4) {
    for (;;) {
        if (arg3 == 0) return;
        auto* result = exe::function_A456D0(object, object->field_4, arg4);
        exe::function_A45150(self, 1);
        object->field_4.address = addressOf(result);
        --arg3;
        (*result->field_4.get()).address = addressOf(result);
    }
}

// A460E0
s32 function_A460E0(s32 value, s32 extra) {
    const s32 value2 = (extra - value) / 80;
    const s32 value3 = value2;
    if (value3 <= 1) return value3;
    s32 value4 = extra - 80;
    const s32 value5 = 80 - value;
    OnGameStack<XLiveStatRecord, 84> xLiveStatRecord_;
    XLiveStatRecord& xLiveStatRecord = *xLiveStatRecord_.get();
    for (;;) {
        xLiveStatRecord.field_50 = 0;
        exe::XLiveStatRecord_CopyConstruct(&xLiveStatRecord, value4);
        exe::function_A44E20_placed(value, value4, value4, &xLiveStatRecord);
        value4 -= 80;
        const s32 value6 = (value5 + value4) / 80;
        const s32 value7 = value6;
        if (value7 <= 1) return value7;
    }
}

// A46150
StatsListMessage* StatsListMessage_Construct(StatsListMessage* self, Object_21* object) {
    exe::SessionMessage_ConstructBase(self, 228);
    self->field_4 = 1;
    auto* length_error_std = &self->field_1C;
    self->field_0 = kText_bL;
    length_error_std->field_4.address = addressOf(exe::function_4C1F50());
    length_error_std->field_8 = 0;
    self->field_18 = 3;
    auto* child_0 = object->field_4->field_0.get();
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (child_0 == child_4) return self;
        auto* child_42 = length_error_std->field_4.get();
        auto* result = exe::function_4C6090(child_42, child_42->field_4, &child_0->field_8);
        exe::function_4CF800(length_error_std, 1);
        child_42->field_4.address = addressOf(result);
        (*result->field_4.get()).address = addressOf(result);
        child_0 = child_0->field_0.get();
    }
}

// A46240
bool XLiveSystem_StopVoice(XLiveSystem* self) {
    if (self->field_1D28 != 0) exe::XLiveVoice_Shutdown(&self->field_1C24);
    exe::STL_List_ClearStrings(&self->field_10C);
    return true;
}

// A46270
Object_26* XLiveSystem_RemovePlayer(XLiveSystem* self, Object_10* object) {
    exe::function_A45E70(&self->field_168, object);
    const u32 value_0 = object->field_0;
    const u32 value_4 = object->field_4;
    Object_25 local{};
    local.field_0 = value_0;
    local.field_8 = value_0;
    local.field_4 = value_4;
    local.field_C = value_4;
    exe::function_A443E0(&self->field_DC, &local.field_8);
    auto* result = callVirtual<Object_26*>(self, 103 /* IsSystemLinkMode */);
    if (u8(addressOf(result)) != 0) return result;
    const u64 activeXuid = exe::XenonSystemManager_GetActiveXuid(g_F8ABE8);
    const u32 value_02 = local.field_0;
    const u32 value_42 = local.field_4;
    const bool yes = (value_02 == u32(activeXuid) && value_42 == u32(activeXuid >> 32)) || (value_02 | value_42) == 0u;
    auto* object_26 = g_E188A8.get();
    if (object_26->field_2078 == 0) {
        auto* removeRemotePlayer = exe::cNetworkClient_RemoveRemotePlayer(object_26->field_207C + 200, &local);
        return removeRemotePlayer;
    }
    if (yes) return object_26;
    return exe::XLiveSession_RemoveRemotePlayer(&self->field_2098, &local);
}

// A46330
s32 XLiveSystem_SendLocalVoice(XLiveSystem* self) {
    if (!callVirtual<bool>(self, 103 /* IsSystemLinkMode */)) {
        const s32 activeUserSlot = exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8);
        if (self->items_1D4C[activeUserSlot] != 0) {
            auto* xLiveVoice = &self->field_1C24;
            struct { Object_27 part; u8 rest[384]; } local_{};
            Object_27& local = local_.part;
            if (exe::XLiveVoice_IsLocalTalking(xLiveVoice) != 0 && u16(exe::XLiveVoice_GetLocalChatData(xLiveVoice, as<Object_28>(local.items_4), 400, &local)) != 0) {
                auto* object = &self->field_1BE8;
                auto* object2 = as<Object_28>(local.items_4);
                s32 value_0{};
                do {
                    const s32 value_4 = object2->field_4;
                    auto* object3 = as<Object_5>(self->items_1BF8);
                    object3->field_0 = object2->field_0;
                    const s32 value_8 = object2->field_8;
                    object3->field_4 = value_4;
                    object3->field_8 = u16(value_8);
                    exe::function_A45DA0(object, object3);
                    const s32 value_42 = object->field_4;
                    if (value_42 != 0) {
                        const u32 value = (object->field_8 - value_42) / 10;
                        if (value >= 20u) {
                            auto* result = callVirtual<Object_29*>(self, 32 /* GetPlayerList */);
                            auto* child_4 = result->field_4.get();
                            auto* child_42 = (*child_4).get();
                            auto* object4 = &self->field_1BE0;
                            object4->field_0 = child_42->field_28;
                            object4->field_4 = child_42->field_2C;
                            exe::Session_SendLocalVoice(&self->field_2210->field_1EF0, object4, 0);
                            exe::function_42A380(object, 0, 0, 0, 0);
                            self->field_1D48 = 0.0f;
                        }
                    }
                    object2 = advance(object2, 10);
                    value_0 = local.field_0;
                    local.field_0 = value_0 - 1;
                } while (value_0 != 1);
            }
        }
    }
    return 0;
}

// A46480
void XLiveSystem_UpdateFriendsAndVoice(XLiveSystem* self, float dt) {
    const float x = dt + self->field_E8;
    self->field_E8 = x;
    if (x > 5.0f) exe::XLiveSystem_RefreshFriends(self);
    auto* xLiveVoice = &self->field_1C24;
    exe::XLiveVoice_Update(xLiveVoice);
    auto* menuManager = g_E198B4.get();
    s32 value{};
    if (menuManager && (self->field_2210->field_5D4 == 13 || exe::MenuManager_HasScreen(menuManager, 20, 0))) {
        value = 1;
    }
    else {
        value = 0;
    }
    auto* object_26 = g_E188A8.get();
    const u32 value_18EC = object_26->field_18EC;
    if (value_18EC <= 7u && at<s32>(object_26, s32(value_18EC) * 4 + 6348) != 0 && u8(value) != 0) {
        self->field_1D48 += dt;
        exe::XLiveSystem_SendLocalVoice(self);
        if (xLiveVoice->field_0 != 0) {
            const u32 result = callVirtual<u32>(self, 102 /* IsLiveMode */);
            if (u8(result) != 0) {
                auto* xenonSystemManager = g_F8ABE8.get();
                struct { VoiceChangeMessage part; u8 rest[36]; } voiceChangeMessage_{};
                VoiceChangeMessage& voiceChangeMessage = voiceChangeMessage_.part;
                if (self->field_2210->field_1FE4 == 1) {
                    const bool yes = self->field_1C28 != 0;
                    const u64 activeXuid = exe::XenonSystemManager_GetActiveXuid(xenonSystemManager);
                    const s32 construct = exe::VoiceChangeMessage_Construct(&voiceChangeMessage, u32(activeXuid), u32(activeXuid >> 32), yes);
                    exe::function_76A9F0(&self->field_2210->field_1EF0, construct, 0);
                }
                else {
                    const s32 value2 = (result & 0xFFFFFF00u) | (self->field_1C28 != 0);
                    const u64 activeXuid2 = exe::XenonSystemManager_GetActiveXuid(xenonSystemManager);
                    const s32 construct2 = exe::VoiceChangeMessage_Construct(&voiceChangeMessage, u32(activeXuid2), u32(activeXuid2 >> 32), value2);
                    exe::Session_SendMessageToSecondaryFirstPeer(&self->field_2210->field_1EF0, construct2);
                }
                const s32 value_1C28 = self->field_1C28;
                xLiveVoice->field_0 = 0;
                auto* child_2210 = self->field_2210.get();
                child_2210->items_18CC[s32(child_2210->items_18CC[8].address)]->field_89 = value_1C28 != 0;
            }
        }
    }
}

// A46620
void XLiveSystem_ResetVoice(XLiveSystem* self, s32 arg1) {
    if (u8(arg1) != 0) {
        if (self->field_1D28 != 0) exe::XLiveVoice_Shutdown(&self->field_1C24);
        exe::STL_List_ClearStrings(&self->field_10C);
        auto* object = &self->field_1F40;
        u32 value = 0u;
        Object_37* child_03{};
        do {
            auto* child_0 = object->field_0.get();
            auto* child_02 = child_0->field_0.get();
            child_0->field_0.address = addressOf(child_0);
            auto* child_04 = object->field_0.get();
            child_04->field_4.address = addressOf(child_04);
            object->field_4 = 0;
            if (child_02 != object->field_0.get()) {
                for (;;) {
                    child_03 = child_02->field_0.get();
                    exe::free(child_02);
                    if (child_03 == object->field_0.get()) break;
                    child_02 = child_03;
                }
            }
            self->items_1D4C[s32(value)] = 1;
            ++value;
            object = advance(object, 12);
        } while (value < 4u);
    }
    if (self->field_1D28 == 0) {
        exe::XenonSystemManager_HasSelectedUser(g_F8ABE8);
        exe::XLiveVoice_Initialize(&self->field_1C24);
    }
    if (self->field_1D44 != 0) callVirtual(self, 59 /* RefreshTalkerFlags */, {0});
}

// A46760
void function_A46760(Length_error_std* self, s32 arg1, s32 arg2) {
    exe::function_A46010(self, self, self->field_4->field_0, arg1, arg2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::XLiveSystem_ClearList168), "auto_network", "XLiveSystem_ClearList168", GAME_MEMBER(XLiveSystem_ClearList168)},
    {EXE_ROW(fn::network::fn_A45E70), "auto_network", "function_A45E70", GAME_MEMBER(function_A45E70)},
    {EXE_ROW(fn::network::fn_A45F70), "auto_network", "function_A45F70", GAME_STDCALL(function_A45F70)},
    {EXE_ROW(fn::network::fn_A46010), "auto_network", "function_A46010", GAME_MEMBER(function_A46010)},
    {EXE_ROW(fn::network::fn_A460E0), "auto_network", "function_A460E0", GAME_REGISTERS(function_A460E0)},
    {EXE_ROW(fn::other::BSP_StatsListMessage_Construct), "auto_network", "StatsListMessage_Construct", GAME_MEMBER(StatsListMessage_Construct)},
    {EXE_ROW(fn::network::XLiveSystem_StopVoice), "auto_network", "XLiveSystem_StopVoice", GAME_MEMBER(XLiveSystem_StopVoice)},
    {EXE_ROW(fn::network::XLiveSystem_RemovePlayer), "auto_network", "XLiveSystem_RemovePlayer", GAME_MEMBER(XLiveSystem_RemovePlayer)},
    {EXE_ROW(fn::sound::BSP_XLiveSystem_SendLocalVoice), "auto_network", "XLiveSystem_SendLocalVoice", GAME_MEMBER(XLiveSystem_SendLocalVoice)},
    {EXE_ROW(fn::sound::BSP_XLiveSystem_UpdateFriendsAndVoice), "auto_network", "XLiveSystem_UpdateFriendsAndVoice", GAME_MEMBER(XLiveSystem_UpdateFriendsAndVoice)},
    {EXE_ROW(fn::network::XLiveSystem_ResetVoice), "auto_network", "XLiveSystem_ResetVoice", GAME_MEMBER(XLiveSystem_ResetVoice)},
    {EXE_ROW(fn::network::fn_A46760), "auto_network", "function_A46760", GAME_MEMBER(function_A46760)},
};
extern "C" const x32::Fn k3a_00A46330 = GAME_MEMBER(XLiveSystem_SendLocalVoice); extern "C" void k3_00A46330(x32::Cpu& c) { k3a_00A46330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A45E70 = GAME_MEMBER(function_A45E70); extern "C" void k3_00A45E70(x32::Cpu& c) { k3a_00A45E70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A45F70 = GAME_STDCALL(function_A45F70); extern "C" void k3_00A45F70(x32::Cpu& c) { k3a_00A45F70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A46010 = GAME_MEMBER(function_A46010); extern "C" void k3_00A46010(x32::Cpu& c) { k3a_00A46010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A460E0 = GAME_REGISTERS(function_A460E0); extern "C" void k3_00A460E0(x32::Cpu& c) { k3a_00A460E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A46150 = GAME_MEMBER(StatsListMessage_Construct); extern "C" void k3_00A46150(x32::Cpu& c) { k3a_00A46150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A46480 = GAME_MEMBER(XLiveSystem_UpdateFriendsAndVoice); extern "C" void k3_00A46480(x32::Cpu& c) { k3a_00A46480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A46760 = GAME_MEMBER(function_A46760); extern "C" void k3_00A46760(x32::Cpu& c) { k3a_00A46760(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
