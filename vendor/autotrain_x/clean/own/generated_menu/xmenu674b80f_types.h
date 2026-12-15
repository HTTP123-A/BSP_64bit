// xmenu674b80f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu674b80f {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Length_error_std;
struct HudSupportManagerScreen;
struct Object_6;
struct AwardTracker;
struct Object_8;
struct Object_10;
struct Object_9;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct AirOps;
struct Shipyard;
struct Object_20;
struct Game;
struct Object_22;
struct Object_23;
struct Object_24;
struct GUI;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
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
struct Object_48;
struct GuiText;
struct Object_50;
struct Object_51;
struct Object_52;
struct Object_53;
struct Object_54;
struct Object_55;
struct HudPowerupManagerScreen;
struct HudCounters;
struct Object_58;
struct DeviceClass;
struct Object_60;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Ref<char>> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Length_error_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Length_error_std) == 0x4);
struct HudSupportManagerScreen {
    u8 unknown_0[0xA];
    u8 field_A;
    u8 unknown_B[0x1];
    float field_C;
    u8 unknown_10[0x20];
    u8 field_30;
    u8 unknown_31[0x1F];
    u32 field_50;
    Ref<char> sizedStoragePool_54;
    s32 field_58;
    s32 field_5C;
    u8 unknown_60[0x11];
    u8 field_71;
    u8 unknown_72[0x6];
    Ref<Object_45> field_78;
    u8 unknown_7C[0x74];
    Ref<Object_43> field_F0;
    Ref<Object_17> field_F4;
    u8 unknown_F8[0x34];
    Ref<Object_46> field_12C;
    Ref<Object_47> field_130;
    Ref<Object_17> field_134;
    u8 unknown_138[0x20];
    Ref<GUI> gui_158;
    u8 unknown_15C[0x10];
    Ref<Object_48> panel;
    Ref<GuiText> guiText_170;
    u8 unknown_174[0x4];
    Ref<Object_50> field_178;
    u8 unknown_17C[0x14];
    Ref<Object_51> field_190;
    u8 unknown_194[0x14];
    Ref<GuiText> text;
    u8 unknown_1AC[0x4];
    Ref<Object_52> field_1B0;
    u8 unknown_1B4[0x10];
    Ref<Object_53> field_1C4;
    Ref<Object_54> field_1C8;
    Ref<Object_20> field_1CC;
    u8 unknown_1D0[0xC];
    u8 field_1DC;
    u8 field_1DD;
    u8 unknown_1DE[0x2];
    float field_1E0;
    u8 field_1E4;
    u8 unknown_1E5[0x3];
    float field_1E8;
    u8 unknown_1EC[0x8];
    s32 field_1F4;
    u8 unknown_1F8[0x24];
    s32 field_21C;
    u8 unknown_220[0x80];
    Ref<Object_27> field_2A0;
    u8 unknown_2A4[0xD];
    u8 field_2B1;
    u8 unknown_2B2[0x6];
    float field_2B8;
    float field_2BC;
    u8 field_2C0;
    u8 field_2C1;
    u8 unknown_2C2[0x2];
    s32 field_2C4;
    u8 unknown_2C8[0x4];
    u8 field_2CC;
    u8 unknown_2CD[0x1B];
    Ref<Ref<Object_26>> field_2E8;
    s32 field_2EC;
    u8 unknown_2F0[0x10];
    Object_2 entryCursor;
    s32 cursorIndex;
    s32 field_30C;
    s32 field_310;
    s32 field_314;
    u8 unknown_318[0xC];
    s32 field_324;
    u8 unknown_328[0x4];
    s32 field_32C;
    u8 unknown_330[0x4];
    s32 field_334;
    u8 unknown_338[0x14];
    s32 field_34C;
    u32 siteCursor;
    Ref<Object_9> field_354;
    Ref<Object_55> field_358;
    Object_3 field_35C;
    u8 unknown_364[0x4];
    s32 field_368;
    u8 unknown_36C[0x4];
    Length_error_std field_370;
    Ref<Object_24> field_374;
    u8 unknown_378[0x8];
    Ref<Ref<Object_34>> field_380;
    s32 field_384;
    u8 unknown_388[0x1C];
    Ref<Object_35> field_3A4;
    u8 field_3A8;
    u8 unknown_3A9[0x13];
    Ref<Object_8> field_3BC;
    s32 field_3C0;
    u8 unknown_3C4[0x18];
    u8 field_3DC;
    u8 unknown_3DD[0x1B];
    s32 field_3F8;
};
static_assert(sizeof(HudSupportManagerScreen) == 0x3FC);
struct Object_6 {
    u8 unknown_0[0x54];
    Ref<Object_44> field_54;
    u8 unknown_58[0x68];
    Ref<HudPowerupManagerScreen> hudPowerupManagerScreen_C0;
    u8 unknown_C4[0x4];
    Ref<HudCounters> hudCounters_C8;
};
static_assert(sizeof(Object_6) == 0xCC);
struct AwardTracker {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardTracker) == 0x4);
struct Object_8 {
    Ref<Object_8> field_0;
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_10 {
    Ref<Object_55> field_0;
    u32 field_4;
    u8 unknown_8[0x8];
    s32 field_10;
};
static_assert(sizeof(Object_10) == 0x14);
struct Object_9 {
    u8 unknown_0[0x8];
    Object_10 field_8;
};
static_assert(sizeof(Object_9) == 0x1C);
struct Object_11 {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(Object_11) == 0x14);
struct Object_12 {
    u8 unknown_0[0x74];
    Ref<Object_13> field_74;
};
static_assert(sizeof(Object_12) == 0x78);
struct Object_13 {
    u8 unknown_0[0x34];
    Ref<Object_14> field_34;
};
static_assert(sizeof(Object_13) == 0x38);
struct Object_14 {
    u8 unknown_0[0x7C];
    Ref<void> field_7C;
    u8 unknown_80[0x10];
    s32 field_90;
    s32 field_94;
    s32 field_98;
    s32 field_9C;
};
static_assert(sizeof(Object_14) == 0xA0);
struct Object_15 {
    u8 unknown_0[0x8];
    Ref<Object_16> field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Object_16) == 0x60);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct AirOps {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirOps) == 0x4);
struct Shipyard {
    u8 unknown_0[0x72C];
    AirOps field_72C;
    u8 unknown_730[0xA58];
    AirOps field_1188;
};
static_assert(sizeof(Shipyard) == 0x118C);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Game {
    u8 unknown_0[0x18CC];
    Ref<Object_58> players[1];
    u8 unknown_18D0[0x1C];
    s32 localPlayer;
};
static_assert(sizeof(Game) == 0x18F0);
struct Object_22 {
    u8 unknown_0[0x1];
    char field_1;
    u8 unknown_2[0xE];
};
static_assert(sizeof(Object_22) == 0x10);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_23>> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct GUI {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GUI) == 0x4);
struct Object_26 {
    u8 unknown_0[0x8];
    Ref<Object_27> field_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_27 {
    u8 unknown_0[0x134];
    s32 field_134;
};
static_assert(sizeof(Object_27) == 0x138);
struct Object_28 {
    u8 unknown_0[0x4];
    Ref<Object_29> field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    u8 unknown_0[0x8];
    Ref<Object_30> field_8;
};
static_assert(sizeof(Object_29) == 0xC);
struct Object_30 {
    u8 unknown_0[0x4];
    Ref<DeviceClass> deviceClass_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    u8 unknown_0[0x4];
    Ref<Object_32> field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct Object_32 {
    u8 unknown_0[0x8];
    Ref<Object_33> field_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct Object_33 {
    u8 unknown_0[0x4];
    Ref<DeviceClass> deviceClass_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    u8 unknown_0[0x8];
    Ref<Object_35> field_8;
};
static_assert(sizeof(Object_34) == 0xC);
struct Object_35 {
    u8 unknown_0[0x134];
    s32 field_134;
};
static_assert(sizeof(Object_35) == 0x138);
struct Object_36 {
    u8 unknown_0[0x4];
    Ref<Object_37> field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    u8 unknown_0[0x8];
    Ref<Object_38> field_8;
};
static_assert(sizeof(Object_37) == 0xC);
struct Object_38 {
    u8 unknown_0[0x4];
    Ref<DeviceClass> deviceClass_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct Object_39 {
    u8 unknown_0[0x4];
    Ref<Object_40> field_4;
};
static_assert(sizeof(Object_39) == 0x8);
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
    u8 unknown_0[0x3C];
    Ref<Object_60> field_3C;
    u8 unknown_40[0x11C];
    s32 field_15C;
};
static_assert(sizeof(Object_42) == 0x160);
struct Object_43 {
    u32 table;
};
static_assert(sizeof(Object_43) == 0x4);
struct Object_44 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_44) == 0x8);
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
struct Object_48 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_48) == 0x4);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
struct Object_50 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_50) == 0x4);
struct Object_51 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_51) == 0x4);
struct Object_52 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_52) == 0x4);
struct Object_53 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_53) == 0x4);
struct Object_54 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_54) == 0x4);
struct Object_55 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_55) == 0x4);
struct HudPowerupManagerScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudPowerupManagerScreen) == 0x4);
struct HudCounters {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudCounters) == 0x4);
struct Object_58 {
    u8 unknown_0[0x28];
    Ref<Object_22> field_28;
};
static_assert(sizeof(Object_58) == 0x2C);
struct DeviceClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DeviceClass) == 0x4);
struct Object_60 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_60) == 0x4);
#pragma pack(pop)
}
