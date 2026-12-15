// xscript43f880_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript43f880 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Bad_alloc_std;
struct Object_10;
struct Object_11;
struct Object_13;
struct Object_14;
struct Object_15;
struct PowerupClass;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_24;
struct HudPlaneScreen;
struct Object_25;
struct Plane;
struct Object_28;
struct Object_27;
struct Object_29;
struct Object_30;
struct AirFieldLockSingleton;
struct Object_33;
struct Object_34;
struct WeaponController;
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
struct Object_50;
struct Object_49;
struct Object_51;
struct Object_52;
struct Object_53;
struct Object_54;
struct Object_55;
struct Object_56;
struct Object_57;
struct GuiWidget;

struct Object_1 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_1) == 0x4);
struct Object_2 {
    Ref<Object_3> field_0;
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    u32 field_4;
    u32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_10 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0xC];
    u8 field_20;
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_11) == 0x24);
struct Object_13 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    Ref<Object_13> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    Ref<Object_13> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct PowerupClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PowerupClass) == 0x4);
struct Object_17 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0xC];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_17) == 0x1C);
struct Object_18 {
    Ref<Object_21> field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_18) == 0x14);
struct Object_19 {
    Ref<Object_21> field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct Object_20 {
    float field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_20) == 0x14);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0xC];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_22) == 0x1C);
struct Object_24 {
    Ref<Object_56> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct HudPlaneScreen {
    u8 unknown_0[0x10];
    Object_24 samples;
    u8 unknown_18[0x70];
    Ref<Object_57> field_88;
    u8 unknown_8C[0xC];
    Ref<Ref<Object_29>> field_98;
    s32 field_9C;
    u8 unknown_A0[0x8];
    Ref<Ref<GuiWidget>> field_A8;
    u8 unknown_AC[0xBC];
    Ref<Plane> plane_168;
    u8 unknown_16C[0x24];
    u8 field_190;
    u8 unknown_191[0x3];
};
static_assert(sizeof(HudPlaneScreen) == 0x194);
struct Object_25 {
    float field_0;
    Ref<Object_29> field_4;
    s32 field_8;
    Ref<s32> field_C;
    Ref<u32> field_10;
    u32 field_14;
    u32 field_18;
    u8 unknown_1C[0x8];
    u32 field_24;
    u32 field_28;
    u32 field_2C;
    s32 field_30;
    s32 field_34;
    u8 unknown_38[0x4];
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    u8 unknown_4C[0x4];
    Ref<u32> field_50;
    s32 field_54;
    s32 field_58;
};
static_assert(sizeof(Object_25) == 0x5C);
struct Plane {
    u8 unknown_0[0x48];
    Ref<Object_27> parts;
};
static_assert(sizeof(Plane) == 0x4C);
struct Object_28 {
    float items_0[1];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_27 {
    u8 unknown_0[0x44];
    Ref<Object_27> field_44;
    u8 unknown_48[0x444];
    float field_48C;
    float field_490;
    u8 unknown_494[0x120];
    Object_28 field_5B4;
    u8 unknown_5B8[0x9C];
    u8 items_654[1];
    u8 unknown_655[0x3];
};
static_assert(sizeof(Object_27) == 0x658);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
    Ref<u32> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_30) == 0xC);
struct AirFieldLockSingleton {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(AirFieldLockSingleton) == 0x8);
struct Object_33 {
    Ref<Object_39> field_0;
    Ref<Object_42> field_4;
    Ref<Object_35> field_8;
    u8 unknown_C[0x4];
    u32 field_10;
};
static_assert(sizeof(Object_33) == 0x14);
struct Object_34 {
    Ref<Object_45> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct WeaponController {
    u8 unknown_0[0x974];
    u8 items_974[4];
    Object_33 field_978;
    u8 unknown_98C[0x8];
    s32 field_994;
};
static_assert(sizeof(WeaponController) == 0x998);
struct Object_35 {
    u8 unknown_0[0x3F8];
    Ref<Object_36> field_3F8;
};
static_assert(sizeof(Object_35) == 0x3FC);
struct Object_36 {
    u8 unknown_0[0x34];
    Ref<Object_37> field_34;
};
static_assert(sizeof(Object_36) == 0x38);
struct Object_37 {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0xD8];
    float field_E4;
};
static_assert(sizeof(Object_37) == 0xE8);
struct Object_38 {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0xD8];
    float field_E4;
};
static_assert(sizeof(Object_38) == 0xE8);
struct Object_39 {
    u8 unknown_0[0x3F8];
    Ref<Object_40> field_3F8;
};
static_assert(sizeof(Object_39) == 0x3FC);
struct Object_40 {
    u8 unknown_0[0x34];
    Ref<Object_41> field_34;
};
static_assert(sizeof(Object_40) == 0x38);
struct Object_41 {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0xD8];
    float field_E4;
};
static_assert(sizeof(Object_41) == 0xE8);
struct Object_42 {
    u8 unknown_0[0x3F8];
    Ref<Object_43> field_3F8;
};
static_assert(sizeof(Object_42) == 0x3FC);
struct Object_43 {
    u8 unknown_0[0x34];
    Ref<Object_44> field_34;
};
static_assert(sizeof(Object_43) == 0x38);
struct Object_44 {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0xD8];
    float field_E4;
};
static_assert(sizeof(Object_44) == 0xE8);
struct Object_45 {
    u8 unknown_0[0x3F8];
    Ref<Object_46> field_3F8;
};
static_assert(sizeof(Object_45) == 0x3FC);
struct Object_46 {
    u8 unknown_0[0x34];
    Ref<Object_47> field_34;
};
static_assert(sizeof(Object_46) == 0x38);
struct Object_47 {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0xD8];
    float field_E4;
};
static_assert(sizeof(Object_47) == 0xE8);
struct Object_48 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_48) == 0x8);
struct Object_50 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_50) == 0xC);
struct Object_49 {
    Ref<Object_49> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u8 unknown_C[0x4];
    Object_50 field_10;
    u8 unknown_1C[0x1];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_49) == 0x20);
struct Object_51 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_51) == 0x10);
struct Object_52 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_52) == 0x14);
struct Object_53 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<Object_52> field_10;
    Ref<Object_52> field_14;
    Ref<Object_52> field_18;
    Ref<Object_51> field_1C;
};
static_assert(sizeof(Object_53) == 0x20);
struct Object_54 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_54) == 0xC);
struct Object_55 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_55) == 0x8);
struct Object_56 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_56) == 0x4);
struct Object_57 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_57) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
#pragma pack(pop)
}
