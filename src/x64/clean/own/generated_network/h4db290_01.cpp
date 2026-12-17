// by hand: fix_network, 15.12.2026; the judge: weak
#include "h4db290_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h4db290 {
namespace {
// 4DB290
// to polish: 18 places without a name
void Game_PollPlatformSessionEvents(Game* self) {
    auto* xLiveSystem = g_F8ABE8.get();
    exe::XLiveSystem_Pump(xLiveSystem, self);
    if (g_E188AE != 0) exe::Game_SetPausedByPlatform(1);
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    Object_3 local{};
    String string2{};
    String string3{};
    if (exe::XenonSystemManager_IsProfileChangePending(xLiveSystem) && self->state != 2) {
        if (self->field_620 != 0) exe::Game_SetHintPause(self, 0);
        if (self->hudOff != 0) exe::Game_SetSystemPause(self, 0);
        if (self->state == 4) {
            exe::Game_RequestReturnToTitle(self);
        }
        else {
            exe::FrontEnd_TeardownForSession(self);
            exe::Game_LeaveSession(self);
            self->field_2180 = 0;
            exe::Game_OnInitTitle(self);
        }
        exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(&string2, kText_FE_xbox_xsm_profilechanged);
        at<s32>(&string, 8) = 1;
        local.field_4.address = addressOf(&string);
        exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
        auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
        exe::MenuPromptScreen_Raise(singleton, 2, &string2, 2, 0, 0, &string3, 0, 0, string.length, string.characters, at<s32>(&string, 8));
        string2.destroy();
        string3.destroy();
        return;
    }
    if (exe::XenonSystemManager_TakeStorageRemoved(xLiveSystem, 1)) {
        auto* storageOperation = g_109CECC.get();
        if (storageOperation->updateGuard00e194b8 == 0) {
            exe::StorageOperation_ResetAvailability(storageOperation);
            exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
            exe::NativeString_Assign(&string3, kText_FE_xbox_xsm_storageremovedauto);
            at<s32>(&string, 8) = 1;
            local.field_4.address = addressOf(&string);
            exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
            auto* singleton2 = exe::MenuPromptScreen_GetSingleton(0);
            exe::MenuPromptScreen_Raise(singleton2, 0, &string3, 2, 0, 0, &string2, 0, 0, string.length, string.characters, at<s32>(&string, 8));
            string3.destroy();
            string2.destroy();
        }
    }
    if (self->state >= 2 && exe::XenonSystemManager_TakeInviteAccepted(xLiveSystem, 1)) {
        if (self->field_610 == 0 && exe::XenonSystemManager_IsSignedIntoLive(xLiveSystem)) {
            auto* slotForInvitee = exe::XenonSystemManager_FindSlotForInvitee(xLiveSystem);
            if (slotForInvitee == exe::XenonSystemManager_GetActiveUserSlot(xLiveSystem) && self->sessionMode != 0) {
                auto* object = as<Object_8>(advance(exe::XenonSystemManager_GetAcceptedInviteInfo(xLiveSystem), 20));
                auto* currentSessionInfo = exe::XLiveSystem_GetCurrentSessionInfo(g_F8A2FC);
                const s32 value_0 = object->field_0;
                if (value_0 == currentSessionInfo->field_0 && object->field_4 == currentSessionInfo->field_4) return;
            }
        }
        exe::MenuPromptScreen_DismissAll(exe::MenuPromptScreen_GetSingleton(0));
        auto* acceptedInviteInfo = exe::XenonSystemManager_GetAcceptedInviteInfo(xLiveSystem);
        if (acceptedInviteInfo->field_10 == 0x534307fa) {
            String string4{};
            String* string5{};
            if (exe::function_A4D434(&exe::XenonSystemManager_GetAcceptedInviteInfo(xLiveSystem)->field_1C, &local) == 0 && local.field_0 != 2) {
                exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(&string3, kText_FE_crossplatform_notsupported);
                at<s32>(&string, 8) = 1;
                local.field_4.address = addressOf(&string);
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                auto* singleton3 = exe::MenuPromptScreen_GetSingleton(0);
                exe::MenuPromptScreen_Raise(singleton3, 2, &string3, 2, 0, 0, &string2, 0, 0, string.length, string.characters, at<s32>(&string, 8));
            }
            else if (exe::XenonSystemManager_FindSlotForInviter(xLiveSystem) == 1) {
                if (self->state == 2) {
                    exe::Game_SetUserPresenceContextForMode(self);
                    return;
                }
                if (exe::XenonSystemManager_IsSignedIntoLive(xLiveSystem)) {
                    auto* slotForInvitee2 = exe::XenonSystemManager_FindSlotForInvitee(xLiveSystem);
                    if (slotForInvitee2 == exe::XenonSystemManager_GetActiveUserSlot(xLiveSystem)) {
                        exe::NativeString_Assign(&local.field_8, kText_FE_xbox_xsm_invitewarning);
                        local.field_4.address = addressOf(exe::XenonSystemManager_FindSlotForInvitee(xLiveSystem));
                        auto* activeUserSlot = exe::XenonSystemManager_GetActiveUserSlot(xLiveSystem);
                        if (local.field_4.get() == activeUserSlot) exe::NativeString_AssignCString(&local.field_8, kText_FE_xbox_xsm_joinwarning);
                        if (exe::Game_SessionLocalSideCheck(self)) {
                            exe::NativeString_Assign(&string3, kText_globals_willendsession);
                            exe::NativeString_Append(&local.field_8, &string3);
                            exe::NativeString_DestroyStorage(&string3);
                        }
                        exe::NativeString_Assign(&string3, kText_globals_areyousure);
                        exe::NativeString_Append(&local.field_8, &string3);
                        exe::NativeString_DestroyStorage(&string3);
                        exe::NativeString_Assign(&string4, s32(game::exe::var::strings::empty));
                        at<s32>(&string, 8) = 0;
                        local.field_4.address = addressOf(&string);
                        exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                        auto* singleton4 = exe::MenuPromptScreen_GetSingleton(0);
                        exe::MenuPromptScreen_Raise(singleton4, 2, &local.field_8, 1, kFunction_PromptResult_CloseHostedGame, 1, &string4, 0, 0, string.length, string.characters, at<s32>(&string, 8));
                        exe::NativeString_DestroyStorage(&string4);
                        string5 = &local.field_8;
                        exe::NativeString_DestroyStorage(string5);
                        return;
                    }
                }
                auto* acceptedInviteInfo2 = exe::XenonSystemManager_GetAcceptedInviteInfo(xLiveSystem);
                const s32 value_50 = acceptedInviteInfo2->field_50;
                at<s32>(&string, 8) = game::exe::var::strings::empty;
                if (value_50 == 0) {
                    exe::NativeString_Assign(&string2, at<s32>(&string, 8));
                    exe::NativeString_Assign(&string3, kText_FE_xbox_xsm_joinotherplayer);
                    at<s32>(&string, 8) = 1;
                    local.field_4.address = addressOf(&string);
                    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                    auto* singleton5 = exe::MenuPromptScreen_GetSingleton(0);
                    exe::MenuPromptScreen_Raise(singleton5, 2, &string3, 1, kFunction_PromptResult_SetPresence, 0, &string2, 0, 0, string.length, string.characters, at<s32>(&string, 8));
                }
                else {
                    exe::NativeString_Assign(&string2, at<s32>(&string, 8));
                    exe::NativeString_Assign(&string3, kText_FE_xbox_xsm_inviteotherplayer);
                    at<s32>(&string, 8) = 1;
                    local.field_4.address = addressOf(&string);
                    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                    auto* singleton6 = exe::MenuPromptScreen_GetSingleton(0);
                    exe::MenuPromptScreen_Raise(singleton6, 2, &string3, 1, kFunction_PromptResult_SetPresence, 0, &string2, 0, 0, string.length, string.characters, at<s32>(&string, 8));
                }
            }
            else {
                exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(&string3, kText_FE_xbox_xsm_invitesameconsole);
                at<s32>(&string, 8) = 1;
                local.field_4.address = addressOf(&string);
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                auto* singleton7 = exe::MenuPromptScreen_GetSingleton(0);
                exe::MenuPromptScreen_Raise(singleton7, 2, &string3, 2, 0, 0, &string2, 0, 0, string.length, string.characters, at<s32>(&string, 8));
            }
            exe::NativeString_DestroyStorage(&string3);
            string5 = &string2;
            exe::NativeString_DestroyStorage(string5);
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_Game_PollPlatformSessionEvents), "auto_network", "Game_PollPlatformSessionEvents", GAME_MEMBER(Game_PollPlatformSessionEvents)},
};
extern "C" const x32::Fn k3a_004DB290 = GAME_MEMBER(Game_PollPlatformSessionEvents); extern "C" void k3_004DB290(x32::Cpu& c) { k3a_004DB290(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
