// xmenu599340e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu599340e {
#pragma pack(push, 1)
struct TextOwner;
struct GuiScroller;
struct Math;
struct MainMenuScreen;
struct Object_5;
struct MissionRecord;
struct Object_7;
struct Object_9;
struct Object_10;
struct GuiListbox;
struct Object_12;
struct MainMenu;
struct FrontEnd;
struct ProfileCheckpointMap;
struct PlayerProfile;
struct MenuPromptScreen;
struct Object_18;
struct Object_19;
struct Object_20;
struct StringBuilder;
struct Object_23;
struct CharacterString;
struct Object_22;
struct Object_25;
struct Object_26;
struct XenonSystemManager;
struct Object_28;
struct Object_29;
struct Object_30;
struct AutoTest;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_36;
struct Object_35;
struct Object_37;
struct HudMap;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct HudMapIcon;
struct Object_44;
struct Object_45;
struct Material;
struct Object_47;
struct Object_48;
struct Recon;
struct HudMapLabel;
struct TextContext;
struct Object_52;
struct Object_53;
struct Object_54;
struct Object_55;
struct Object_56;
struct Object_57;
struct GuiWidget;
struct Object_59;
struct Object_60;

struct TextOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TextOwner) == 0x4);
struct GuiScroller {
    s32 field_0;
};
static_assert(sizeof(GuiScroller) == 0x4);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct MainMenuScreen {
    u8 unknown_0[0xC];
    TextOwner textVtable;
    u8 field_10;
    u8 unknown_11[0xB];
    u8 field_1C;
    u8 unknown_1D[0xC7];
    Vec3 field_E4;
    u8 unknown_F0[0x20];
    s32 field_110;
    u8 unknown_114[0x10];
    Vec3 mapPosition;
    float zoom;
    u8 unknown_134[0x28];
    float field_15C;
    u8 field_160;
    u8 unknown_161[0x17];
    Ref<GuiListbox> guiListbox_178;
    Ref<Object_7> field_17C;
    Ref<Object_7> field_180;
    u8 centre;
    u8 field_185;
    u8 unknown_186[0x2];
    Ref<Object_7> field_188;
    Ref<Object_7> field_18C;
    u8 unknown_190[0x4];
    GuiScroller field_194;
    u8 unknown_198[0x8];
    u8 field_1A0;
    u8 unknown_1A1[0x3];
    u32 field_1A4;
    Math field_1A8;
    u8 unknown_1AC[0x28];
    GuiScroller field_1D4;
    u8 unknown_1D8[0x1C];
    Ref<Object_7> field_1F4;
    u8 unknown_1F8[0x48];
    u32 field_240;
    Ref<Ref<Object_20>> field_244;
    u32 field_248;
    u8 unknown_24C[0xC];
    u32 middleText;
    Ref<Ref<Object_20>> lowerText;
    u32 field_260;
    u32 field_264;
    Ref<Ref<Object_20>> field_268;
    u32 field_26C;
    u8 unknown_270[0x78];
    Ref<GuiWidget> guiWidget_2E8;
    u8 unknown_2EC[0x1C];
    Ref<Object_7> field_308;
    Ref<Object_7> field_30C;
    s32 field_310;
    GuiScroller field_314;
    s32 field_318;
    s32 field_31C;
    s32 field_320;
    u8 unknown_324[0x4];
    Ref<GuiWidget> map;
    u8 unknown_32C[0x28];
    GuiScroller field_354;
    u8 unknown_358[0x1C];
    Ref<Object_7> field_374;
    u8 unknown_378[0x188];
    u8 field_500;
    u8 unknown_501[0x3];
    u32 field_504;
    u8 unknown_508[0x18];
    u32 field_520;
    u8 field_524;
    u8 unknown_525[0x3F];
    u8 field_564;
    u8 field_565;
    u8 unknown_566[0x6];
    u8 field_56C;
    u8 unknown_56D[0x3];
};
static_assert(sizeof(MainMenuScreen) == 0x570);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct MissionRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionRecord) == 0x4);
struct Object_7 {
    u8 unknown_0[0xD8];
    Ref<Object_5> field_D8;
    u8 unknown_DC[0x14];
    Ref<Object_5> field_F0;
};
static_assert(sizeof(Object_7) == 0xF4);
struct Object_9 {
    Ref<void> field_0;
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x8];
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct GuiListbox {
    u8 unknown_0[0x104];
    s32 rowCount;
};
static_assert(sizeof(GuiListbox) == 0x108);
struct Object_12 {
    u8 unknown_0[0x77];
    u8 field_77;
};
static_assert(sizeof(Object_12) == 0x78);
struct MainMenu {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenu) == 0x4);
struct FrontEnd {
    u8 unknown_0[0x18CC];
    Ref<Object_59> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(FrontEnd) == 0x18F0);
struct ProfileCheckpointMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ProfileCheckpointMap) == 0x4);
struct PlayerProfile {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlayerProfile) == 0x4);
struct MenuPromptScreen {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(MenuPromptScreen) == 0x8);
struct Object_18 {
    u8 unknown_0[0x70];
    Ref<Object_19> field_70;
};
static_assert(sizeof(Object_18) == 0x74);
struct Object_19 {
    u8 unknown_0[0x9C];
    Ref<MissionRecord> missionRecord_9C;
    s32 field_A0;
    u8 field_A4;
    u8 unknown_A5[0x3];
};
static_assert(sizeof(Object_19) == 0xA8);
struct Object_20 {
    u8 unknown_0[0x8];
    Ref<Object_7> field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct StringBuilder {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(StringBuilder) == 0x8);
struct Object_23 {
    u16 field_0;
};
static_assert(sizeof(Object_23) == 0x2);
struct CharacterString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CharacterString) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
    Object_23 field_4;
    u8 unknown_6[0xE];
    s32 field_14;
    u32 field_18;
    CharacterString field_1C;
    u8 field_20;
    u8 unknown_21[0xF];
    s32 field_30;
    u32 field_34;
    u8 unknown_38[0x4];
    u8 field_3C;
    u8 unknown_3D[0xF];
    s32 field_4C;
    u32 field_50;
};
static_assert(sizeof(Object_22) == 0x54);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_26 {
    u8 field_0;
    u8 unknown_1[0x17];
    u32 field_18;
};
static_assert(sizeof(Object_26) == 0x1C);
struct XenonSystemManager {
    u8 unknown_0[0x30];
    u8 field_30;
    u8 unknown_31[0x3];
};
static_assert(sizeof(XenonSystemManager) == 0x34);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    u8 unknown_0[0x34];
    s32 field_34;
};
static_assert(sizeof(Object_29) == 0x38);
struct Object_30 {
    u8 unknown_0[0x34];
    s32 field_34;
};
static_assert(sizeof(Object_30) == 0x38);
struct AutoTest {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AutoTest) == 0x4);
struct Object_32 {
    u8 unknown_0[0x3];
    u8 field_3;
};
static_assert(sizeof(Object_32) == 0x4);
struct Object_33 {
    u8 unknown_0[0x4];
    Ref<Object_34> field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    u8 unknown_0[0x3654];
    float field_3654;
    u8 unknown_3658[0x2C];
    float field_3684;
};
static_assert(sizeof(Object_34) == 0x3688);
struct Object_36 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_37>> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_36) == 0xC);
struct Object_35 {
    u8 unknown_0[0x90];
    Object_36 field_90;
};
static_assert(sizeof(Object_35) == 0x9C);
struct Object_37 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_37) == 0x4);
struct HudMap {
    u8 unknown_0[0x4];
    Ref<Object_40> field_4;
    u8 unknown_8[0x28];
    float field_30;
    float field_34;
    u8 unknown_38[0x514];
    float field_54C;
    float field_550;
};
static_assert(sizeof(HudMap) == 0x554);
struct Object_39 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_39) == 0x8);
struct Object_40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_40) == 0x4);
struct Object_41 {
    u8 unknown_0[0x8];
    float field_8;
};
static_assert(sizeof(Object_41) == 0xC);
struct Object_42 {
    u8 unknown_0[0x8];
    float field_8;
};
static_assert(sizeof(Object_42) == 0xC);
struct HudMapIcon {
    u8 unknown_0[0x4];
    Ref<Object_47> field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    u8 unknown_10[0x4];
    Ref<s32> field_14;
    u8 unknown_18[0x18];
    float field_30;
    float field_34;
    u8 unknown_38[0xFC];
    Ref<Material> material_134;
    Ref<Material> material_138;
    u8 unknown_13C[0x410];
    float field_54C;
    float field_550;
    float field_554;
    float field_558;
};
static_assert(sizeof(HudMapIcon) == 0x55C);
struct Object_44 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_44) == 0x10);
struct Object_45 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_45) == 0x10);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct Object_47 {
    u8 unknown_0[0x48];
    Ref<Object_48> field_48;
    u8 unknown_4C[0x8];
    s32 field_54;
    u8 unknown_58[0x98D];
    u8 field_9E5;
    u8 unknown_9E6[0x3A];
    u32 field_A20;
    u8 unknown_A24[0x808];
    s32 field_122C;
};
static_assert(sizeof(Object_47) == 0x1230);
struct Object_48 {
    u8 unknown_0[0x44];
    Ref<Object_48> field_44;
    u8 unknown_48[0x15];
    u8 field_5D;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Object_48) == 0x60);
struct Recon {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Recon) == 0x4);
struct HudMapLabel {
    u8 unknown_0[0x120];
    Ref<GuiWidget> guiWidget_120;
    Ref<TextContext> textContext_124;
};
static_assert(sizeof(HudMapLabel) == 0x128);
struct TextContext {
    u8 unknown_0[0x114];
    float field_114;
};
static_assert(sizeof(TextContext) == 0x118);
struct Object_52 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_52) == 0x8);
struct Object_53 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_53) == 0x8);
struct Object_54 {
    u8 unknown_0[0xD];
    u8 field_D;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_54) == 0x10);
struct Object_55 {
    u8 unknown_0[0x4];
    Ref<Object_60> field_4;
    u8 unknown_8[0x20];
    u8 field_28;
    u8 unknown_29[0xC3];
    Ref<Ref<GuiWidget>> field_EC;
    u8 unknown_F0[0x2C];
    s32 field_11C;
    s32 field_120;
};
static_assert(sizeof(Object_55) == 0x124);
struct Object_56 {
    float field_0;
    float field_4;
    u8 unknown_8[0x4];
    u32 field_C;
};
static_assert(sizeof(Object_56) == 0x10);
struct Object_57 {
    u8 unknown_0[0x8];
    float field_8;
};
static_assert(sizeof(Object_57) == 0xC);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_59 {
    u8 unknown_0[0x28];
    Ref<Recon> recon_28;
};
static_assert(sizeof(Object_59) == 0x2C);
struct Object_60 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_60) == 0x4);
#pragma pack(pop)
}
