// xships64c0f0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships64c0f0f_calls.h"

namespace game::xships64c0f0f {
namespace {
// 64C0F0
// to polish: long
void HudShipStatusScreen_LoadLayout(Unknown* self) {
    String string{};
    string.construct(pointer<char>(kText_GUI_ship));
    self->guiWidget_34.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0));
    string.destroy();
    string.construct(pointer<char>(kText_ship_stick_Icon));
    self->guiWidget_48.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_34, &string, 1));
    string.destroy();
    auto* localPosition = exe::GuiWidget_GetLocalPosition(self->guiWidget_48);
    self->field_138 = localPosition->field_4;
    string.construct(pointer<char>(kText_ship_dir_Icon));
    self->guiWidget_50.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_34, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_ship_speed_num1_Icon));
    self->guiWidget_60.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_34, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_ship_speed_num2_Icon));
    self->guiWidget_64.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_34, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_ship_recon_num1_Icon));
    self->guiWidget_68.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_34, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_ship_recon_num2_Icon));
    self->guiWidget_6C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_34, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_ship_torpedo_num1_Icon));
    self->guiWidget_70.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_34, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_ship_torpedo_num2_Icon));
    self->guiWidget_74.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_34, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_ship_relation_Icon));
    self->guiWidget_F8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_34, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_ship_recon_Icon));
    self->guiWidget_54.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_34, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_ship_torpedo_Icon));
    self->guiWidget_58.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_34, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_GUI_repair));
    self->guiWidget_38.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0));
    string.destroy();
    string.construct(pointer<char>(kText_repair_hl_west_Icon));
    self->guiWidget_90.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_38, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_repair_hl_east_Icon));
    self->guiWidget_94.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_38, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_repair_hl_north_Icon));
    self->guiWidget_98.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_38, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_repair_hl_south_Icon));
    self->guiWidget_9C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_38, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_repair_ikons_periscope_Icon));
    self->guiWidget_A4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_38, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_repair_ikons_engine_Icon));
    self->guiWidget_A8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_38, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_repair_warning_west_Icon));
    self->guiWidget_AC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_38, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_repair_warning_east_Icon));
    self->guiWidget_B0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_38, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_repair_warning_north_Icon));
    self->guiWidget_B4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_38, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_repair_warning_south_Icon));
    self->guiWidget_B8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_38, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_repair_hl_middle_Icon));
    self->guiWidget_A0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_38, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_repair_Text));
    self->selection.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_38, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_GUI_ship_effects));
    self->guiWidget_3C.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0));
    string.destroy();
    string.construct(pointer<char>(kText_GUI_ship_damage));
    self->guiWidget_40.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0));
    string.destroy();
    callVirtual(self->guiWidget_40.get(), 13 /* SetVisible */, {1});
    string.construct(pointer<char>(kText_Icon_1_Icon));
    self->guiWidget_CC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_40, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Icon_2_Icon));
    self->guiWidget_D0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_40, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Icon_3_Icon));
    self->candidates.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_40, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Icon_4_Icon));
    self->guiWidget_C8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_40, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Icon_5_Icon));
    self->candidateIndex.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_40, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Hl_1_Icon));
    auto* object = &self->field_D8;
    object->guiWidget_0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_40, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Hl_2_Icon));
    self->field_D8.field_4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_40, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Hl_3_Icon));
    self->guiWidget_E0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_40, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Hl_4_Icon));
    self->soundClass.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_40, &string, 1));
    string.destroy();
    s32 value = 4;
    struct { String part; u8 rest[20]; } string2_{};
    String& string2 = string2_.part;
    for (;;) {
        callVirtual(object->guiWidget_0.get(), 13 /* SetVisible */, {1});
        callVirtual(object->guiWidget_0.get(), 21 /* GetCurrentColor */, {&string2});
        auto* guiWidget_0 = object->guiWidget_0.get();
        at<float>(&string2, 12) = 0.0f;
        callVirtual(guiWidget_0, 20 /* SetColor */, {&string2});
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    string.construct(pointer<char>(kText_circle_1_Section));
    self->soundType.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_40, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_circle_2_Section));
    self->guiWidget_EC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_40, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_circle_3_Section));
    self->guiWidget_F0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_40, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_circle_4_Section));
    self->guiWidget_F4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_40, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_VillanasFelso_Icon));
    auto* childByName = exe::GuiWidget_FindChildByName(self->guiWidget_3C, &string, 1);
    string.destroy();
    if (!childByName) return;
    string.construct(pointer<char>(kText_VillanasAlso_Icon));
    auto* childByName2 = exe::GuiWidget_FindChildByName(self->guiWidget_3C, &string, 1);
    string.destroy();
    string2.construct(pointer<char>(kText_VillanasBal_Icon));
    string.length = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_3C, &string2, 1));
    string2.destroy();
    advance(&string2, 16)->construct(pointer<char>(kText_VillanasJobb_Icon));
    auto* childByName3 = exe::GuiWidget_FindChildByName(self->guiWidget_3C, advance(&string2, 16), 1);
    advance(&string2, 16)->destroy();
    GuiWidget* length2 = pointer<GuiWidget>(string.length);
    self->guiWidget_190.address = addressOf(childByName2);
    self->guiWidget_194.address = addressOf(length2);
    self->guiWidget_18C.address = addressOf(childByName);
    self->guiWidget_198.address = addressOf(childByName3);
    callVirtual(childByName, 13 /* SetVisible */, {0});
    callVirtual(self->guiWidget_190.get(), 13 /* SetVisible */, {0});
    callVirtual(self->guiWidget_194.get(), 13 /* SetVisible */, {0});
    callVirtual(self->guiWidget_198.get(), 13 /* SetVisible */, {0});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::HudShipStatusScreen_LoadLayout), "auto_ships", "HudShipStatusScreen_LoadLayout", GAME_MEMBER(HudShipStatusScreen_LoadLayout)},
};
const bool installed = install(rows);
}  // namespace
}
