// xplanes6bfb90_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes6bfb90 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct AirOpsBlock;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct AirOpsCallbackList8888;
struct Object_24;
struct Object_25;
struct Object_26;
struct Bad_alloc_std;
struct Object_28;
struct Object_29;
struct AirOps;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct MotherShipSite;
struct Object_36;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    Ref<Object_2> field_0;
    Ref<Object_2> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_3) == 0x18);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_5) == 0x18);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_6) == 0x14);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_7) == 0x14);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_8) == 0x18);
struct AirOpsBlock {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(AirOpsBlock) == 0x18);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_11) == 0x14);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_15) == 0x14);
struct Object_16 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    s32 field_0;
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    Ref<Object_21> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    Ref<Object_22> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct AirOpsCallbackList8888 {
    u8 unknown_0[0x14];
    u32 field_14;
};
static_assert(sizeof(AirOpsCallbackList8888) == 0x18);
struct Object_24 {
    u32 field_0;
    Ref<Object_25> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    Ref<Object_25> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_26 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_26) == 0x14);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_28 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_28) == 0xC);
struct Object_29 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_29) == 0x14);
struct AirOps {
    u8 unknown_0[0x4C];
    s32 field_4C;
    u8 unknown_50[0x2C];
    Ref<Object_36> field_7C;
};
static_assert(sizeof(AirOps) == 0x80);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct Object_32 {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0x20];
    s32 field_2C;
};
static_assert(sizeof(Object_32) == 0x30);
struct Object_33 {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0x20];
    s32 field_2C;
};
static_assert(sizeof(Object_33) == 0x30);
struct Object_34 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x20];
    Ref<AirOps> airOps_28;
    s32 field_2C;
    u8 unknown_30[0x1C];
    s32 field_4C;
};
static_assert(sizeof(Object_34) == 0x50);
struct MotherShipSite {
    s32 field_0;
    u8 unknown_4[0x10];
    s32 field_14;
};
static_assert(sizeof(MotherShipSite) == 0x18);
struct Object_36 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_36) == 0x4);
#pragma pack(pop)
}
