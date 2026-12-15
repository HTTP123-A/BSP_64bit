// xscene455710_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene455710 {
#pragma pack(push, 1)
struct Object_1;
struct Object_3;
struct Bad_alloc_std;
struct Exception_std;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct SceneRegistry;
struct Object_18;
struct Object_20;
struct Object_21;
struct AmmoTypeSubscription;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct SceneRegistryVector;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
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
struct MBombPlatform;

struct Object_1 {
    Ref<Object_1> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    String field_C;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    u8 unknown_24[0x1];
    u8 field_25;
    u8 unknown_26[0x2];
};
static_assert(sizeof(Object_1) == 0x28);
struct Object_3 {
    Ref<Object_3> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    String field_C;
    u8 unknown_14[0x8];
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    u8 unknown_28[0x1];
    u8 field_29;
    u8 unknown_2A[0x2];
};
static_assert(sizeof(Object_3) == 0x2C);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_6 {
    u8 unknown_0[0x8];
    Ref<s32> field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    s32 field_0;
    Ref<s32> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct SceneRegistry {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(SceneRegistry) == 0xC);
struct Object_18 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct AmmoTypeSubscription {
    s32 vtable;
    s32 values;
    s32 field_8;
    s32 entity;
    Object_20 field_10;
    s32 ammoType;
    Object_21 field_20;
};
static_assert(sizeof(AmmoTypeSubscription) == 0x2C);
struct Object_22 {
    Ref<Object_22> field_0;
    Ref<Object_22> field_4;
    Ref<Object_22> field_8;
    u8 unknown_C[0x3];
    u8 field_F;
};
static_assert(sizeof(Object_22) == 0x10);
struct Object_23 {
    Ref<Object_23> field_0;
    Ref<Object_23> field_4;
    Ref<Object_23> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_23) == 0x14);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct Object_27 {
    Ref<Object_27> field_0;
};
static_assert(sizeof(Object_27) == 0x4);
struct SceneRegistryVector {
    u8 unknown_0[0x8];
    Ref<Object_30> field_8;
};
static_assert(sizeof(SceneRegistryVector) == 0xC);
struct Object_29 {
    s32 field_0;
    Ref<Object_30> field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct Object_32 {
    u8 unknown_0[0x20];
    s32 field_20;
};
static_assert(sizeof(Object_32) == 0x24);
struct Object_34 {
    Ref<MBombPlatform> mBombPlatform_0;
    u32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct WeaponController {
    u8 unknown_0[0x974];
    Object_34 field_974;
    u8 unknown_97C[0x18];
    s32 field_994;
};
static_assert(sizeof(WeaponController) == 0x998);
struct Object_35 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_35) == 0xC);
struct Object_36 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_37) == 0x8);
struct Object_38 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_38) == 0xC);
struct Object_39 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_39) == 0x8);
struct Object_40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_40) == 0x4);
struct Object_41 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct Object_42 {
    Ref<Object_41> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_42) == 0x8);
struct Object_43 {
    Ref<Object_41> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_43) == 0x8);
struct MBombPlatform {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MBombPlatform) == 0x4);
#pragma pack(pop)
}
