// xai80b310_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai80b310 {
#pragma pack(push, 1)
struct TurnPathPlanner;
struct Object_2;
struct Object_4;
struct BSP;
struct Object_5;
struct TurnPathSegment;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct SubmarineUnit;
struct UnitHelmEstimator;
struct WeaponDirector;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_22;
struct SessionMessage;
struct BitCursor;
struct Object_24;
struct TurningGun;
struct UnitInstance;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;

struct TurnPathPlanner {
    s32 field_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    s32 field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(TurnPathPlanner) == 0x3C);
struct Object_2 {
    float field_0;
    float field_4;
    u8 unknown_8[0x4];
    float field_C;
    u8 unknown_10[0xC];
    float field_1C;
    float field_20;
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
    float field_2C;
    float field_30;
    u8 unknown_34[0x10];
    u32 field_44;
};
static_assert(sizeof(Object_2) == 0x48);
struct Object_4 {
    s32 field_0;
};
static_assert(sizeof(Object_4) == 0x4);
struct BSP {
    s32 model[1];
    Object_4 order;
    TurnPathPlanner field_8;
    u32 field_44;
    u8 unknown_48[0xC];
    float field_54;
    float field_58;
    u8 unknown_5C[0x4];
    float field_60;
    float field_64;
    u8 unknown_68[0x8];
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    float field_84;
    u8 unknown_88[0x10];
    float field_98;
    float field_9C;
    u8 unknown_A0[0x4];
    float field_A4;
    float field_A8;
    u8 unknown_AC[0x20];
    float field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    u8 field_E4;
    u8 unknown_E5[0x3];
    float field_E8;
    float field_EC;
};
static_assert(sizeof(BSP) == 0xF0);
struct Object_5 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    Ref<TurnPathPlanner> turnPathPlanner_14;
};
static_assert(sizeof(Object_5) == 0x18);
struct TurnPathSegment {
    s32 field_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    u8 field_38;
    u8 unknown_39[0x3];
    float field_3C;
    float field_40;
};
static_assert(sizeof(TurnPathSegment) == 0x44);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    u8 field_38;
    u8 unknown_39[0x3];
    float field_3C;
    float field_40;
};
static_assert(sizeof(Object_7) == 0x44);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    float field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    float field_10;
};
static_assert(sizeof(Object_10) == 0x14);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    u8 field_38;
    u8 unknown_39[0x3];
    float field_3C;
    float field_40;
};
static_assert(sizeof(Object_11) == 0x44);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    u8 field_38;
    u8 unknown_39[0x3];
    float field_3C;
    float field_40;
};
static_assert(sizeof(Object_12) == 0x44);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    u8 field_38;
    u8 unknown_39[0x3];
    float field_3C;
    float field_40;
};
static_assert(sizeof(Object_13) == 0x44);
struct Object_14 {
    float field_0;
    float field_4;
    u8 unknown_8[0x4];
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_14) == 0x14);
struct SubmarineUnit {
    u8 unknown_0[0xC0];
    Ref<Object_20> field_C0;
    u8 unknown_C4[0x474];
    Ref<Object_18> field_538;
    u8 unknown_53C[0x1FC];
    s32 field_738;
    u8 unknown_73C[0x28C];
    float field_9C8;
    float field_9CC;
};
static_assert(sizeof(SubmarineUnit) == 0x9D0);
struct UnitHelmEstimator {
    float field_0;
    u32 field_4;
    u32 field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(UnitHelmEstimator) == 0x18);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct Object_18 {
    u8 unknown_0[0x50];
    Ref<Object_19> field_50;
    u8 unknown_54[0x4C];
    float field_A0;
    float field_A4;
};
static_assert(sizeof(Object_18) == 0xA8);
struct Object_19 {
    u8 unknown_0[0x28];
    float field_28;
    u8 unknown_2C[0x4];
    float field_30;
    float field_34;
    u8 unknown_38[0x4];
    float field_3C;
};
static_assert(sizeof(Object_19) == 0x40);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    u8 unknown_8[0x19C4];
    Ref<Object_28> field_19CC;
    u8 unknown_19D0[0x614];
    s32 field_1FE4;
};
static_assert(sizeof(Object_20) == 0x1FE8);
struct Object_22 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_22) == 0x4);
struct SessionMessage {
    u8 unknown_0[0x1C];
    Ref<Object_24> direction;
    u8 entries[3];
    u8 unknown_23[0x1];
    u8 items_24[3];
    u8 unknown_27[0x1];
    u8 items_28[3];
    u8 unknown_2B[0x5];
    u8 items_30[3];
    u8 unknown_33[0x1];
    u8 items_34[3];
    u8 unknown_37[0x5];
    u8 items_3C[3];
    u8 unknown_3F[0x1];
    u8 items_40[3];
    u8 unknown_43[0x1];
    u8 items_44[3];
    u8 unknown_47[0x1];
    u32 field_48;
};
static_assert(sizeof(SessionMessage) == 0x4C);
struct BitCursor {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(BitCursor) == 0x10);
struct Object_24 {
    u8 unknown_0[0x48];
    Ref<TurningGun> turningGun_48;
};
static_assert(sizeof(Object_24) == 0x4C);
struct TurningGun {
    u8 unknown_0[0x44];
    Ref<TurningGun> turningGun_44;
};
static_assert(sizeof(TurningGun) == 0x48);
struct UnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitInstance) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    u8 unknown_0[0x21C];
    s32 field_21C;
    Ref<Object_29> field_220;
};
static_assert(sizeof(Object_28) == 0x224);
struct Object_29 {
    u8 unknown_0[0x4];
    Ref<Object_29> field_4;
    Ref<Object_30> field_8;
};
static_assert(sizeof(Object_29) == 0xC);
struct Object_30 {
    u8 unknown_0[0x310];
    Ref<Object_31> field_310;
    u8 unknown_314[0x1E4];
    Ref<UnitInstance> unitInstance_4F8;
};
static_assert(sizeof(Object_30) == 0x4FC);
struct Object_31 {
    u8 unknown_0[0x38];
    s32 field_38;
};
static_assert(sizeof(Object_31) == 0x3C);
#pragma pack(pop)
}
