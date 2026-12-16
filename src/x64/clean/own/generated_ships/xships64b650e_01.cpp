// xships64b650e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships64b650e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships64b650e {
namespace {
// 64B650
ShipCaptainCamera* ShipCaptainCamera_Construct(ShipCaptainCamera* self) {
    exe::ShipCamera_ConstructBase(self);
    self->field_3EC = -0.5235988f;
    self->field_3F4 = 0;
    self->field_400 = 0;
    self->hasTarget = game::exe::var::rdata::rdata_CF5CE8;
    self->yaw384 = kTable_ShipCaptainCamera;
    self->field_24 = kTable_ShipCaptainCamera_;
    self->field_170 = kTable_ShipCaptainCamera__;
    self->field_3F0 = 1.553343f;
    return self;
}

// 64B6B0
s32 ShipCaptainCamera_GetModeName(ShipCaptainCamera* self) {
    if (callVirtual<bool>(self->ship.get(), 23, {14})) return kText_PTBoat;
    return kText_ShipCaptain;
}

// 64B860
s32 HudShipStatusScreen_GetScreenId() {
    return 69;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipCaptainCamera_Construct), "auto_ships", "ShipCaptainCamera_Construct", GAME_MEMBER(ShipCaptainCamera_Construct)},
    {EXE_ROW(fn::ships::ShipCaptainCamera_GetModeName), "auto_ships", "ShipCaptainCamera_GetModeName", GAME_MEMBER(ShipCaptainCamera_GetModeName)},
    {EXE_ROW(fn::ships::HudShipStatusScreen_GetScreenId), "auto_ships", "HudShipStatusScreen_GetScreenId", GAME_STDCALL(HudShipStatusScreen_GetScreenId)},
};
extern "C" const x32::Fn k3a_0064B650 = GAME_MEMBER(ShipCaptainCamera_Construct); extern "C" void k3_0064B650(x32::Cpu& c) { k3a_0064B650(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
