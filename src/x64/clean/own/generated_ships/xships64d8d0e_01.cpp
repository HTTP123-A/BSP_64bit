#include "own/ships/lever_rates.h"
// xships64d8d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships64d8d0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships64d8d0e {
namespace {
// 64D8D0
s32 HudShipStatusScreen_Exit(Unknown* self) {
    exe::RenderService_SetSightBlur(g_F8D39C, 0, 0);
    callVirtual(self->field_40.get(), 13, {0});
    auto* child_78 = self->field_78.get();
    if (child_78) {
        const s32 value_4 = child_78->field_4;
        if (value_4 != 0) exe::free(value_4);
        child_78->field_4 = 0;
        child_78->field_8 = 0;
        child_78->field_C = 0;
        exe::free(child_78);
        self->field_78.address = 0;
    }
    auto* child_7C = self->field_7C.get();
    if (child_7C) {
        const s32 value_42 = child_7C->field_4;
        if (value_42 != 0) exe::free(value_42);
        child_7C->field_4 = 0;
        child_7C->field_8 = 0;
        child_7C->field_C = 0;
        exe::free(child_7C);
        self->field_7C.address = 0;
    }
    auto* child_80 = self->field_80.get();
    if (child_80) {
        const s32 value_43 = child_80->field_4;
        if (value_43 != 0) exe::free(value_43);
        child_80->field_4 = 0;
        child_80->field_8 = 0;
        child_80->field_C = 0;
        exe::free(child_80);
        self->field_80.address = 0;
    }
    callVirtual(self->field_38.get(), 13, {0});
    auto* child_38 = self->field_38.get();
    Object_2 local{};
    local.field_0 = 1.0f;
    local.field_4 = 1.0f;
    local.field_8 = 1.0f;
    local.field_C = 1.0f;
    exe::function_AA85B0(child_38, &local);
    const s32 result = callVirtual<s32>(self->field_40.get(), 13, {0});
    self->field_8 = 0;
    self->field_156 = 0;
    self->field_157 = 0;
    return result;
}

// 64DA00
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_64DA00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    esi = ecx;
    word8 = edi;
    edi = arg1;
    eax = esi + 0x34;
    wordC = eax;
    ecx = edi;
    enter(c, entry - 0xC, game::exe::fn::gui::addPage, game::exe::fn::ships::HudShipStatusScreen_CollectChildren + 0x13);
    ecx = esi + 0x38;
    wordC = ecx;
    ecx = edi;
    enter(c, entry - 0xC, game::exe::fn::gui::addPage, game::exe::fn::ships::HudShipStatusScreen_CollectChildren + 0x1E);
    edx = esi + 0x3C;
    wordC = edx;
    ecx = edi;
    enter(c, entry - 0xC, game::exe::fn::gui::addPage, game::exe::fn::ships::HudShipStatusScreen_CollectChildren + 0x29);
    esi += 0x40u;
    wordC = esi;
    ecx = edi;
    enter(c, entry - 0xC, game::exe::fn::gui::addPage, game::exe::fn::ships::HudShipStatusScreen_CollectChildren + 0x34);
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
}


// 64DA40
// to polish: block left with break
void HudShipView_BindUnitCamera(HudShipView* self, s32 arg1) {
    float local3{};
    local3 = floatOf(arg1);
    exe::HudWeaponGroupScreen_Release(g_E198C4->hudWeaponGroupScreen_50);
    const s32 value_1C = self->field_1C;
    if (value_1C != 0) exe::UnitInstance_SendRoleTransfer(value_1C, 510, 0);
    const s32 value_1C2 = self->field_1C;
    if (value_1C2 != 0) {
        void* p = &self->field_8;
        if (exe::Observer_IsPairRegistered(value_1C2, p)) exe::Observer_UnregisterPair(self->field_1C, p);
    }
    Object_8 local2{};
    do {
        self->field_1C = bitsOf(local3);
        if (self->bsp_20) {
            exe::HudBinoculars_Reset(g_E198C4->hudBinoculars_4C);
            if (self->bsp_20) break;
        }
        const s32 new_ = exe::operator_new(1028);
        std::memset(pointer<void>(new_), 0, 1028u);
        local3 = floatOf(new_);
        BSP* construct{};
        if (new_ == 0) {
            construct = nullptr;
        }
        else {
            construct = exe::ShipCaptainCamera_Construct(new_);
        }
        self->bsp_20.address = addressOf(construct);
        local2.field_0 = 1.0f;
        local2.field_4 = 0.0f;
        local2.field_8 = 0.0f;
        local2.field_C = 0.0f;
        local2.field_10 = 0.0f;
        local2.field_14 = 1.0f;
        local2.field_18 = 0.0f;
        local2.field_1C = 0.0f;
        local2.field_20 = 0.0f;
        local2.field_24 = 0.0f;
        local2.field_28 = 1.0f;
        local2.field_2C = 0.0f;
        local2.field_30 = 0.0f;
        local2.field_34 = 0.0f;
        local2.field_38 = 0.0f;
        local2.field_3C = 1.0f;
        exe::EntityPlaceAndCommit(construct, 0, g_E188A8->world, &local2);
        auto* singleton = exe::GameSettings_GetSingleton(0);
        auto* singleton2 = exe::GameSettings_GetSingleton(0);
        auto* bsp_20 = self->bsp_20.get();
        local3 = singleton->field_45C * 3.1415927f / 1.8e+02f;
        bsp_20->field_3EC = 3.1415927f * singleton2->field_458 / 1.8e+02f;
        bsp_20->field_3F0 = local3;
        exe::Observer_RegisterPair(self->bsp_20, &self->field_8);
    } while (false);
    const s32 value_1C3 = self->field_1C;
    auto* bsp_202 = self->bsp_20.get();
    const bool yes = bsp_202->field_3AC != value_1C3;
    const s32 setTargetAndMode = exe::CameraMover_SetTargetAndMode(bsp_202, value_1C3, 1);
    if (yes) {
        const s32 value_1C4 = self->field_1C;
        if (pointer<UnitInstance>(value_1C4)->poseIsFresh == 0) exe::EntityPose_RefreshWorld(value_1C4, setTargetAndMode);
        float local{};
        exe::Direction_ToPitchYaw(value_1C4 + 236, &local, &local3);
        auto* bsp_203 = self->bsp_20.get();
        const s32 value_3E8 = bsp_203->field_3E8;
        local = at<float>(pointer<u8>(at<s32>(pointer<u8>(self->field_1C), 1336)), 160) * 0.65f;
        if (value_3E8 == 0) {
            bsp_203->field_384 = -0.0f - local3;
            bsp_203->field_388 = -0.17453294f;
            const float local4 = local;
            bsp_203->field_38C = local4;
            bsp_203->field_398 = local4;
            bsp_203->field_394 = local4;
            bsp_203->field_390 = local4;
        }
    }
    exe::Game_SetCameraMover(g_E188A8, self->bsp_20);
    exe::HudBinoculars_BindUnit(g_E198C4->hudBinoculars_4C, self->bsp_20);
    exe::HudWeaponGroupScreen_BindUnit(g_E198C4->hudWeaponGroupScreen_50, self->field_1C, self->bsp_20);
    const s32 value_1C5 = self->field_1C;
    if (value_1C5 != 0) {
        void* p2 = &self->field_8;
        if (!exe::Observer_IsPairRegistered(value_1C5, p2)) exe::Observer_RegisterPair(self->field_1C, p2);
    }
    const s32 value_1C6 = self->field_1C;
    self->field_24 = ::ships::controlsOf(u32(value_1C6)).throttle;
    self->field_28 = ::ships::controlsOf(u32(value_1C6)).rudder;
    auto* singleton3 = exe::InputManager_GetSingleton(0);
    self->field_34 = singleton3->field_4->field_1BB4;
    self->field_30 = 1;
}

// 650140
HudSubmarineScreen* HudSubmarineScreen_Construct(HudSubmarineScreen* self) {
    exe::FrontEndScreen_Construct(self);
    self->table = kTable_HudSubmarineScreen;
    return self;
}

// 650160
s32 HudSubmarineScreen_GetScreenId() {
    return 72;
}

// 650170
s32 HudSubmarineScreen_Register(HudSubmarineScreen* self) {
    exe::FrontEndScreen_Register(self);
    const s32 result = callVirtual<s32>(self, 5 /* LoadLayout */);
    self->field_1C = 0;
    self->field_20 = 0.0f;
    return result;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::HudShipStatusScreen_Exit), "auto_ships", "HudShipStatusScreen_Exit", GAME_MEMBER(HudShipStatusScreen_Exit)},
    {EXE_ROW(fn::ships::HudShipStatusScreen_CollectChildren), "auto_ships", "HudShipStatusScreen_CollectChildren", enter_64DA00},
    {EXE_ROW(fn::ships::BSP_HudShipView_BindUnitCamera), "auto_ships", "HudShipView_BindUnitCamera", GAME_MEMBER(HudShipView_BindUnitCamera)},
    {EXE_ROW(fn::ships::BSP_HudSubmarineScreen_Construct), "auto_ships", "HudSubmarineScreen_Construct", GAME_MEMBER(HudSubmarineScreen_Construct)},
    {EXE_ROW(fn::ships::HudSubmarineScreen_GetScreenId), "auto_ships", "HudSubmarineScreen_GetScreenId", GAME_STDCALL(HudSubmarineScreen_GetScreenId)},
    {EXE_ROW(fn::ships::HudSubmarineScreen_Register), "auto_ships", "HudSubmarineScreen_Register", GAME_MEMBER(HudSubmarineScreen_Register)},
};
extern "C" const x32::Fn k3a_0064DA40 = GAME_MEMBER(HudShipView_BindUnitCamera); extern "C" void k3_0064DA40(x32::Cpu& c) { k3a_0064DA40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00650140 = GAME_MEMBER(HudSubmarineScreen_Construct); extern "C" void k3_00650140(x32::Cpu& c) { k3a_00650140(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
