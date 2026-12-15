#pragma once
#include "../auto/auto_support.h"

namespace game::h670020 {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_4;
struct HudSupportManagerScreen;
struct Object_5;
struct Object_8;
struct Object_9;
struct Object_7;
struct Object_11;
struct Object_10;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct GuiIcon;
struct Object_19;
struct Object_20;
struct Matrix;
struct Object_21;
struct Object_23;
struct Object_24;
struct GuiWidget;
struct EntityPose;
struct Object_27;
struct UnitInstance;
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

struct Object_2 {
    Ref<Object_34> field_0;
    u32 field_4;
    u8 unknown_8[0x8];
    Ref<Object_35> field_10;
    u8 unknown_14[0x2C];
    Ref<Object_36> field_40;
};
static_assert(sizeof(Object_2) == 0x44);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_33> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct HudSupportManagerScreen {
    u8 unknown_0[0x8C];
    Object_2 field_8C;
    u8 unknown_D0[0x5C];
    Ref<GuiWidget> guiWidget_12C;
    Ref<GuiWidget> guiWidget_130;
    Ref<GuiWidget> guiWidget_134;
    u8 unknown_138[0x94];
    Ref<GuiIcon> guiIcon_1CC;
    u8 unknown_1D0[0x24];
    s32 field_1F4;
    u8 unknown_1F8[0xC];
    u8 field_204;
    u8 unknown_205[0x83];
    u8 field_288;
    u8 unknown_289[0x3];
    float field_28C;
    u8 unknown_290[0x21];
    u8 field_2B1;
    u8 unknown_2B2[0x1E];
    float cursorDepth;
    u8 unknown_2D4[0x30];
    Ref<Object_19> selectedNode;
    s32 cursorIndex;
    s32 field_30C;
    u8 unknown_310[0x28];
    Object_3 allSites;
    u8 unknown_340[0x4];
    Object_4 sites;
    s32 field_34C;
    Ref<Object_4> siteCursor;
    Ref<Object_10> field_354;
    u8 unknown_358[0xA4];
    u32 markers;
    Ref<Object_24> field_400;
    u8 unknown_404[0x28];
    u32 field_42C;
    s32 field_430;
    u8 unknown_434[0x28];
    s32 field_45C;
};
static_assert(sizeof(HudSupportManagerScreen) == 0x460);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    float field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_8 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 field_3;
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    float field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_7 {
    u8 unknown_0[0x2];
    Object_8 field_2;
    u8 field_6;
    u8 field_7;
    Object_9 field_8;
    s32 field_10;
    String field_14;
    Ref<Object_37> field_1C;
    u32 field_20;
    Ref<Object_27> field_24;
    s32 field_28;
    Ref<GuiWidget> guiWidget_2C;
    String field_30;
    String field_38;
    float field_40;
    Ref<Object_24> field_44;
    float field_48;
    float field_4C;
    u32 field_50;
    float field_54;
    float field_58;
    u32 field_5C;
    s32 field_60;
    float field_64;
    float field_68;
    u8 unknown_6C[0x4];
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    u8 unknown_80[0x4];
    s32 field_84;
    u8 unknown_88[0x4];
    s32 field_8C;
    u32 field_90;
};
static_assert(sizeof(Object_7) == 0x94);
struct Object_11 {
    Ref<Object_37> field_0;
    u32 field_4;
    u8 unknown_8[0x8];
    Ref<GuiWidget> guiWidget_10;
};
static_assert(sizeof(Object_11) == 0x14);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Object_10> field_4;
    Object_11 field_8;
};
static_assert(sizeof(Object_10) == 0x1C);
struct Object_12 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x8];
    Ref<Object_16> field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0xCF1007];
    u8 field_CF100C;
    u8 unknown_CF100D[0x3];
};
static_assert(sizeof(Object_15) == 0xCF1010);
struct Object_16 {
    u8 unknown_0[0x3C];
    Ref<Object_38> field_3C;
};
static_assert(sizeof(Object_16) == 0x40);
struct Object_17 {
    Ref<Object_39> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct GuiIcon {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiIcon) == 0x4);
struct Object_19 {
    u8 unknown_0[0x8];
    Ref<Object_21> field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    float up;
    float field_14;
    float field_18;
    float w1;
    float forward;
    float field_24;
    float field_28;
    float w2;
    float place;
    float field_34;
    float field_38;
    float one;
};
static_assert(sizeof(Matrix) == 0x40);
struct Object_21 {
    u8 unknown_0[0x3C];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x34];
    Matrix field_74;
    u8 unknown_B4[0x14];
    u8 field_C8;
    u8 unknown_C9[0x3];
    float field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    float field_E4;
    float field_E8;
    float field_EC;
    float field_F0;
    float field_F4;
    float field_F8;
    float field_FC;
    float field_100;
    float field_104;
    float field_108;
    u8 field_10C;
    u8 unknown_10D[0x42B];
    Ref<Object_23> field_538;
};
static_assert(sizeof(Object_21) == 0x53C);
struct Object_23 {
    u8 unknown_0[0x70];
    u32 field_70;
    u8 unknown_74[0x60];
    s32 field_D4;
};
static_assert(sizeof(Object_23) == 0xD8);
struct Object_24 {
    Ref<Object_24> field_0;
    u8 unknown_4[0x8];
    Ref<Object_21> field_C;
    Ref<GuiWidget> guiWidget_10;
};
static_assert(sizeof(Object_24) == 0x14);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct EntityPose {
    u8 unknown_0[0xCC];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
struct Object_27 {
    Ref<Object_27> field_0;
    Ref<Object_27> field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct UnitInstance {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x4E0];
    Ref<Object_32> field_538;
};
static_assert(sizeof(UnitInstance) == 0x53C);
struct Object_29 {
    u8 unknown_0[0x3C];
    Ref<UnitInstance> unitInstance_3C;
};
static_assert(sizeof(Object_29) == 0x40);
struct Object_30 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    u8 unknown_0[0x18CC];
    Ref<Object_40> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_31) == 0x18F0);
struct Object_32 {
    u8 unknown_0[0x70];
    u32 field_70;
    u8 unknown_74[0x60];
    s32 field_D4;
};
static_assert(sizeof(Object_32) == 0xD8);
struct Object_33 {
    Ref<Object_33> field_0;
    u8 unknown_4[0x4];
    Ref<Object_37> field_8;
    u32 field_C;
    u8 unknown_10[0x8];
    Ref<GuiWidget> guiWidget_18;
};
static_assert(sizeof(Object_33) == 0x1C);
struct Object_34 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_34) == 0x4);
struct Object_35 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_35) == 0x4);
struct Object_36 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_36) == 0x4);
struct Object_37 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_37) == 0x4);
struct Object_38 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_38) == 0x4);
struct Object_39 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_39) == 0x4);
struct Object_40 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_40) == 0x2C);
#pragma pack(pop)
}
