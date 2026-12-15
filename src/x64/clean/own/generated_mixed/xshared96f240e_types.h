// xshared96f240e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared96f240e {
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
struct KillSubscription;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct ExitZoneSubscription;
struct Object_18;
struct HitSubscription;
struct Object_20;
struct SystemOptions;
struct Vtable_D1D20C;
struct Object_23;
struct Object_24;
struct Object_25;
struct StdBasicStreambuf;
struct LegacySboString;
struct Object_29;
struct Object_27;
struct Object_30;
struct Object_31;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    u8 unknown_0[0x8];
    float field_8;
    float field_C;
    s32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct Object_3 {
    u32 field_0;
    float field_4;
    float field_8;
    Ref<Object_6> field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
    Ref<Object_4> field_8;
    u32 field_C;
    u32 field_10;
    u8 unknown_14[0x9];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_4) == 0x20);
struct Object_5 {
    Ref<Object_1> field_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    Ref<Object_7> field_0;
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    Ref<Object_7> field_0;
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Object_10> field_4;
    Ref<Object_10> field_8;
    s32 field_C;
    u8 unknown_10[0x1];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_10) == 0x14);
struct KillSubscription {
    u8 unknown_0[0x4];
    Object_7 values;
    s32 conditions;
};
static_assert(sizeof(KillSubscription) == 0x10);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    Ref<Object_12> field_0;
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 field_0;
};
static_assert(sizeof(Object_14) == 0x1);
struct Object_15 {
    Ref<Object_12> field_0;
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    Ref<Object_16> field_0;
    Ref<Object_16> field_4;
    Ref<Object_16> field_8;
    u8 field_C;
    u8 unknown_D[0x1];
    u8 field_E;
    u8 unknown_F[0x1];
};
static_assert(sizeof(Object_16) == 0x10);
struct ExitZoneSubscription {
    u8 unknown_0[0x4];
    Object_12 values;
    s32 entity;
};
static_assert(sizeof(ExitZoneSubscription) == 0x10);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct HitSubscription {
    u8 unknown_0[0x4];
    u32 values;
    s32 field_8;
    s32 target;
};
static_assert(sizeof(HitSubscription) == 0x10);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct SystemOptions {
    s32 field_0;
};
static_assert(sizeof(SystemOptions) == 0x4);
struct Vtable_D1D20C {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vtable_D1D20C) == 0x4);
struct Object_23 {
    Ref<Object_24> field_0;
    u8 unknown_4[0x4];
    SystemOptions field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct StdBasicStreambuf {
    u8 unknown_0[0x20];
    Ref<Ref<u8>> field_20;
    u8 unknown_24[0xC];
    Ref<s32> field_30;
    u8 unknown_34[0x8];
    Ref<Object_31> field_3C;
    u8 unknown_40[0x4];
    u32 field_44;
    u8 unknown_48[0x4];
    s32 field_4C;
};
static_assert(sizeof(StdBasicStreambuf) == 0x50);
struct LegacySboString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LegacySboString) == 0x4);
struct Object_29 {
    u8 items_0[1];
};
static_assert(sizeof(Object_29) == 0x1);
struct Object_27 {
    u8 unknown_0[0x3];
    u8 field_3;
    Ref<Object_30> field_4;
    Ref<StdBasicStreambuf> stdBasicStreambuf_8;
    Ref<u8> field_C;
    u32 field_10;
    u8 unknown_14[0x4];
    u32 field_18;
    u8 unknown_1C[0x4];
    LegacySboString field_20;
    Object_29 field_24;
    u8 unknown_25[0xF];
    s32 field_34;
    u32 field_38;
};
static_assert(sizeof(Object_27) == 0x3C);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
#pragma pack(pop)
}
