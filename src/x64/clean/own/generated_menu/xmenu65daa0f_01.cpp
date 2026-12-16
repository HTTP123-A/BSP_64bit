// xmenu65daa0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu65daa0f_calls.h"

namespace game::xmenu65daa0f {
namespace {
// 65DAA0
void HudSupportManagerScreen_LoadLayout(HudSupportManagerScreen* self) {
    struct { String part; u8 rest[16]; } string2_{};
    String& string2 = string2_.part;
    string2.construct(pointer<char>(kText_pum_info_Text));
    String string{};
    string.construct(pointer<char>(kText_sm_close_Group));
    auto* childByName = exe::GuiWidget_FindChildByName(exe::GuiWidget_FindChildByName(self->guiWidget_78, &string, 1), &string2, 1);
    const s32 characters = string.characters.address;
    self->guiWidget_178.address = addressOf(childByName);
    if (characters != 0) {
        const s32 value = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    string2.destroy();
    string2.construct(pointer<char>(kText_circle_full_Section));
    self->guiWidget_12C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_78, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_circle_left_Section));
    self->guiWidget_130.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_78, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_circle_right_Section));
    self->guiWidget_134.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_78, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_center_Group));
    self->guiWidget_EC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_78, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_nagykep_Icon));
    self->guiWidget_1CC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_EC, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_without_pload_Group));
    self->guiWidget_F0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_EC, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_pload_Group));
    self->guiWidget_F4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_EC, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_icon_L_Icon));
    self->guiWidget_158.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_F4, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_up_1_Icon));
    self->guiWidget_F8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_78, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_up_4_Icon));
    self->guiWidget_FC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_78, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_up_2_Icon));
    self->guiWidget_100.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_78, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_up_3_Icon));
    self->guiWidget_104.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_78, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_circle_large_Group));
    self->guiWidget_138.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_78, &string2, 1));
    string2.destroy();
    auto* guiWidget_138 = self->guiWidget_138.get();
    string2.length = bitsOf(1.0001f);
    string2.characters.address = bitsOf(1.0001f);
    exe::function_AA86B0(guiWidget_138, &string2);
    exe::HudSupportManager_RebindSlots(self);
    string2.construct(pointer<char>(kText_GUI_support_infopanel));
    self->panel.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string2, 1, 0));
    string2.destroy();
    callVirtual(self->panel.get(), 13 /* SetVisible */, {0});
    string2.construct(pointer<char>(kText_unit_name_Text));
    self->guiWidget_170.address = addressOf(exe::GuiWidget_FindChildByName(self->panel, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_resource_Text));
    self->text.address = addressOf(exe::GuiWidget_FindChildByName(self->panel, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_piros_Icon));
    self->shadow.address = addressOf(exe::GuiWidget_FindChildByName(self->panel, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_vilagos_Icon));
    self->guiWidget_184.address = addressOf(exe::GuiWidget_FindChildByName(self->panel, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_sotet_Icon));
    self->frame.address = addressOf(exe::GuiWidget_FindChildByName(self->panel, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_keret_FrameBox));
    self->guiWidget_18C.address = addressOf(exe::GuiWidget_FindChildByName(self->panel, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_support_Icon));
    self->guiWidget_190.address = addressOf(exe::GuiWidget_FindChildByName(self->panel, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_map_Group));
    self->guiWidget_1B0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_78, &string2, 1));
    string2.destroy();
    auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(self->guiWidget_1B0, &string2);
    self->field_1B4 = resolvedPosition->x;
    self->field_1B8 = resolvedPosition->y;
    const float z = resolvedPosition->z;
    string2.length = 0;
    self->field_1BC = z;
    string2.characters.address = 0;
    exe::NativeString_Resize(&string2, 16, 1);
    const s32 characters2 = string2.characters.address;
    if (characters2 != 0) std::memcpy(pointer<void>(characters2), pointer<void>(kText_minimap_map_Icon), u32(string2.length + 1));
    self->guiWidget_1C0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1B0, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_SpawnThing_Icon));
    self->guiWidget_1D8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C0, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_Unit_Icon));
    self->guiWidget_128.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C0, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_minimap_FrameBox));
    self->guiWidget_1C8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1B0, &string2, 1));
    string2.destroy();
    advance(&string2, 12)->construct(pointer<char>(kText_powerup_tip_FrameBox));
    self->guiWidget_1C4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1B0, advance(&string2, 12), 1));
    advance(&string2, 12)->destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudSupportManagerScreen_LoadLayout), "auto_menu", "HudSupportManagerScreen_LoadLayout", GAME_MEMBER(HudSupportManagerScreen_LoadLayout)},
};
const bool installed = install(rows);
}  // namespace
}
