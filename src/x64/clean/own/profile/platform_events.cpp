// by hand: fix_network, 15.12.2026; the judge: weak
#include "platform_events_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h4db290 {
namespace {
// 4DB290
// to polish: 18 places without a name
void Game_PollPlatformSessionEvents(Game* self) {
    auto* xLiveSystem = g_F8ABE8.get();
    exe::XLiveSystem_Pump(xLiveSystem, self);
    exe::XenonSystemManager_TakeInviteAccepted(xLiveSystem, 1);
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
        exe::NativeString_Assign(&string2, game::exe::var::text::FE_xbox_xsm_profilechanged);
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
            exe::NativeString_Assign(&string3, game::exe::var::text::FE_xbox_xsm_storageremovedauto);
            at<s32>(&string, 8) = 1;
            local.field_4.address = addressOf(&string);
            exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
            auto* singleton2 = exe::MenuPromptScreen_GetSingleton(0);
            exe::MenuPromptScreen_Raise(singleton2, 0, &string3, 2, 0, 0, &string2, 0, 0, string.length, string.characters, at<s32>(&string, 8));
            string3.destroy();
            string2.destroy();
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
