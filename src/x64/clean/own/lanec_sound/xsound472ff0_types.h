// xsound472ff0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound472ff0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Bad_alloc_std;
struct Exception_std;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct RendererRecords16;
struct Object_11;
struct Object_12;
struct WeaponDirector;
struct BulletVisualClass;
struct Object_16;
struct LegacySboString;
struct Object_18;
struct Shipyard;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_27;
struct ShipyardSlot;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Observer;
struct Object_33;

struct Object_1 {
    s32 field_0;
    Ref<Object_2> field_4;
    Ref<Object_3> field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    Ref<Object_3> field_0;
    Ref<Object_2> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_6 {
    s32 field_0;
    u8 unknown_4[0x48];
    u32 field_4C;
};
static_assert(sizeof(Object_6) == 0x50);
struct Object_7 {
    s32 field_0;
    float field_4;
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
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
};
static_assert(sizeof(Object_7) == 0x4C);
struct Object_8 {
    u8 unknown_0[0x4C];
    u32 field_4C;
};
static_assert(sizeof(Object_8) == 0x50);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct RendererRecords16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RendererRecords16) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    float field_0;
    float field_4;
    float field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct BulletVisualClass {
    s32 field_0;
    String field_4;
    u8 unknown_C[0x1C];
    Ref<Object_16> field_28;
};
static_assert(sizeof(BulletVisualClass) == 0x2C);
struct Object_16 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_16) == 0x18);
struct LegacySboString {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(LegacySboString) == 0x20);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Shipyard {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Shipyard) == 0x14);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_20) == 0x14);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Object_22 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_27 {
    u8 field_0;
};
static_assert(sizeof(Object_27) == 0x1);
struct ShipyardSlot {
    u8 unknown_0[0x4C];
    Object_27 field_4C;
    u8 unknown_4D[0x3];
    Ref<Object_33> field_50;
    s32 field_54;
};
static_assert(sizeof(ShipyardSlot) == 0x58);
struct Object_28 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_28) == 0x10);
struct Object_29 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    Ref<Shipyard> shipyard_14;
};
static_assert(sizeof(Object_29) == 0x18);
struct Object_30 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x18];
    s32 field_2C;
    s32 field_30;
    u8 unknown_34[0x14];
    Ref<Observer> observer_48;
};
static_assert(sizeof(Object_30) == 0x4C);
struct Object_31 {
    Ref<Observer> observer_0;
    u8 unknown_4[0x48];
    u32 field_4C;
};
static_assert(sizeof(Object_31) == 0x50);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_33 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_33) == 0x10);
#pragma pack(pop)
}
