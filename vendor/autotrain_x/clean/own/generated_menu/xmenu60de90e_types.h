// xmenu60de90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu60de90e {
#pragma pack(push, 1)
struct HudScoringScreen;
struct Object_2;
struct Object_3;
struct Object_4;
struct VoiceMuteTable;
struct FrontEnd;
struct Object_7;
struct GuiText;
struct Object_10;
struct Object_11;
struct XenonSystemManager;
struct MainMenuCommandBar;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct PlayerRecord;
struct Object_19;
struct Object_20;
struct HudScoreRow;
struct GuiWidget;
struct GuiManager;
struct CharacterString;
struct Logic_error_std;
struct HudPowerupCarousel;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_32;
struct Object_33;
struct HudPowerupManagerScreen;
struct BSP;
struct Object_35;
struct Object_36;
struct GuiListbox;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;
struct Object_46;
struct Object_47;

struct HudScoringScreen {
    u8 unknown_0[0x8];
    u32 rowTemplate14;
    Ref<GuiListbox> listbox18;
    Ref<GuiText> guiText_10;
    Ref<GuiWidget> guiWidget_14;
    Ref<GuiText> guiText_18;
    u8 unknown_1C[0x4];
    Ref<Object_19> field_20;
    s32 field_24;
    u8 unknown_28[0x8];
    Ref<Object_16> field_30;
    s32 field_34;
    u8 unknown_38[0x4];
    Ref<GuiWidget> guiWidget_3C;
    Ref<GuiWidget> guiWidget_40;
    Ref<GuiWidget> page;
};
static_assert(sizeof(HudScoringScreen) == 0x48);
struct Object_2 {
    u8 unknown_0[0xD8];
    s32 field_D8;
    u8 unknown_DC[0x14];
    Ref<u8> field_F0;
};
static_assert(sizeof(Object_2) == 0xF4);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct VoiceMuteTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VoiceMuteTable) == 0x4);
struct FrontEnd {
    u8 unknown_0[0x18CC];
    Ref<Object_7> items_18CC[493];
    VoiceMuteTable field_2080;
    u8 unknown_2084[0x11C];
    s32 field_21A0;
};
static_assert(sizeof(FrontEnd) == 0x21A4);
struct Object_7 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x76];
    s32 field_80;
    s32 field_84;
};
static_assert(sizeof(Object_7) == 0x88);
struct GuiText {
    u32 table;
};
static_assert(sizeof(GuiText) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x1E0];
    s32 field_1E0;
};
static_assert(sizeof(Object_17) == 0x1E4);
struct PlayerRecord {
    u8 unknown_0[0x20];
    s32 aiSkill2c;
    u8 unknown_24[0x5C];
    s32 field_80;
    s32 field_84;
};
static_assert(sizeof(PlayerRecord) == 0x88);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x1E0];
    s32 field_1E0;
};
static_assert(sizeof(Object_20) == 0x1E4);
struct HudScoreRow {
    s32 name;
    s32 field_4;
    String shownName;
    s32 score;
    u8 valid;
    u8 unknown_15[0x3];
    s32 slot;
    s32 player;
    s32 rowWidget;
};
static_assert(sizeof(HudScoreRow) == 0x24);
struct GuiWidget {
    u8 unknown_0[0x78];
    u8 handlesInput;
    u8 unknown_79[0x9B];
    float field_114;
};
static_assert(sizeof(GuiWidget) == 0x118);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct HudPowerupCarousel {
    u8 unknown_0[0x3C];
    u8 field_3C;
    u8 unknown_3D[0x2];
    u8 field_3F;
    float field_40;
};
static_assert(sizeof(HudPowerupCarousel) == 0x44);
struct Object_27 {
    u8 unknown_0[0xBC];
    Ref<Object_30> field_BC;
    Ref<Object_28> field_C0;
};
static_assert(sizeof(Object_27) == 0xC4);
struct Object_28 {
    u8 unknown_0[0x28];
    Ref<Object_29> field_28;
    u8 unknown_2C[0x8];
    Ref<Object_29> field_34;
    u8 unknown_38[0x9C];
    Ref<Object_38> field_D4;
    u8 unknown_D8[0x144];
    Ref<Object_29> field_21C;
    Ref<Object_39> field_220;
};
static_assert(sizeof(Object_28) == 0x224);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct Object_30 {
    u8 unknown_0[0x100];
    Ref<Object_40> field_100;
    Ref<Object_41> field_104;
    u8 unknown_108[0x19C];
    float field_2A4;
    float field_2A8;
};
static_assert(sizeof(Object_30) == 0x2AC);
struct Object_32 {
    Ref<Object_42> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Object_33 {
    Ref<Object_43> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct HudPowerupManagerScreen {
    u8 unknown_0[0x24];
    Ref<GuiWidget> page;
    u8 unknown_28[0x10];
    Object_32 ownSection;
    u8 unknown_40[0x18];
    Ref<Object_29> section;
    u8 unknown_5C[0x8];
    Ref<Object_29> field_64;
    Object_33 icon;
    u8 unknown_70[0x30];
    Ref<Object_44> field_A0;
    Ref<Object_45> field_A4;
    u8 unknown_A8[0x2C];
    Ref<GuiWidget> guiWidget_D4;
    u8 unknown_D8[0xC];
    Ref<GuiWidget> guiWidget_E4;
    u8 unknown_E8[0x4];
    Ref<GuiWidget> guiWidget_EC;
    u8 unknown_F0[0x108];
    u8 field_1F8;
    u8 secondFilled;
    u8 unknown_1FA[0x2];
    float field_1FC;
    u8 unknown_200[0x8];
    float field_208;
    u8 field_20C;
    u8 unknown_20D[0x3];
    Ref<Object_29> field_210;
    Ref<Object_46> field_214;
    u8 unknown_218[0x14];
    u8 field_22C;
    u8 unknown_22D[0x3];
    float field_230;
    float field_234;
    float field_238;
    u8 unknown_23C[0xC];
    float field_248;
    float field_24C;
    float field_250;
    float field_254;
};
static_assert(sizeof(HudPowerupManagerScreen) == 0x258);
struct BSP {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BSP) == 0x4);
struct Object_35 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_35) == 0x18);
struct Object_36 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct Object_38 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_38) == 0x4);
struct Object_39 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_39) == 0x4);
struct Object_40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_40) == 0x4);
struct Object_41 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_41) == 0x4);
struct Object_42 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_42) == 0x4);
struct Object_43 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_43) == 0x4);
struct Object_44 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_44) == 0x4);
struct Object_45 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_45) == 0x4);
struct Object_46 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_46) == 0x4);
struct Object_47 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_47) == 0x4);
#pragma pack(pop)
}
