// xweapons519830e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons519830e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons519830e {
namespace {
// 519830
void HudBomberScreen_Register(HudBomberScreen* self, s32 extra) {
    exe::FrontEndScreen_Register(self);
    self->field_20 = 0;
    self->field_1C = 0;
    self->field_28 = 0;
    String string{};
    string.construct(pointer<char>(kText_GUI_bomber));
    self->field_2C = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string, 1, 0);
    string.destroy();
}

// 519B00
void HudBomberView_BindUnit(HudBomberView* self, UnitInstance* unitInstance) {
    exe::HudWeaponGroupScreen_Release(g_E198C4->hudWeaponGroupScreen_50);
    auto* unitInstance_1C = self->unitInstance_1C.get();
    if (unitInstance_1C) {
        exe::UnitInstance_SendRoleTransfer(unitInstance_1C, 510, 0);
        auto* unitInstance_9D4 = self->unitInstance_1C->unitInstance_9D4.get();
        if (unitInstance_9D4) exe::UnitInstance_SendRoleTransfer(unitInstance_9D4, 4, 0);
    }
    auto* unitInstance_1C2 = self->unitInstance_1C.get();
    if (unitInstance_1C2) {
        void* p = &self->field_8;
        if (exe::Observer_IsPairRegistered(unitInstance_1C2, p)) exe::Observer_UnregisterPair(self->unitInstance_1C, p);
    }
    self->unitInstance_1C.address = addressOf(unitInstance);
    exe::BomberView_EnsureCamera(self);
    exe::HudWeaponGroupScreen_BindUnit(g_E198C4->hudWeaponGroupScreen_50, self->unitInstance_1C, self->field_28);
    auto* unitInstance_1C3 = self->unitInstance_1C.get();
    if (unitInstance_1C3) {
        void* p2 = &self->field_8;
        if (!exe::Observer_IsPairRegistered(unitInstance_1C3, p2)) exe::Observer_RegisterPair(self->unitInstance_1C, p2);
    }
    self->field_24 = self->unitInstance_1C->field_9F0;
}

// 545AA0
void HudWeaponGroupEntryB_DestructUnwind(HudWeaponGroupEntryB* self) {
    exe::HudWeaponGroupEntryB_Destruct(self);
}

// ---- functions whose arguments come in registers
void enter_519830(Cpu& c) { enterPrivate(c, 0, [&] { return HudBomberScreen_Register(incoming<HudBomberScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::weapons::BSP_HudBomberScreen_Register), "auto_weapons", "HudBomberScreen_Register", enter_519830},
    {EXE_ROW(fn::weapons::BSP_HudBomberView_BindUnit), "auto_weapons", "HudBomberView_BindUnit", GAME_MEMBER(HudBomberView_BindUnit)},
    {EXE_ROW(fn::weapons::HudWeaponGroupEntryB_DestructUnwind), "auto_weapons", "HudWeaponGroupEntryB_DestructUnwind", GAME_MEMBER(HudWeaponGroupEntryB_DestructUnwind)},
};
extern "C" const x32::Fn k3a_00519B00 = GAME_MEMBER(HudBomberView_BindUnit); extern "C" void k3_00519B00(x32::Cpu& c) { k3a_00519B00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
