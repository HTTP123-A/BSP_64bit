// by hand: fix_network, 15.12.2026; the judge: proven
#include "x_live_system_pump_signin_ui_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::net_x_live_system_pump_signin_ui {
namespace {
// A40510
// to polish: long
void XLiveSystem_PumpSigninUi(XLiveSystem* self) {
    const s32 value = self->items_8C[201] - 1;
    Object_3 local{};
    String string{};
    String string2{};
    String string3{};
    struct { Object_6 part; u8 rest[32]; } local2_{};
    Object_6& local2 = local2_.part;
    s32 value2{};
    switch (value) {
    case 0: {
        if (self->field_2C != 0) {
            self->items_8C[201] = 0;
            exe::function_4254B0(game::exe::var::text::XenonSystemManager_ChangeState_To_d, 0);
            self->items_8C[202] = 1;
            self->items_8C[203] = 1;
            return;
        }
        local.field_20.length = 0;
        local.field_24 = 0;
        local.field_18.length = 0;
        local.field_1C = 0;
        local.field_10.length = 0;
        local.field_14 = 0;
        local.field_8.length = 0;
        local.field_C = 0;
        exe::NativeString_Assign(&local.field_28, game::exe::var::text::FE_xbox_xsm_SignIn_Title);
        exe::Localization_ResolveKeyList(g_F8BC4C, &local.field_20, &local.field_28);
        exe::NativeString_DestroyStorage(&local.field_28);
        exe::NativeString_Assign(&string, game::exe::var::text::FE_xbox_xsm_SignIn_Question);
        exe::Localization_ResolveKeyList(g_F8BC4C, &local.field_18, &string);
        exe::NativeString_DestroyStorage(&string);
        exe::NativeString_Assign(&string2, game::exe::var::text::FE_xbox_xsm_signin_signinuser_pc);
        exe::Localization_ResolveKeyList(g_F8BC4C, &local.field_10, &string2);
        exe::NativeString_DestroyStorage(&string2);
        exe::NativeString_Assign(&string3, game::exe::var::text::FE_xbox_xsm_signin_continuewithoutsignin);
        exe::Localization_ResolveKeyList(g_F8BC4C, &local.field_8, &string3);
        exe::NativeString_DestroyStorage(&string3);
        const s32 value_14 = local.field_14;
        auto* object = &self->field_3C0;
        object->field_0 = 0;
        object->field_4 = 0;
        object->field_8 = 0;
        object->field_C = 0;
        object->field_10 = 0;
        object->field_14 = 0;
        object->field_18 = 0;
        local.field_0 = value_14;
        if (value_14 == 0) local.field_0 = game::exe::var::data::data_F8ABF8;
        const s32 value_C = local.field_C;
        local.field_4 = value_C;
        if (value_C == 0) local.field_4 = game::exe::var::data::data_F8ABF8;
        if (self->field_3E8 == 0) {
            s32 value_1C = local.field_1C;
            if (value_1C == 0) value_1C = game::exe::var::data::data_F8ABF8;
            s32 value_24 = local.field_24;
            if (value_24 == 0) value_24 = game::exe::var::data::data_F8ABF8;
            if (exe::XShowMessageBoxUI(self->items_8C[202], value_24, value_1C, 2, &local, 0, 1, &self->field_3DC, object) == 997) {
                self->items_8C[201] = 2;
                exe::function_4254B0(game::exe::var::text::XenonSystemManager_ChangeState_To_d, 2);
            }
        }
        exe::WideString_Destruct(&local.field_8);
        exe::WideString_Destruct(&local.field_10);
        exe::WideString_Destruct(&local.field_18);
        exe::WideString_Destruct(&local.field_20);
        return;
    }
    case 1: {
        if (self->field_2C != 0) {
            if (self->field_3C0.field_0 != 997) exe::XLiveSystem_ResetUiSlots(self);
            return;
        }
        auto* object2 = &self->field_3C0;
        if (self->field_3C0.field_0 == 997) return;
        if (exe::function_A4D42E(object2, 0, 1) != 0) {
            exe::XenonSystemManager_ResetSignInState(self);
            return;
        }
        const s32 value_3DC = self->field_3DC;
        if (value_3DC == 0) {
            self->items_8C[201] = 3;
            value2 = 3;
        }
        else {
            if (value_3DC != 1) return;
            self->items_8C[203] = self->items_8C[202];
            part<u8>(self->items_8C, 141) = 0;
            part<u8>(self->items_8C, 142) = 0;
            self->items_8C[36] = 1;
            part<u8>(self->items_8C, 148) = 0;
            self->items_8C[38] = -1;
            self->items_8C[201] = 5;
            value2 = 5;
        }
        break;
    }
    case 2: {
        if (self->field_2C != 0 || (self->field_3E8 == 0 && exe::XShowSigninUI(1, 0) == 0)) {
            exe::XenonSystemManager_ResetSignInState(self);
        }
        return;
    }
    case 3: {
        if (self->field_2C != 0) {
            self->items_8C[201] = 0;
            exe::function_4254B0(game::exe::var::text::XenonSystemManager_ChangeState_To_d, 0);
            self->items_8C[202] = 1;
            self->items_8C[203] = 1;
            return;
        }
        const s32 value_8C = self->items_8C[202];
        self->items_8C[203] = value_8C;
        self->field_3E4 = 0;
        part<u8>(self->items_8C, 816) = 1;
        part<u8>(self->items_8C, 141) = 1;
        self->items_8C[36] = value_8C;
        part<u8>(self->items_8C, 148) = 1;
        self->items_8C[38] = 0;
        self->items_8C[201] = 5;
        value2 = 5;
        break;
    }
    case 4: {
        if (self->field_2C != 0) {
            self->items_8C[201] = 0;
            exe::function_4254B0(game::exe::var::text::XenonSystemManager_ChangeState_To_d, 0);
            self->items_8C[202] = 1;
            self->items_8C[203] = 1;
            return;
        }
        if (part<u8>(self->items_8C, 141) != 0 && exe::XUserGetSigninInfo(self->items_8C[36], 1, &local2) == 0) {
            part<u8>(self->items_8C, 142) = u8(local2.field_8 & 1);
            if (self->items_8C[self->items_8C[36]] == 2) {
                exe::XLiveSystem_BuildStoragePath(self);
                self->items_8C[201] = 6;
                value2 = 6;
                break;
            }
        }
        else {
            part<u8>(self->items_8C, 142) = 0;
        }
        self->items_8C[201] = 6;
        value2 = 6;
        break;
    }
    case 5: {
        if (self->field_2C != 0) {
            self->items_8C[201] = 0;
            exe::function_4254B0(game::exe::var::text::XenonSystemManager_ChangeState_To_d, 0);
            self->items_8C[202] = 1;
            self->items_8C[203] = 1;
            return;
        }
        part<u8>(self->items_8C, 817) = 0;
        self->field_28 = 2;
        self->items_8C[201] = 7;
        value2 = 7;
        break;
    }
    default: {
        return;
    }
    }
    exe::function_4254B0(game::exe::var::text::XenonSystemManager_ChangeState_To_d, value2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_XLiveSystem_PumpSigninUi), "net_x_live_system_pump_signin_ui", "XLiveSystem_PumpSigninUi", GAME_MEMBER(XLiveSystem_PumpSigninUi)},
};
extern "C" const x32::Fn k3a_00A40510 = GAME_MEMBER(XLiveSystem_PumpSigninUi); extern "C" void k3_00A40510(x32::Cpu& c) { k3a_00A40510(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
