// xnetworka46930e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka46930e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetworka46930e {
namespace {
// A46930
// to polish: block left with break
void XLiveSystem_JoinPlayer(XLiveSystem* self, Object_12* object, s32 arg2) {
    Object_14 local{};
    local.xLiveSystem_0.address = addressOf(self);
    const s32 result = callVirtual<s32>(self, 103 /* IsSystemLinkMode */);
    auto* length_error_std = &self->field_168;
    auto* child_4 = length_error_std->field_4.get();
    auto* child_0 = child_4->field_0.get();
    u32 value = u8(result) * 0x1000000 & 0xFF00FFFFu;
    local.field_C.address = addressOf(child_4);
    bool leave = false;
    s32 value_1C{};
    Object_16* object2{};
    bool leave2{};
    Object_13* object3{};
    for (;;) {
        if (child_0 == local.field_C.get()) {
            leave = true;
            break;
        }
        if (u8(value >> 16) != 0) break;
        do {
            leave2 = false;
            if (value >> 24 != 0u && child_0->xLiveSystem_8.get() == object->xLiveSystem_0.get() && child_0->field_C == object->field_4) {
                value_1C = object->field_1C;
                object2 = &child_0->field_10;
                object3 = object->field_20 < 16u ? &object->field_C : object->field_C.field_0.get();
                if (exe::STL_LegacySboString_CompareSubstring(object2, 0, object2->field_14, object3, value_1C) == 0) break;
            }
            if (child_0->xLiveSystem_8.get() != object->xLiveSystem_0.get() || child_0->field_C != object->field_4) leave2 = true;
        } while (false);
        if (!leave2) value = (value & 0xFF00FFFFu) | 0x10000u;
        child_0 = child_0->field_0.get();
    }
    XLiveSystem* xLiveSystem_0{};
    if (!leave) {
        xLiveSystem_0 = local.xLiveSystem_0.get();
        if (callVirtual<bool>(xLiveSystem_0, 103 /* IsSystemLinkMode */)) return;
    }
    else if (u8(value >> 16) == 0) {
        auto* child_42 = length_error_std->field_4.get();
        auto* result2 = exe::function_A456D0(child_42, child_42->field_4, object);
        exe::function_A45150(length_error_std, 1);
        auto* xLiveSystem_02 = local.xLiveSystem_0.get();
        child_42->field_4.address = addressOf(result2);
        (*result2->field_4.get()).address = addressOf(result2);
        exe::XLiveSystem_RefreshFriends(xLiveSystem_02);
        xLiveSystem_0 = local.xLiveSystem_0.get();
        if (callVirtual<bool>(xLiveSystem_0, 103 /* IsSystemLinkMode */)) return;
    }
    else {
        xLiveSystem_0 = local.xLiveSystem_0.get();
        if (callVirtual<bool>(xLiveSystem_0, 103 /* IsSystemLinkMode */)) return;
    }
    auto* xLiveSystem_03 = object->xLiveSystem_0.get();
    const u32 value_4 = object->field_4;
    const u64 activeXuid = exe::XenonSystemManager_GetActiveXuid(g_F8ABE8);
    const bool yes = (addressOf(xLiveSystem_03) == u32(activeXuid) && value_4 == u32(activeXuid >> 32)) || (addressOf(xLiveSystem_03) | value_4) == 0u;
    auto* object_18 = g_E188A8.get();
    local.xLiveSystem_0.address = addressOf(xLiveSystem_03);
    local.field_4 = value_4;
    if (object_18->field_2078 == 0) {
        if (!yes) {
            exe::cNetworkClient_JoinRemotePlayer(object_18->field_207C + 200, &local, arg2);
        }
        else {
            exe::cNetworkClient_JoinLocalPlayer(object_18->field_207C + 200, arg2);
        }
    }
    else if (!yes) exe::XLiveSession_JoinRemotePlayer(&xLiveSystem_0->field_2098, &local, arg2);
    auto* xenonSystemManager = g_F8ABE8.get();
    if (exe::XenonSystemManager_HasSelectedUser(xenonSystemManager) && exe::XenonSystemManager_GetSelectedSignInState(xenonSystemManager) == 2) {
        const u64 activeXuid2 = exe::XenonSystemManager_GetActiveXuid(g_F8ABE8);
        if (activeXuid2 != at<u64>(&local, 0)) return;
        exe::XLiveSystem_RequestDownloadStorage(g_F8ABE8);
    }
}

// A46B80
Object_21* function_A46B80(Object_21* self, s32 zero) {
    self->field_8 = 0;
    struct { Object_22 part; u8 rest[4]; } local_{};
    Object_22& local = local_.part;
    local.field_20 = 15u;
    local.field_1C = 0;
    local.field_C = 0;
    self->field_4 = exe::function_A43D60();
    exe::function_A46760(self, zero, &local);
    if (local.field_20 >= 16u) exe::free(at<s32>(&local, 12));
    return self;
}

// A46C30
s32 function_A46C30(s32 value, s32 extra, s32 arg1) {
    const s32 value2 = (extra - value) / 80;
    s32 value3 = value2;
    Object_23 local{};
    if (value3 <= 32) {
        if (value3 <= 1) return value3;
    }
    else {
        bool leave = false;
        do {
            if (arg1 <= 0) {
                leave = true;
                break;
            }
            exe::function_A45840(&local, value, extra);
            const s32 value_4 = local.field_4;
            const s32 value4 = arg1 - (arg1 >> 31) >> 1;
            arg1 = value4 + (value4 - (value4 >> 31) >> 1);
            const s32 value5 = (extra - value_4) / 80;
            const s32 value6 = (local.field_0 - value) / 80;
            if (value6 >= value5) {
                exe::function_A46C30(value_4, extra, arg1);
                extra = local.field_0;
            }
            else {
                exe::function_A46C30(value, local.field_0, arg1);
                value = value_4;
            }
            const s32 value7 = (extra - value) / 80;
            value3 = value7;
        } while (value3 > 32);
        if (!leave) {
            if (value3 <= 1) return value3;
        }
        else {
            if (value3 > 32) {
                const s32 value8 = (extra - value) / 80;
                if (value8 > 1) exe::function_A453C0(value, extra, 0, 0);
                return exe::function_A460E0(value, extra);
            }
            if (value3 <= 1) return value3;
        }
    }
    const s32 result = exe::function_A459D0(value, extra, 0);
    return result;
}

// A46D60
// to polish: 4 places without a name
void XLiveSystem_LeaveSession(XLiveSystem* self) {
    if (self->field_ED != 0) {
        callVirtual(self, 35 /* CancelSessionSearch */);
        const s32 value_1AC0 = self->field_1AC0;
        auto* xLiveMatchmaking = &self->field_184;
        if (value_1AC0 == 1 || value_1AC0 == 2) exe::XLiveMatchmaking_Reset(xLiveMatchmaking);
        if (self->field_EF != 0) {
            const s32 value_1B74 = self->field_1B74;
            auto* xLiveHostQos = &self->field_1AE8;
            if (value_1B74 == 1 || value_1B74 == 2) exe::XLiveHostQos_Cancel(xLiveHostQos);
        }
    }
    const s32 value_21F0 = self->field_21F0;
    if (value_21F0 == 4 || value_21F0 == 2) callVirtual(self, 92 /* DeleteSession */, {0});
    exe::STL_List_ClearStrings(&self->field_100);
    exe::STL_List_ClearStrings(&self->field_10C);
    auto* object = &self->field_174;
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        auto* sessionRecord_4 = object->sessionRecord_4.get();
        if (!sessionRecord_4) break;
        const u32 value3 = s32(object->sessionRecord_8.address - addressOf(sessionRecord_4)) / 160;
        if (value >= value3) break;
        auto* sessionRecord_42 = object->sessionRecord_4.get();
        Object_25* object2 = pointer<Object_25>(at<s32>(object->sessionRecord_4, value2));
        if (object2) callVirtual(object2, 0, {1});
        ++value;
        value2 += 160;
    }
    auto* sessionRecord_8 = object->sessionRecord_8.get();
    auto* sessionRecord_43 = object->sessionRecord_4.get();
    if (sessionRecord_43 == sessionRecord_8) return;
    auto* sessionRecord_82 = object->sessionRecord_8.get();
    const s32 value4 = s32(addressOf(sessionRecord_82) - addressOf(sessionRecord_8)) / 160;
    auto* sessionRecord = advance(sessionRecord_43, value4 * 160);
    if (sessionRecord_8 != sessionRecord_82) {
        sessionRecord_43 = pointer<SessionRecord>(s32(addressOf(sessionRecord_43) - addressOf(sessionRecord_8)));
        do {
            exe::SessionRecord_Assign(advance(sessionRecord_43, s32(addressOf(sessionRecord_8))), sessionRecord_8);
            sessionRecord_8 = advance(sessionRecord_8, 160);
        } while (sessionRecord_8 != sessionRecord_82);
    }
    exe::SessionRecord_DestroyRange(sessionRecord, object->sessionRecord_8, object, sessionRecord_43);
    object->sessionRecord_8.address = addressOf(sessionRecord);
}

// A46EE0
bool XLiveSystem_Shutdown(XLiveSystem* self) {
    if (self->field_EC == 0) {
        self->field_2210 = 0;
        return false;
    }
    exe::XLiveSystem_LeaveSession(self);
    const s32 xOnlineCleanup = exe::XOnlineCleanup();
    self->field_2210 = 0;
    if (xOnlineCleanup < 0) return false;
    self->field_EC = 0;
    return true;
}

// A46F30
bool XLiveSystem_LeaveSessionIfPlayersListed(XLiveSystem* self) {
    if (!callVirtual<bool>(self, 16 /* HasPlayers */) && !callVirtual<bool>(self, 17 /* Copy */)) return false;
    exe::XLiveSystem_LeaveSession(self);
    return true;
}

// A46F60
u8 XLiveSystem_BeginSessionSearch(XLiveSystem* self, Object_26* object) {
    u32 local[2]{};
    s32 value{};
    if (self->field_ED == 0) {
        self->field_EE = 0;
        auto* object2 = &self->field_174;
        u32 value2 = 0u;
        s32 value3 = 0;
        for (;;) {
            auto* sessionRecord_4 = object2->sessionRecord_4.get();
            if (!sessionRecord_4) break;
            const u32 value4 = s32(object2->sessionRecord_8.address - addressOf(sessionRecord_4)) / 160;
            if (value2 >= value4) break;
            auto* sessionRecord_42 = object2->sessionRecord_4.get();
            Object_25* object3 = pointer<Object_25>(at<s32>(object2->sessionRecord_4, value3));
            if (object3) callVirtual(object3, 0, {1});
            ++value2;
            value3 += 160;
        }
        auto* sessionRecord_8 = object2->sessionRecord_8.get();
        auto* sessionRecord_43 = object2->sessionRecord_4.get();
        exe::function_573490(object2, local, object2, sessionRecord_43, object2, sessionRecord_8);
        const s32 value5 = u8(callVirtual<s32>(self, 103 /* IsSystemLinkMode */));
        if (callVirtual<bool>(self, 16 /* HasPlayers */) && u8(value5) == 0) {
            s32 beginSearch{};
            if (object->field_1 == u8(value5)) {
                self->field_EF = 0;
                if (object->field_2 == 0) {
                    self->field_F0 = 0;
                    s32 value_24{};
                    s32 value6{};
                    if (object->field_20 == 0) {
                        value6 = 0x7fffffff;
                        value_24 = -1;
                    }
                    else {
                        value_24 = object->field_24;
                        value6 = 0;
                    }
                    s32 value_1C{};
                    s32 value7{};
                    if (object->field_18 == 0) {
                        value7 = 0x7fffffff;
                        value_1C = -1;
                    }
                    else {
                        value_1C = object->field_1C;
                        value7 = 0;
                    }
                    const s32 value_28 = object->field_28;
                    const s32 value_30 = object->field_30;
                    auto* xLiveMatchmaking = &self->field_184;
                    beginSearch = exe::XLiveMatchmaking_BeginSearch(xLiveMatchmaking, value_30, 0, object->field_2C, 0, value_28, 0, value_24, value6, value_1C, value7, -1, 0x7fffffff);
                }
                else {
                    self->field_F0 = 1;
                    beginSearch = exe::XLiveMatchmaking_BeginSearch20(&self->field_184, object->field_10, object->field_14);
                }
            }
            else {
                self->field_EF = 1;
                self->field_F0 = u8(value5);
                beginSearch = exe::XLiveHostQos_FinishIfComplete(&self->field_1AE8, object->field_8, object->field_C);
            }
            if (beginSearch < 0) {
                self->lastError = beginSearch;
                self->field_1BD5 = 0;
                return 0;
            }
        }
        else {
            exe::function_76A6F0(self->field_2210 + 7920, 0, 0);
        }
        self->field_ED = 1;
        value = 1;
    }
    else {
        value = 0;
    }
    return u8(value);
}

// A47130
void XLiveSystem_AddLocalPlayerRecord(XLiveSystem* self) {
    struct { CharacterString part; u8 rest[4]; } characterString_{};
    CharacterString& characterString = characterString_.part;
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    characterString.field_2C = 0;
    characterString.field_30 = 0;
    characterString.field_38 = 0;
    characterString.field_39 = 0;
    characterString.field_3A = 1;
    characterString.field_3B = 0;
    characterString.field_30 = u8(exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8));
    characterString.field_34 = 0;
    const s32 selectedUsername = exe::XenonSystemManager_GetSelectedUsername(g_F8ABE8);
    exe::CharacterString_AssignCounted(&characterString, selectedUsername, s32(std::strlen(as<char>(pointer<void>(selectedUsername)))));
    const u64 activeXuid = exe::XenonSystemManager_GetActiveXuid(g_F8ABE8);
    auto* length_error_std = &self->field_100;
    auto* child_4 = length_error_std->field_4.get();
    characterString.field_20 = activeXuid;
    auto* result = exe::function_A45F70(child_4, child_4->field_4, &characterString);
    exe::function_A450B0(length_error_std, 1);
    child_4->field_4.address = addressOf(result);
    (*result->field_4.get()).address = addressOf(result);
    if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
}

// A47220
void XLiveSystem_AddLanLocalPlayer(XLiveSystem* self, s32 arg1) {
    if (self->field_114 == 0) {
        struct { CharacterString part; u8 rest[4]; } characterString_{};
        CharacterString& characterString = characterString_.part;
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        characterString.field_39 = 0;
        characterString.field_3A = 1;
        characterString.field_3B = 0;
        auto* object_18 = g_E188A8.get();
        const s32 value = u8(arg1);
        auto* object = &object_18->field_6A0;
        characterString.field_30 = u8(value);
        characterString.field_2C = 0;
        characterString.field_38 = 0;
        if (object->field_0 == 0) object = &object_18->field_68C;
        s32 value_4 = object->field_4;
        if (value_4 == 0) value_4 = game::exe::var::data::data_F8AC01;
        exe::CharacterString_AssignCounted(&characterString, value_4, s32(std::strlen(as<char>(pointer<void>(value_4)))));
        characterString.field_3A = 1;
        Object_28 local{};
        while (exe::function_A4D4D0(&local) == 0) {}
        part<s32>(characterString.field_20, 0) = local.field_A;
        part<u16>(characterString.field_20, 4) = local.field_E;
        part<u8>(characterString.field_20, 6) = u8(value);
        self->items_1D4C[characterString.field_30] = characterString.field_3A;
        auto* child_4 = self->field_10C.field_4.get();
        auto* result = exe::function_A45F70(child_4, child_4->field_4, &characterString);
        exe::function_A450B0(&self->field_10C, 1);
        child_4->field_4.address = addressOf(result);
        (*result->field_4.get()).address = addressOf(result);
        if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
    }
}

// A47560
void function_A47560(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    const s32 value = (arg4 - arg2) / 80;
    exe::function_A46C30(arg2, arg4, value);
}

// A475A0
void XLiveSystem_Destruct(XLiveSystem* self) {
    self->table = kTable_XLiveSystem;
    if (self->field_EC != 0) exe::XLiveSystem_Shutdown(self);
    exe::function_4C1F70(&self->field_2200);
    exe::XLiveSession_TerminateXNet_Thunk(&self->field_2098);
    exe::destroyArray(&self->field_2064, 12, 4, kFunction_A44340);
    exe::destroyArray(&self->field_1FFC, 24, 4, kFunction_XLiveTaskStubPair_Destruct);
    exe::destroyArray(&self->field_1F3C, 12, 16, kFunction_thunk_BSP_GameParticipantPairs_DestroyStorage);
    const s32 value_4 = self->field_1F1C.field_4;
    auto* object = &self->field_1F1C;
    if (value_4 != 0) {
        exe::STL_StringRange_Destroy_1C(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    exe::destroyArray(&self->field_1D5C, 28, 16, kFunction_LegacySboString_Destroy);
    exe::XLiveVoice_Destroy(&self->field_1C24);
    const s32 value_1BEC = self->field_1BEC;
    if (value_1BEC != 0) exe::free(value_1BEC);
    self->field_1BEC = 0;
    self->field_1BF0 = 0;
    self->field_1BF4 = 0;
    exe::destroyArray(&self->field_1BC4, 4, 4, kFunction_A43030);
    exe::destroyArray(&self->field_1BB4, 4, 4, kFunction_A43030);
    exe::destroyArray(&self->field_1BA4, 4, 4, kFunction_A43030);
    self->field_1BA0 = kTable_XLiveTaskStubPair;
    exe::function_A48F00();
    self->field_1B9C = kTable_XLiveTaskStubPair;
    exe::function_A48F00();
    exe::XLiveHostQos_Cancel_Copy(&self->field_1AE8);
    exe::XLiveMatchmaking_Reset_Copy(&self->field_184);
    auto* sessionRecord_4 = self->field_174.sessionRecord_4.get();
    auto* object2 = &self->field_174;
    if (sessionRecord_4) {
        exe::SessionRecord_DestroyRange(sessionRecord_4, object2->sessionRecord_8, object2, self);
        exe::free(object2->sessionRecord_4);
    }
    object2->sessionRecord_4.address = 0;
    object2->sessionRecord_8.address = 0;
    object2->field_C = 0;
    auto* length_error_std = &self->field_168;
    exe::function_A45510(length_error_std);
    exe::free(length_error_std->field_4);
    length_error_std->field_4.address = 0;
    if (self->field_140 >= 16u) exe::free(self->field_12C);
    auto* object3 = &self->field_118;
    self->field_140 = 15u;
    self->field_13C = 0;
    part<u8>(self->field_12C, 0) = 0;
    exe::STL_List_ClearStrings(object3);
    exe::free(object3->field_4);
    object3->field_4 = 0;
    auto* length_error_std2 = &self->field_10C;
    exe::STL_List_ClearStrings(length_error_std2);
    exe::free(length_error_std2->field_4);
    length_error_std2->field_4.address = 0;
    auto* length_error_std3 = &self->field_100;
    exe::STL_List_ClearStrings(length_error_std3);
    exe::free(length_error_std3->field_4);
    length_error_std3->field_4.address = 0;
    auto* object4 = &self->field_F4;
    exe::STL_List_ClearStrings(object4);
    exe::free(object4->field_4);
    object4->field_4 = 0;
    exe::GameParticipantPairs_DestroyStorage(&self->field_DC);
    exe::XLiveStatsBlock_Destruct(self);
}

// A47890
u8 XLiveSystem_IsOnlineStarted(XLiveSystem* self) {
    return self->field_EC;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::XLiveSystem_JoinPlayer), "auto_network", "XLiveSystem_JoinPlayer", GAME_MEMBER(XLiveSystem_JoinPlayer)},
    {EXE_ROW(fn::network::fn_A46B80), "auto_network", "function_A46B80", GAME_MEMBER(function_A46B80)},
    {EXE_ROW(fn::network::fn_A46C30), "auto_network", "function_A46C30", GAME_REGISTERS(function_A46C30)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_LeaveSession), "auto_network", "XLiveSystem_LeaveSession", GAME_MEMBER(XLiveSystem_LeaveSession)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_Shutdown), "auto_network", "XLiveSystem_Shutdown", GAME_MEMBER(XLiveSystem_Shutdown)},
    {EXE_ROW(fn::network::XLiveSystem_LeaveSessionIfPlayersListed), "auto_network", "XLiveSystem_LeaveSessionIfPlayersListed", GAME_MEMBER(XLiveSystem_LeaveSessionIfPlayersListed)},
    {EXE_ROW(fn::network::XLiveSystem_BeginSessionSearch), "auto_network", "XLiveSystem_BeginSessionSearch", GAME_MEMBER(XLiveSystem_BeginSessionSearch)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_AddLocalPlayerRecord), "auto_network", "XLiveSystem_AddLocalPlayerRecord", GAME_MEMBER(XLiveSystem_AddLocalPlayerRecord)},
    {EXE_ROW(fn::network::XLiveSystem_AddLanLocalPlayer), "auto_network", "XLiveSystem_AddLanLocalPlayer", GAME_MEMBER(XLiveSystem_AddLanLocalPlayer)},
    {EXE_ROW(fn::network::fn_A47560), "auto_network", "function_A47560", GAME_STDCALL(function_A47560)},
    {EXE_ROW(fn::network::XLiveSystem_Destruct), "auto_network", "XLiveSystem_Destruct", GAME_MEMBER(XLiveSystem_Destruct)},
    {EXE_ROW(fn::network::XLiveSystem_IsOnlineStarted), "auto_network", "XLiveSystem_IsOnlineStarted", GAME_MEMBER(XLiveSystem_IsOnlineStarted)},
};
extern "C" const x32::Fn k3a_00A46B80 = GAME_MEMBER(function_A46B80); extern "C" void k3_00A46B80(x32::Cpu& c) { k3a_00A46B80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A46C30 = GAME_REGISTERS(function_A46C30); extern "C" void k3_00A46C30(x32::Cpu& c) { k3a_00A46C30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A46D60 = GAME_MEMBER(XLiveSystem_LeaveSession); extern "C" void k3_00A46D60(x32::Cpu& c) { k3a_00A46D60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A46EE0 = GAME_MEMBER(XLiveSystem_Shutdown); extern "C" void k3_00A46EE0(x32::Cpu& c) { k3a_00A46EE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A47130 = GAME_MEMBER(XLiveSystem_AddLocalPlayerRecord); extern "C" void k3_00A47130(x32::Cpu& c) { k3a_00A47130(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A47560 = GAME_STDCALL(function_A47560); extern "C" void k3_00A47560(x32::Cpu& c) { k3a_00A47560(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
