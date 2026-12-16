// xships650b90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships650b90e_calls.h"

namespace game::xships650b90e {
namespace {
// 650B90
void HudSubmarineScreen_LoadLayout(HudSubmarineScreen* self, s32 extra) {
    String string{};
    string.construct(pointer<char>(kText_GUI_sub));
    self->guiWidget_8.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string, 1, 0));
    string.destroy();
    string.construct(pointer<char>(kText_sub_depht_arrow_dest_Icon));
    self->field_C = exe::GuiWidget_FindChildByName(self->guiWidget_8, &string, 1);
    string.destroy();
    string.construct(pointer<char>(kText_sub_depth_arrow_Icon));
    self->field_10 = exe::GuiWidget_FindChildByName(self->guiWidget_8, &string, 1);
    string.destroy();
    string.construct(pointer<char>(kText_sub_air_arrow_Icon));
    self->field_14 = exe::GuiWidget_FindChildByName(self->guiWidget_8, &string, 1);
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_sub_air_warning_Icon));
    self->field_18 = exe::GuiWidget_FindChildByName(self->guiWidget_8, &string2, 1);
    string2.destroy();
}

// ---- functions whose arguments come in registers
void enter_650B90(Cpu& c) { enterPrivate(c, 0, [&] { return HudSubmarineScreen_LoadLayout(incoming<HudSubmarineScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::ships::BSP_HudSubmarineScreen_LoadLayout), "auto_ships", "HudSubmarineScreen_LoadLayout", enter_650B90},
};
const bool installed = install(rows);
}  // namespace
}
