#include "own/ships/repair_orders.h"
// xships519340e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/lever_rates.h"
#include "xships519340e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships519340e {
namespace {
// 519340
s32 ShipCamera_GetTarget(ShipCamera* self) {
    return self->field_3AC;
}

// 5468B0
void HudShipCrosshairScreen_Register(HudShipCrosshairScreen* self) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_GUI_cross_gunstate));
    self->field_DC = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0);
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_GUI_cross_ship));
    self->field_58 = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string2, 1, 0);
    string2.destroy();
    self->field_100 = 0;
    self->field_1C = 0;
    callVirtual(self, 5);
    self->field_D6 = 0;
    exe::HudWeaponGroupScreen_HideSlotWidgets(self);
    self->field_108 = 0;
    self->field_109 = 0;
    self->field_E0 = 1;
    self->field_104 = 0.0f;
}

// 6440C0
s32 Hud_UnitClassIconIndex(Hud* self) {
    void* p = as<void>(advance(self, -7));
    switch (s32(addressOf(p))) {
    case 0: {
        return 0;
    }
    case 1: {
        return 1;
    }
    case 2: {
        return 2;
    }
    case 3: {
        return 3;
    }
    case 4: {
        return 5;
    }
    case 5: {
        return 6;
    }
    case 6: {
        return 8;
    }
    case 7: {
        return 9;
    }
    case 9: case 11: {
        return 10;
    }
    case 10: {
        return 11;
    }
    case 12: case 16: {
        return 13;
    }
    case 13: case 14: case 15: {
        return 14;
    }
    case 20: case 21: {
        return 15;
    }
    case 62: case 63: {
        return 16;
    }
    default: {
        return 18;
    }
    }
}

// 64A2F0
void HudShipScreen_CloseOrderMenu(HudShipScreen* self) {
    self->field_157 = 0;
    self->field_156 = 0;
    callVirtual(self->field_38.get(), 13, {0});
    exe::HudWeaponGroupScreen_Suspend(g_E198C4->hudWeaponGroupScreen_50);
    auto* object_8 = g_E188D8.get();
    const s32 value_14C = self->field_14C;
    object_8->field_A44 = ::ships::vehicleRepair(object_8).first = value_14C;   // the crew reads the owner
    exe::WarningManager_DispatchRepairChannel(g_F8A0C4, object_8->field_A20, value_14C);
    exe::InGameInterface_CollapseOverlays(g_E198C4, 0, 0);
    exe::InGameInterface_LeaveUnitRequestLevel(g_E198C4);
}

// 64A9F0
// to polish: block left with break
void HudShipScreen45_UpdateThrottleIndicator(HudShipScreen45* self, float value) {
    float global_E08CAC{};
    do {
        const float x_980 = ::ships::controlsOf(self->field_184.get()).throttle;
        if (-0.5f > x_980) {
            global_E08CAC = -1.1780972f;
        }
        else {
            if (!(x_980 > 1.0f)) {
                if (x_980 == 0.0f) {
                    global_E08CAC = 0.0f;
                    break;
                }
                if (x_980 != 1.0f) {
                    if (x_980 == -0.5f) {
                        global_E08CAC = -1.1780972f;
                        break;
                    }
                    if (x_980 > 0.0f) {
                        global_E08CAC = g_E08CAC * x_980;
                        break;
                    }
                    const float x = x_980 * 1.1780972f;
                    global_E08CAC = x + x;
                    break;
                }
            }
            global_E08CAC = g_E08CAC;
        }
    } while (false);
    if (value != 0.0f) {
        const float x_48 = self->field_48->field_48;
        global_E08CAC = (global_E08CAC - x_48) * value + x_48;
    }
    callVirtual(self->field_48.get(), 17, {global_E08CAC});
}

// 64B370
s32 HudShipScreen45_Activate(Unknown* self) {
    self->field_15C = 0.0f;
    g_E197F4 = 0.0f;
    g_E197F8 = 0.0f;
    auto* child_40 = self->field_40.get();
    g_E197E8 = 0.0f;
    g_E197F0 = 0.0f;
    callVirtual(child_40, 13, {1});
    auto* object_8 = g_E188D8.get();
    s32 value{};
    if (object_8 && callVirtual<bool>(object_8, 23, {8})) {
        callVirtual(self->candidates.get(), 13, {0});
        value = 1;
    }
    else {
        callVirtual(self->candidates.get(), 13, {1});
        value = 0;
    }
    callVirtual(self->candidateIndex.get(), 13, {value});
    auto* allocate2 = as<HudObserverSet>(allocate(28u));
    s32 construct{};
    if (!allocate2) {
        construct = 0;
    }
    else {
        construct = exe::HudObserverSet_Construct(allocate2, self->field_60, self->field_64);
    }
    self->field_78 = construct;
    auto* allocate3 = as<HudObserverSet>(allocate(28u));
    s32 construct2{};
    if (!allocate3) {
        construct2 = 0;
    }
    else {
        construct2 = exe::HudObserverSet_Construct(allocate3, self->field_68, self->field_6C);
    }
    self->field_7C = construct2;
    auto* allocate4 = as<HudObserverSet>(allocate(28u));
    s32 construct3{};
    if (!allocate4) {
        construct3 = 0;
    }
    else {
        construct3 = exe::HudObserverSet_Construct(allocate4, self->field_70, self->field_74);
    }
    self->field_80 = construct3;
    callVirtual(self->field_90.get(), 13, {0});
    callVirtual(self->field_94.get(), 13, {0});
    callVirtual(self->field_98.get(), 13, {0});
    callVirtual(self->field_9C.get(), 13, {0});
    callVirtual(self->field_A0.get(), 13, {0});
    callVirtual(self->field_40.get(), 13, {1});
    self->field_108 = 0;
    self->field_109 = 0;
    self->field_10A = 0;
    self->field_10C = 0.0f;
    self->field_118 = 1;
    self->field_11C = 0.0f;
    self->field_120 = 1;
    self->field_188 = 0;
    exe::HudShipScreen45_ApplyUnit(self);
    self->field_8 = 1;
    return callVirtual<s32>(self->field_38.get(), 13, {0});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::ShipCamera_GetTarget), "auto_ships", "ShipCamera_GetTarget", GAME_MEMBER(ShipCamera_GetTarget)},
    {EXE_ROW(fn::ships::HudShipCrosshairScreen_Register), "auto_ships", "HudShipCrosshairScreen_Register", GAME_MEMBER(HudShipCrosshairScreen_Register)},
    {EXE_ROW(fn::ships::Hud_UnitClassIconIndex), "auto_ships", "Hud_UnitClassIconIndex", GAME_MEMBER(Hud_UnitClassIconIndex)},
    {EXE_ROW(fn::ships::BSP_HudShipScreen_CloseOrderMenu), "auto_ships", "HudShipScreen_CloseOrderMenu", GAME_MEMBER(HudShipScreen_CloseOrderMenu)},
    {EXE_ROW(fn::planes::BSP_HudShipScreen45_UpdateThrottleIndicator), "auto_ships", "HudShipScreen45_UpdateThrottleIndicator", GAME_MEMBER(HudShipScreen45_UpdateThrottleIndicator)},
    {EXE_ROW(fn::ships::HudShipScreen45_Activate), "auto_ships", "HudShipScreen45_Activate", GAME_MEMBER(HudShipScreen45_Activate)},
};
extern "C" const x32::Fn k3a_0064A2F0 = GAME_MEMBER(HudShipScreen_CloseOrderMenu); extern "C" void k3_0064A2F0(x32::Cpu& c) { k3a_0064A2F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0064A9F0 = GAME_MEMBER(HudShipScreen45_UpdateThrottleIndicator); extern "C" void k3_0064A9F0(x32::Cpu& c) { k3a_0064A9F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
