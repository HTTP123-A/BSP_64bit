// xships519240e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships519240e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships519240e {
namespace {
// 519240
void ShipCamera_Destruct(ShipCamera* self, s32 extra) {
    exe::TargetObserver_Destruct(&self->field_3B0);
    exe::CameraMover_DestructBase(self, extra);
}

// 519290
ShipCamera* ShipCamera_ConstructBase(ShipCamera* self) {
    exe::CameraMover_ConstructBase(self);
    self->base = kTable_ShipCamera;
    self->field_10 = kTable_ShipCamera_;
    self->field_24 = kTable_ShipCamera__;
    self->field_170 = kTable_ShipCamera___;
    self->field_3B4 = 0;
    self->field_3B8 = 0;
    self->field_3BC = 0;
    self->field_3C4 = 0;
    self->field_3C0 = 1;
    self->field_3B0.vtable = kTable_FrontEndManager;
    self->field_3EC = -1.553343f;
    self->field_3F0 = 1.553343f;
    self->field_39C = 0.2f;
    self->field_3D4 = 0.0f;
    self->field_3E8 = 0;
    self->field_3D8 = 0;
    self->field_3DC = 1.0f;
    return self;
}

// ---- functions whose arguments come in registers
void enter_519240(Cpu& c) { enterPrivate(c, 0, [&] { return ShipCamera_Destruct(incoming<ShipCamera*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::ships::BSP_ShipCamera_Destruct), "auto_ships", "ShipCamera_Destruct", enter_519240},
    {EXE_ROW(fn::ships::BSP_ShipCamera_ConstructBase), "auto_ships", "ShipCamera_ConstructBase", GAME_MEMBER(ShipCamera_ConstructBase)},
};
extern "C" const x32::Fn k3a_00519290 = GAME_MEMBER(ShipCamera_ConstructBase); extern "C" void k3_00519290(x32::Cpu& c) { k3a_00519290(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
