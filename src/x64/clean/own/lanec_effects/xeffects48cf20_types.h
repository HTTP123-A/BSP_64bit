// xeffects48cf20_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects48cf20 {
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
struct Bad_alloc_std;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Exception_std;
struct Object_19;
struct Object_21;
struct LegacySboString;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_29;
struct PlaneSquadron;
struct Unit;
struct Raw;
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

struct Object_1 {
    Ref<Object_3> field_0;
    u8 unknown_4[0x4];
    u32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    Ref<Object_3> field_0;
    float field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    s32 field_0;
    float field_4;
    u32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    s32 field_0;
    float field_4;
    u32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    s32 field_0;
    float field_4;
    u32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    s32 field_0;
    float field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_9 {
    Ref<Object_11> field_0;
    float field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    Ref<Object_11> field_0;
    float field_4;
    s32 field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    Ref<Object_8> field_10;
    s32 field_14;
};
static_assert(sizeof(Object_10) == 0x18);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    Ref<Object_13> field_0;
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    Ref<Object_13> field_0;
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    Ref<Object_16> field_0;
    Ref<Object_16> field_4;
    Ref<Object_16> field_8;
    u32 field_C;
    u8 unknown_10[0x11];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_16) == 0x24);
struct Object_17 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_19 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_21 {
    u8 items_0[1];
};
static_assert(sizeof(Object_21) == 0x1);
struct LegacySboString {
    u8 unknown_0[0x4];
    Object_21 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct Object_22 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
    Ref<Object_24> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_26 {
    Ref<Object_26> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    String field_C;
    u8 unknown_14[0x289];
    u8 field_29D;
    u8 unknown_29E[0x2];
};
static_assert(sizeof(Object_26) == 0x2A0);
struct Object_29 {
    Ref<Unit> unit_0;
    u32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct PlaneSquadron {
    u8 unknown_0[0x3CC];
    s32 field_3CC;
    s32 carrier[1];
    Object_29 field_3D4;
};
static_assert(sizeof(PlaneSquadron) == 0x3DC);
struct Unit {
    u8 unknown_0[0xC20];
    s32 field_C20;
    u8 unknown_C24[0x1];
    u8 field_C25;
    u8 unknown_C26[0x2];
};
static_assert(sizeof(Unit) == 0xC28);
struct Raw {
    u8 unknown_0[0x2C];
    float field_2C;
};
static_assert(sizeof(Raw) == 0x30);
struct Object_32 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_32) == 0x18);
struct Object_33 {
    u8 unknown_0[0x68];
    s32 field_68;
};
static_assert(sizeof(Object_33) == 0x6C);
struct Object_34 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_34) == 0xC);
struct Object_35 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_37) == 0xC);
struct Object_38 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_38) == 0xC);
struct Object_39 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_39) == 0x8);
struct Object_40 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_40) == 0x8);
struct Object_41 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_41) == 0x4);
struct Object_42 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_42) == 0x8);
#pragma pack(pop)
}
