// xships6501a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships6501a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships6501a0e {
namespace {
// 6501A0
void HudSubmarineScreen_PulseAlpha(HudSubmarineScreen* self) {
    const float x_20 = self->field_20;
    const float x = self->field_1C == 0 ? x_20 + 0.02f : x_20 - 0.02f;
    self->field_20 = x;
    const float x_202 = self->field_20;
    if (0.0f >= x_202) {
        self->field_1C = 0;
        callVirtual(self->field_18.get(), 19, {x_202});
        return;
    }
    if (x_202 >= 0.6f) self->field_1C = 1;
    callVirtual(self->field_18.get(), 19, {x_202});
}

// 650830
SubmarineCamera* SubmarineCamera_Construct(SubmarineCamera* self) {
    exe::ShipCamera_ConstructBase(self);
    self->pose = kTable_SubmarineCamera;
    self->field_10 = kTable_SubmarineCamera_;
    self->field_24 = kTable_SubmarineCamera__;
    self->field_170 = kTable_SubmarineCamera___;
    self->field_405 = 0;
    return self;
}

// 650910
void HudSubmarineScreen_Destruct(HudSubmarineScreen* self) {
    self->field_0 = kTable_HudSubmarineScreen;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->field_8);
    exe::FrontEndScreen_Destruct(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_HudSubmarineScreen_PulseAlpha), "auto_ships", "HudSubmarineScreen_PulseAlpha", GAME_MEMBER(HudSubmarineScreen_PulseAlpha)},
    {EXE_ROW(fn::ships::BSP_SubmarineCamera_Construct), "auto_ships", "SubmarineCamera_Construct", GAME_MEMBER(SubmarineCamera_Construct)},
    {EXE_ROW(fn::ships::HudSubmarineScreen_Destruct), "auto_ships", "HudSubmarineScreen_Destruct", GAME_MEMBER(HudSubmarineScreen_Destruct)},
};
extern "C" const x32::Fn k3a_006501A0 = GAME_MEMBER(HudSubmarineScreen_PulseAlpha); extern "C" void k3_006501A0(x32::Cpu& c) { k3a_006501A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00650830 = GAME_MEMBER(SubmarineCamera_Construct); extern "C" void k3_00650830(x32::Cpu& c) { k3a_00650830(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
