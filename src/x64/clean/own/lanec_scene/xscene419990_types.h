// xscene419990_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene419990 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Bad_alloc_std;
struct Object_7;
struct PointerVector;
struct HudWeaponGroupScreen;
struct Object_10;
struct Object_11;
struct Object_12;
struct EntityList;
struct Object_14;
struct LuaStateOwner;
struct Object_16;
struct Atmosphere;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct MBombPlatform;
struct Object_25;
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
struct Exception_std;
struct Object_38;
struct Object_40;
struct Object_39;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;
struct Object_46;
struct Object_47;
struct Object_48;
struct Object_49;
struct Object_50;
struct Object_51;
struct Object_52;
struct Object_53;
struct Object_54;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    s32 field_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    Ref<Object_4> field_0;
    Ref<Ref<Object_4>> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_4>> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    Ref<Object_7> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_7 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct PointerVector {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PointerVector) == 0xC);
struct HudWeaponGroupScreen {
    u8 unknown_0[0x20];
    Ref<Object_10> entries;
    s32 field_24;
};
static_assert(sizeof(HudWeaponGroupScreen) == 0x28);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    Ref<Object_12> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct EntityList {
    s32 field_0;
    Ref<Object_14> field_4;
    Ref<Object_14> field_8;
};
static_assert(sizeof(EntityList) == 0xC);
struct Object_14 {
    Ref<Object_14> field_0;
    Ref<Object_14> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct LuaStateOwner {
    u8 unknown_0[0x4];
    Ref<Object_16> state;
};
static_assert(sizeof(LuaStateOwner) == 0x8);
struct Object_16 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct Atmosphere {
    u8 unknown_0[0x3C];
    s32 field_3C;
};
static_assert(sizeof(Atmosphere) == 0x40);
struct Object_18 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct Object_23 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct MBombPlatform {
    u8 unknown_0[0x48];
    Ref<Object_25> field_48;
    u8 unknown_4C[0x3A4];
    Ref<Object_54> field_3F0;
    u8 unknown_3F4[0x4];
    Ref<Object_27> field_3F8;
};
static_assert(sizeof(MBombPlatform) == 0x3FC);
struct Object_25 {
    u8 unknown_0[0x44];
    Ref<Object_25> field_44;
    u8 unknown_48[0x2CC];
    Ref<Object_26> field_314;
};
static_assert(sizeof(Object_25) == 0x318);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct Object_27 {
    u8 unknown_0[0x34];
    Ref<Object_26> field_34;
};
static_assert(sizeof(Object_27) == 0x38);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct Object_30 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct Object_33 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_33) == 0xC);
struct Object_34 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x8];
    u8 field_1C;
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_36) == 0x20);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_38 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_38) == 0x10);
struct Object_40 {
    s32 field_0;
};
static_assert(sizeof(Object_40) == 0x4);
struct Object_39 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Object_40 field_10;
    Ref<Object_44> field_14;
};
static_assert(sizeof(Object_39) == 0x18);
struct Object_41 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<Object_39> field_10;
    Ref<Object_39> field_14;
    Ref<Object_39> field_18;
    Ref<Object_38> field_1C;
};
static_assert(sizeof(Object_41) == 0x20);
struct Object_42 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_42) == 0x10);
struct Object_43 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_43) == 0x10);
struct Object_44 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_44) == 0x10);
struct Object_45 {
    Ref<Object_48> field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_45) == 0x14);
struct Object_46 {
    Ref<Object_48> field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_46) == 0x10);
struct Object_47 {
    u8 unknown_0[0x10];
    u32 field_10;
};
static_assert(sizeof(Object_47) == 0x14);
struct Object_48 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_48) == 0x8);
struct Object_49 {
    Ref<Object_53> field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_49) == 0x14);
struct Object_50 {
    Ref<Object_53> field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_50) == 0x14);
struct Object_51 {
    float field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_51) == 0x14);
struct Object_52 {
    float field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_52) == 0x14);
struct Object_53 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_53) == 0x8);
struct Object_54 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_54) == 0x4);
#pragma pack(pop)
}
