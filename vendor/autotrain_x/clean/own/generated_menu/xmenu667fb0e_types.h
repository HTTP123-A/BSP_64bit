// xmenu667fb0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu667fb0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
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
struct Object_13;
struct Object_14;
struct Object_16;
struct StringVectorHolder;
struct Object_18;
struct Object_17;
struct Object_19;
struct Object_21;
struct IntListIntRecord;
struct Object_22;
struct HudSupportManagerScreen;
struct Object_24;
struct UnitInstance;
struct Object_26;
struct Object_28;
struct Object_27;
struct Object_29;
struct Object_31;
struct Length_error_std;
struct HudSupportManager;
struct Object_34;
struct Object_33;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct SizedStoragePool;
struct Object_42;
struct Object_43;
struct SupportSite;
struct Object_45;
struct Object_46;
struct Object_47;
struct Object_48;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    u32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    u32 field_C;
    u32 field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_3) == 0x18);
struct Object_4 {
    Ref<Object_1> field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    Ref<Object_6> field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    Ref<Object_8> field_0;
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    Ref<Object_12> field_0;
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    Ref<Object_14> field_0;
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct StringVectorHolder {
    s32 field_0;
    u8 unknown_4[0x8];
    Object_16 field_C;
};
static_assert(sizeof(StringVectorHolder) == 0x1C);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_17 {
    u8 unknown_0[0x4];
    Object_18 field_4;
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_19 {
    Ref<Object_19> field_0;
    Ref<Object_19> field_4;
    Ref<Object_19> field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct IntListIntRecord {
    s32 field_0;
    Object_21 field_4;
    u8 unknown_C[0x4];
    s32 field_10;
};
static_assert(sizeof(IntListIntRecord) == 0x14);
struct Object_22 {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0x8];
    s32 field_10;
};
static_assert(sizeof(Object_22) == 0x14);
struct HudSupportManagerScreen {
    u8 unknown_0[0x1F4];
    s32 field_1F4;
    u8 unknown_1F8[0x10C];
    Ref<Object_26> selectedNode;
    u8 unknown_308[0x44];
    s32 field_34C;
    u8 unknown_350[0x4];
    Ref<Object_27> field_354;
};
static_assert(sizeof(HudSupportManagerScreen) == 0x358);
struct Object_24 {
    u8 unknown_0[0xC];
    s32 field_C;
    Ref<UnitInstance> unitInstance_10;
    u32 field_14;
    u8 unknown_18[0x8];
    s32 field_20;
};
static_assert(sizeof(Object_24) == 0x24);
struct UnitInstance {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
};
static_assert(sizeof(UnitInstance) == 0x60);
struct Object_26 {
    u8 unknown_0[0x8];
    Ref<UnitInstance> unitInstance_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_28 {
    Ref<UnitInstance> unitInstance_0;
    u32 field_4;
    u8 unknown_8[0x8];
    s32 field_10;
};
static_assert(sizeof(Object_28) == 0x14);
struct Object_27 {
    u8 unknown_0[0x8];
    Object_28 field_8;
};
static_assert(sizeof(Object_27) == 0x1C);
struct Object_29 {
    s32 field_0;
    Object_21 field_4;
    u8 unknown_C[0x4];
    s32 field_10;
};
static_assert(sizeof(Object_29) == 0x14);
struct Object_31 {
    u8 unknown_0[0x4];
    Ref<Object_43> field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct Length_error_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Length_error_std) == 0x4);
struct HudSupportManager {
    u8 unknown_0[0x40];
    Object_31 field_40;
    u8 unknown_48[0x4];
    s32 field_4C;
    Object_18 field_50;
    u8 unknown_5C[0x2F8];
    Ref<Object_37> field_354;
    u8 unknown_358[0x18];
    Length_error_std field_370;
    Ref<Object_39> field_374;
    s32 field_378;
};
static_assert(sizeof(HudSupportManager) == 0x37C);
struct Object_34 {
    u8 field_0;
    Ref<HudSupportManager> hudSupportManager_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_33 {
    u8 unknown_0[0x3];
    u8 items_3[5];
    u32 field_8;
    s32 field_C;
    s32 field_10;
    String field_14;
    String field_1C;
    Ref<Object_31> field_24;
    Ref<Object_43> field_28;
    u8 unknown_2C[0x4];
    Ref<Object_40> field_30;
    u8 unknown_34[0x4];
    Ref<Object_43> field_38;
    u32 field_3C;
    u8 unknown_40[0x4];
    u32 field_44;
    u8 unknown_48[0x4];
    u32 field_4C;
    Ref<Object_40> field_50;
    u32 field_54;
    u32 field_58;
    Ref<Object_42> field_5C;
    s32 field_60;
    s32 field_64;
    u32 field_68;
    u8 unknown_6C[0x8];
    s32 field_74;
};
static_assert(sizeof(Object_33) == 0x78);
struct Object_36 {
    u8 unknown_0[0x18CC];
    Ref<Object_48> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_36) == 0x18F0);
struct Object_37 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_37) == 0xC);
struct Object_38 {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(Object_38) == 0x14);
struct Object_39 {
    Ref<Object_39> field_0;
    Ref<Object_39> field_4;
};
static_assert(sizeof(Object_39) == 0x8);
struct Object_40 {
    Ref<Object_40> field_0;
    Ref<Object_40> field_4;
    Ref<SupportSite> supportSite_8;
};
static_assert(sizeof(Object_40) == 0xC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_42 {
    Ref<Object_42> field_0;
    Ref<Object_42> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_42) == 0xC);
struct Object_43 {
    Ref<Object_43> field_0;
    u8 unknown_4[0x8];
    u16 field_C;
    u8 unknown_E[0x2];
    s32 field_10;
    Object_18 field_14;
};
static_assert(sizeof(Object_43) == 0x20);
struct SupportSite {
    u8 unknown_0[0x3C];
    Ref<Object_45> field_3C;
    u8 unknown_40[0x14];
    s32 field_54;
    u8 unknown_58[0x11C];
    u16 field_174;
    u8 unknown_176[0x1CE];
    Ref<Object_47> field_344;
};
static_assert(sizeof(SupportSite) == 0x348);
struct Object_45 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_45) == 0x4);
struct Object_46 {
    u8 unknown_0[0x4];
    Ref<Object_43> field_4;
};
static_assert(sizeof(Object_46) == 0x8);
struct Object_47 {
    u8 unknown_0[0x54];
    s32 field_54;
};
static_assert(sizeof(Object_47) == 0x58);
struct Object_48 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_48) == 0x2C);
#pragma pack(pop)
}
