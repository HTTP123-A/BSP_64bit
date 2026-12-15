// xmenu614600e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu614600e {
#pragma pack(push, 1)
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct HudPowerupManagerScreen;
struct GuiWidget;
struct GuiManager;
struct Object_15;
struct SupportManager;
struct HudWarningScreen;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct HudPowerupCarousel;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct GuiText;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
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
struct GuiIcon;
struct Object_49;
struct Object_50;
struct Object_51;
struct Object_52;
struct Object_53;
struct Object_54;
struct Object_55;
struct Object_56;
struct Object_57;
struct Object_58;
struct Object_59;
struct Object_60;
struct Object_61;
struct Object_62;
struct Object_63;
struct Object_64;
struct Object_65;
struct Object_66;
struct AwardTracker;
struct Object_68;
struct Object_69;
struct Object_70;
struct InputManager;
struct Object_72;
struct Object_73;
struct Object_74;
struct Object_75;
struct HudHintsScreen;
struct HudCounters;
struct Object_78;
struct Object_79;
struct Object_80;
struct Object_81;
struct Object_82;
struct GUI;
struct Object_84;
struct Object_85;
struct Object_86;
struct Object_87;
struct Object_88;
struct DeviceClass;
struct GuiListbox;
struct PowerUpManager;

struct Object_3 {
    Ref<GuiIcon> guiIcon_0;
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    Ref<Object_20> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    Ref<GuiIcon> guiIcon_0;
    u32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    Ref<Object_68> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    Ref<Object_75> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_27>> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
    Ref<Object_23> field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
    Ref<Object_22> field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct HudPowerupManagerScreen {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x8];
    String field_14;
    float field_1C;
    s32 activeRow;
    Ref<GuiWidget> page;
    float half;
    u8 unknown_2C[0x1C];
    Object_3 field_48;
    u8 unknown_50[0x8];
    Object_4 section;
    u8 unknown_60[0x8];
    Object_5 icon;
    u8 unknown_70[0x8];
    Object_6 field_78;
    u8 unknown_80[0x8];
    Object_7 highlight;
    u8 unknown_90[0x20];
    Ref<GuiWidget> prompt;
    Ref<GuiWidget> guiWidget_B4;
    Ref<GuiWidget> guiWidget_B8;
    Ref<GuiWidget> guiWidget_BC;
    Ref<GuiWidget> guiWidget_C0;
    Ref<GuiWidget> guiWidget_C4;
    Ref<GuiWidget> guiWidget_C8;
    Ref<GuiWidget> guiWidget_CC;
    Ref<GuiWidget> guiWidget_D0;
    Ref<GuiWidget> guiWidget_D4;
    u8 unknown_D8[0x8];
    Ref<GuiWidget> guiWidget_E0;
    Ref<GuiWidget> guiWidget_E4;
    Ref<GuiWidget> guiWidget_E8;
    Ref<GuiWidget> guiWidget_EC;
    Ref<GuiWidget> guiWidget_F0;
    float promptPosition;
    float field_F8;
    float field_FC;
    s32 field_100;
    u32 field_104;
    u8 unknown_108[0x8];
    Ref<void> field_110;
    u8 unknown_114[0x2B];
    u8 field_13F;
    u8 unknown_140[0x4];
    Object_8 field_144;
    u8 unknown_150[0x4];
    u32 field_154;
    u8 unknown_158[0xC];
    u32 field_164;
    u8 unknown_168[0xC];
    u32 field_174;
    u8 unknown_178[0xC];
    Object_9 lists144;
    u8 unknown_190[0x4];
    Object_10 field_194;
    u8 unknown_1A0[0x4];
    Object_11 field_1A4;
    Object_12 field_1B4;
    u32 field_1C0;
    u8 unknown_1C4[0x8];
    Object_12 pictureOfName;
    u32 field_1D8;
    u8 unknown_1DC[0x8];
    u8 secondFading;
    u8 unknown_1E5[0x3];
    float secondFade;
    Ref<HudPowerupCarousel> secondFirst;
    Ref<HudPowerupCarousel> secondSelected;
    u32 field_1F4;
    u8 field_1F8;
    u8 secondFilled;
    u8 unknown_1FA[0x6];
    u8 field_200;
    u8 unknown_201[0x3];
    s32 field_204;
    float field_208;
    u8 field_20C;
    u8 unknown_20D[0x1B];
    s32 field_228;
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
struct GuiWidget {
    u8 unknown_0[0x114];
    float field_114;
    u8 unknown_118[0x9];
    u8 field_121;
    u8 unknown_122[0x2];
};
static_assert(sizeof(GuiWidget) == 0x124);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_15 {
    u8 unknown_0[0xA8];
    Ref<HudHintsScreen> hudHintsScreen_A8;
    u8 unknown_AC[0x10];
    Ref<SupportManager> supportManager_BC;
    Ref<Object_18> field_C0;
    Ref<HudWarningScreen> hudWarningScreen_C4;
    Ref<HudCounters> hudCounters_C8;
};
static_assert(sizeof(Object_15) == 0xCC);
struct SupportManager {
    u8 unknown_0[0xF0];
    Ref<Object_78> field_F0;
    Ref<Object_79> field_F4;
    u8 unknown_F8[0x34];
    Ref<Object_80> field_12C;
    Ref<Object_81> field_130;
    Ref<Object_82> field_134;
    u8 unknown_138[0x20];
    Ref<GUI> gui_158;
    u8 unknown_15C[0x1C];
    Ref<GuiWidget> guiWidget_178;
    u8 unknown_17C[0x34];
    Ref<Object_84> field_1B0;
    u8 unknown_1B4[0xC];
    Ref<Object_85> field_1C0;
    Ref<GuiWidget> guiWidget_1C4;
    Ref<Object_86> field_1C8;
    Ref<GuiIcon> guiIcon_1CC;
    u8 unknown_1D0[0x25C];
    u32 field_42C;
    s32 field_430;
};
static_assert(sizeof(SupportManager) == 0x434);
struct HudWarningScreen {
    u8 unknown_0[0x64];
    Ref<Object_87> field_64;
};
static_assert(sizeof(HudWarningScreen) == 0x68);
struct Object_18 {
    u8 unknown_0[0x78];
    Ref<Object_29> items_78[51];
    Object_8 field_144;
    u8 unknown_150[0x34];
    Object_8 field_184;
    u8 unknown_190[0x24];
    u32 field_1B4;
    u8 unknown_1B8[0x7C];
    float field_234;
    float field_238;
    u8 unknown_23C[0x18];
    float field_254;
};
static_assert(sizeof(Object_18) == 0x258);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    Ref<Object_21> field_0;
    Ref<Object_21> field_4;
    Ref<Object_21> field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_21) == 0x14);
struct Object_22 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    Ref<Object_24> items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u8 unknown_0[0x4];
    Ref<Object_66> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct HudPowerupCarousel {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0x8];
    Ref<Object_32> field_10;
    u8 unknown_14[0x8];
    u32 field_1C;
    s32 field_20;
    u8 unknown_24[0x18];
    u8 field_3C;
    u8 field_3D;
    u8 field_3E;
    u8 field_3F;
};
static_assert(sizeof(HudPowerupCarousel) == 0x40);
struct Object_26 {
    String items_0[1];
    u32 field_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_27 {
    u8 unknown_0[0x4];
    Ref<String> field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    u8 unknown_0[0x18CC];
    Ref<Object_88> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_28) == 0x18F0);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct GuiText {
    u8 unknown_0[0x114];
    float width;
};
static_assert(sizeof(GuiText) == 0x118);
struct Object_31 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct Object_33 {
    Ref<void> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_34) == 0x10);
struct Object_35 {
    u8 unknown_0[0x4];
    Ref<Object_36> field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    u8 unknown_0[0xC];
    u8 items_C[56];
    u8 unknown_44[0x44];
    u32 field_88;
};
static_assert(sizeof(Object_36) == 0x8C);
struct Object_37 {
    u8 unknown_0[0x1C];
    s32 field_1C;
    Ref<Object_47> field_20;
};
static_assert(sizeof(Object_37) == 0x24);
struct Object_38 {
    u8 unknown_0[0x4];
    Ref<Object_40> field_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct Object_39 {
    u8 unknown_0[0x74];
    Ref<Object_42> field_74;
};
static_assert(sizeof(Object_39) == 0x78);
struct Object_40 {
    u8 unknown_0[0x8];
    Ref<Object_41> field_8;
};
static_assert(sizeof(Object_40) == 0xC);
struct Object_41 {
    u8 unknown_0[0x4];
    Ref<DeviceClass> deviceClass_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct Object_42 {
    u8 unknown_0[0x34];
    Ref<Object_43> field_34;
};
static_assert(sizeof(Object_42) == 0x38);
struct Object_43 {
    u8 unknown_0[0x7C];
    s32 field_7C;
    u8 unknown_80[0x10];
    s32 field_90;
    s32 field_94;
    s32 field_98;
    s32 field_9C;
};
static_assert(sizeof(Object_43) == 0xA0);
struct Object_44 {
    u8 unknown_0[0x4];
    Ref<Object_45> field_4;
};
static_assert(sizeof(Object_44) == 0x8);
struct Object_45 {
    u8 unknown_0[0x8];
    Ref<Object_46> field_8;
};
static_assert(sizeof(Object_45) == 0xC);
struct Object_46 {
    u8 unknown_0[0x4];
    Ref<DeviceClass> deviceClass_4;
};
static_assert(sizeof(Object_46) == 0x8);
struct Object_47 {
    u8 unknown_0[0x70];
    u32 field_70;
    u8 unknown_74[0x60];
    s32 field_D4;
};
static_assert(sizeof(Object_47) == 0xD8);
struct GuiIcon {
    u32 table;
};
static_assert(sizeof(GuiIcon) == 0x4);
struct Object_49 {
    u8 unknown_0[0x88];
    s32 field_88;
};
static_assert(sizeof(Object_49) == 0x8C);
struct Object_50 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_50) == 0x10);
struct Object_51 {
    u8 unknown_0[0x4];
    Ref<Object_52> field_4;
};
static_assert(sizeof(Object_51) == 0x8);
struct Object_52 {
    u8 unknown_0[0x8];
    Ref<Object_53> field_8;
};
static_assert(sizeof(Object_52) == 0xC);
struct Object_53 {
    u8 unknown_0[0x4];
    Ref<DeviceClass> deviceClass_4;
};
static_assert(sizeof(Object_53) == 0x8);
struct Object_54 {
    u8 unknown_0[0x4];
    Ref<Object_55> field_4;
};
static_assert(sizeof(Object_54) == 0x8);
struct Object_55 {
    u8 unknown_0[0x8];
    Ref<Object_56> field_8;
};
static_assert(sizeof(Object_55) == 0xC);
struct Object_56 {
    u8 unknown_0[0x4];
    Ref<DeviceClass> deviceClass_4;
};
static_assert(sizeof(Object_56) == 0x8);
struct Object_57 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_57) == 0x8);
struct Object_58 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_58) == 0x8);
struct Object_59 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_59) == 0x10);
struct Object_60 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_60) == 0x10);
struct Object_61 {
    Ref<Object_12> field_0;
    Ref<Object_21> field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    u8 unknown_10[0x4];
    Ref<Object_21> field_14;
};
static_assert(sizeof(Object_61) == 0x18);
struct Object_62 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_64> field_8;
    s32 field_C;
    u32 field_10;
    s32 field_14;
    Ref<Object_63> field_18;
    s32 field_1C;
    Object_34 field_20;
};
static_assert(sizeof(Object_62) == 0x30);
struct Object_63 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_63) == 0x8);
struct Object_64 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_64) == 0x8);
struct Object_65 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_65) == 0x8);
struct Object_66 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0xC8];
    s32 field_D0;
    Object_34 field_D4;
};
static_assert(sizeof(Object_66) == 0xE4);
struct AwardTracker {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardTracker) == 0x4);
struct Object_68 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_68) == 0x4);
struct Object_69 {
    u8 unknown_0[0x4];
    Ref<Object_70> field_4;
};
static_assert(sizeof(Object_69) == 0x8);
struct Object_70 {
    u8 unknown_0[0x2FFC];
    Ref<InputManager> inputManager_2FFC;
};
static_assert(sizeof(Object_70) == 0x3000);
struct InputManager {
    u8 unknown_0[0xB];
    u8 field_B;
    u8 unknown_C[0x4];
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(InputManager) == 0x14);
struct Object_72 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_72) == 0x8);
struct Object_73 {
    u8 unknown_0[0xD4];
    Ref<GuiListbox> guiListbox_D4;
    u8 unknown_D8[0x14C];
    Ref<Object_74> field_224;
};
static_assert(sizeof(Object_73) == 0x228);
struct Object_74 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_74) == 0x4);
struct Object_75 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_75) == 0x4);
struct HudHintsScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudHintsScreen) == 0x4);
struct HudCounters {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudCounters) == 0x4);
struct Object_78 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_78) == 0x4);
struct Object_79 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_79) == 0x4);
struct Object_80 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_80) == 0x4);
struct Object_81 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_81) == 0x4);
struct Object_82 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_82) == 0x4);
struct GUI {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GUI) == 0x4);
struct Object_84 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_84) == 0x4);
struct Object_85 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_85) == 0x4);
struct Object_86 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_86) == 0x4);
struct Object_87 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_87) == 0x4);
struct Object_88 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_88) == 0x2C);
struct DeviceClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DeviceClass) == 0x4);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct PowerUpManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PowerUpManager) == 0x4);
#pragma pack(pop)
}
