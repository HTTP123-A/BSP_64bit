// xships4b4b40_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships4b4b40 {
#pragma pack(push, 1)
struct ShipyardStockRecord;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Bad_alloc_std;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct BSP;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct ZMemoryPooledObject_iostdnet;
struct IHashable_iostdnet;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct TaggedLeaf;
struct Visitor;
struct Object_41;

struct ShipyardStockRecord {
    u8 unknown_0[0x4];
    s32 count;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(ShipyardStockRecord) == 0x24);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(Object_2) == 0x24);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    u32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
};
static_assert(sizeof(Object_3) == 0x20);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x10];
    s32 field_1C;
};
static_assert(sizeof(Object_4) == 0x20);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
};
static_assert(sizeof(Object_5) == 0x20);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
    s32 field_10;
    s32 field_14;
    u8 unknown_18[0x4];
    s32 field_1C;
    s32 field_20;
    Ref<ShipyardStockRecord> shipyardStockRecord_24;
};
static_assert(sizeof(Object_6) == 0x28);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    Ref<s32> field_14;
    s32 field_18;
};
static_assert(sizeof(Object_9) == 0x1C);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Object_10> field_4;
    Ref<Object_10> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x9];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_10) == 0x20);
struct Object_11 {
    Ref<Object_11> field_0;
    Ref<Object_11> field_4;
    Ref<Object_11> field_8;
    u8 unknown_C[0x11];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_11) == 0x20);
struct Object_12 {
    Ref<Object_8> field_0;
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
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
    u8 unknown_10[0x1];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_16) == 0x14);
struct Object_17 {
    Ref<Object_17> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u32 field_C;
    u8 unknown_10[0x11];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_17) == 0x24);
struct BSP {
    s32 model;
    s32 order;
    s32 field_8;
};
static_assert(sizeof(BSP) == 0xC);
struct Object_20 {
    s32 field_0;
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    s32 field_0;
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    s32 items_0[1];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    s32 field_0;
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    Ref<Object_25> field_0;
    Ref<Object_26> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    s32 field_0;
};
static_assert(sizeof(Object_26) == 0x4);
struct Object_27 {
    s32 items_0[1];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_30) == 0xC);
struct Object_31 {
    Ref<Object_29> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct ZMemoryPooledObject_iostdnet {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ZMemoryPooledObject_iostdnet) == 0xC);
struct IHashable_iostdnet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(IHashable_iostdnet) == 0x4);
struct Object_34 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_34) == 0xC);
struct Object_35 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_36) == 0xC);
struct Object_37 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_37) == 0x10);
struct Object_38 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_38) == 0x10);
struct TaggedLeaf {
    u8 unknown_0[0x30];
    s32 field_30;
};
static_assert(sizeof(TaggedLeaf) == 0x34);
struct Visitor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Visitor) == 0x4);
struct Object_41 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_41) == 0x4);
#pragma pack(pop)
}
