// by hand: fix_menu, 15.12.2026; the judge: proven
#include "online_signin_begin_user_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_online_signin_begin_user {
namespace {
// A3F100
void OnlineSignin_BeginUser(OnlineSignin* self, s32 user) {
    exe::function_4254B0(game::exe::var::text::SignInUser_d_S_d, user, exe::function_A4D572(user));
    self->field_3B4 = user;
    s32 state = 1;
    if (at<s32>(self, user * 4 + 140) != 0) {                             // already signed in
        if (self->field_24 != 0) call(u32(self->field_24), user);
        state = 4;
    }
    else if (self->field_3E9 == 0) {
        self->field_3E9 = 1;
        state = 3;
    }
    self->field_3B0 = state;
    exe::function_4254B0(game::exe::var::text::XenonSystemManager_ChangeState_To_d, state);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_OnlineSignin_BeginUser), "menu_online_signin_begin_user", "OnlineSignin_BeginUser", GAME_MEMBER(OnlineSignin_BeginUser)},
};
extern "C" const x32::Fn k3a_00A3F100 = GAME_MEMBER(OnlineSignin_BeginUser); extern "C" void k3_00A3F100(x32::Cpu& c) { k3a_00A3F100(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
