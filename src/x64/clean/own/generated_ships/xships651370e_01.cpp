// xships651370e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships651370e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships651370e {
namespace {
// 651370
void HudUnitView_EnsureSubmarineCamera(HudUnitView* self) {
    if (!self->shipCamera_2C) {
        auto* new_ = exe::operator_new(1040);
        std::memset(new_, 0, 1040u);
        if (!new_) {
            new_ = nullptr;
        }
        else {
            exe::ShipCamera_ConstructBase(new_);
            new_->base = kTable_SubmarineCamera;
            new_->field_10 = kTable_SubmarineCamera_;
            new_->field_24 = kTable_SubmarineCamera__;
            new_->field_170 = kTable_SubmarineCamera___;
            new_->field_405 = 0;
        }
        self->shipCamera_2C.address = addressOf(new_);
        Object_2 local{};
        local.field_0 = 1.0f;
        local.field_4 = 0.0f;
        local.field_8 = 0.0f;
        local.field_C = 0.0f;
        local.field_10 = 0.0f;
        local.field_14 = 1.0f;
        local.field_18 = 0.0f;
        local.field_1C = 0.0f;
        local.field_20 = 0.0f;
        local.field_24 = 0.0f;
        local.field_28 = 1.0f;
        local.field_2C = 0.0f;
        local.field_30 = 0.0f;
        local.field_34 = 0.0f;
        local.field_38 = 0.0f;
        local.field_3C = 1.0f;
        exe::EntityPlaceAndCommit(new_, 0, g_E188A8->world, &local);
        auto* singleton = exe::GameSettings_GetSingleton(0);
        auto* singleton2 = exe::GameSettings_GetSingleton(0);
        auto* shipCamera_2C = self->shipCamera_2C.get();
        const float x = singleton->field_45C * 3.1415927f / 1.8e+02f;
        shipCamera_2C->field_3EC = 3.1415927f * singleton2->field_458 / 1.8e+02f;
        shipCamera_2C->field_3F0 = x;
        exe::Observer_RegisterPair(self->shipCamera_2C, &self->field_8);
    }
    auto* shipCamera_2C2 = self->shipCamera_2C.get();
    if (g_E188A8->shipCamera_1ED4.get() == shipCamera_2C2 && self->field_24.get() == self->field_28.get()) return;
    auto* child_24 = self->field_24.get();
    Vec3 place{};
    place.x = child_24->field_1218;
    place.y = child_24->field_121C;
    place.z = child_24->field_1220;
    exe::SubmarineCamera_Setup(shipCamera_2C2, child_24, child_24->field_1214, &place);
    auto* shipCamera_2C3 = self->shipCamera_2C.get();
    const float x_A0 = self->field_24->field_538->field_A0;
    if (shipCamera_2C3->field_3E8 == 0) {
        shipCamera_2C3->field_384 = 0.0f;
        shipCamera_2C3->field_388 = 0.0f;
        shipCamera_2C3->field_38C = x_A0;
        shipCamera_2C3->field_398 = x_A0;
        shipCamera_2C3->field_394 = x_A0;
        shipCamera_2C3->field_390 = x_A0;
    }
    exe::Game_SetCameraMover(g_E188A8, self->shipCamera_2C);
    self->field_28.address = self->field_24.address;
    self->field_78 = 0;
}

// 662A00
void function_662A00() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_HudUnitView_EnsureSubmarineCamera), "auto_ships", "HudUnitView_EnsureSubmarineCamera", GAME_MEMBER(HudUnitView_EnsureSubmarineCamera)},
    {EXE_ROW(fn::ships::fn_662A00), "auto_ships", "function_662A00", GAME_STDCALL(function_662A00)},
};
extern "C" const x32::Fn k3a_00651370 = GAME_MEMBER(HudUnitView_EnsureSubmarineCamera); extern "C" void k3_00651370(x32::Cpu& c) { k3a_00651370(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00662A00 = GAME_STDCALL(function_662A00); extern "C" void k3_00662A00(x32::Cpu& c) { k3a_00662A00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
