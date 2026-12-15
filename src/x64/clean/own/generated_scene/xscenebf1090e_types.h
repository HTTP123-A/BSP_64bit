// xscenebf1090e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebf1090e {
#pragma pack(push, 1)
struct Substream;
struct Object_2;
struct ErrorContextMap;
struct Object_4;
struct Vtable_D68E68;
struct Object_6;
struct Object_8;
struct Object_7;
struct Object_10;
struct PhysicalProviderPool;
struct PhysicalProviderBlock;
struct Object_12;
struct Object_13;
struct Object_14;
struct PhysicalDirectory;
struct Object_16;
struct Object_17;
struct PhysicalReadRequest;
struct Object_20;
struct PhysicalPendingRecord;
struct Object_22;

struct Substream {
    s32 field_0;
    s32 field_4;
    Ref<Object_2> field_8;
    u8 unknown_C[0x4];
    u32 field_10;
    s32 field_14;
    u32 field_18;
    s32 field_1C;
    u32 field_20;
    s32 field_24;
};
static_assert(sizeof(Substream) == 0x28);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct ErrorContextMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ErrorContextMap) == 0x4);
struct Object_4 {
    Ref<Object_4> field_0;
    u8 unknown_4[0x4];
    Ref<Object_4> field_8;
    u8 unknown_C[0x4];
    s32 field_10;
    u8 unknown_14[0x9];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_4) == 0x20);
struct Vtable_D68E68 {
    u8 unknown_0[0x28];
    Ref<Object_6> field_28;
    u32 field_2C;
    u8 unknown_30[0x4];
    s32 field_34;
};
static_assert(sizeof(Vtable_D68E68) == 0x38);
struct Object_6 {
    Ref<Object_7> items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_8 {
    u32 field_0;
    u8 unknown_4[0x38];
    u32 field_3C;
};
static_assert(sizeof(Object_8) == 0x40);
struct Object_7 {
    u8 unknown_0[0x38];
    Object_8 field_38;
    u8 unknown_78[0x178];
    u16 field_1F0;
    u8 unknown_1F2[0x2];
};
static_assert(sizeof(Object_7) == 0x1F4);
struct Object_10 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_10) == 0x1C);
struct PhysicalProviderPool {
    u8 unknown_0[0xC];
    Object_10 field_C;
    Ref<Ref<Object_13>> field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
};
static_assert(sizeof(PhysicalProviderPool) == 0x38);
struct PhysicalProviderBlock {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PhysicalProviderBlock) == 0x4);
struct Object_12 {
    u8 unknown_0[0x1F0];
    u16 field_1F0;
    u8 unknown_1F2[0x2];
};
static_assert(sizeof(Object_12) == 0x1F4);
struct Object_13 {
    u8 items_0[60];
    u8 unknown_3C[0x1A4];
    u16 items_1E0[1];
    u8 unknown_1E2[0xE];
    u16 field_1F0;
    u8 unknown_1F2[0x2];
};
static_assert(sizeof(Object_13) == 0x1F4);
struct Object_14 {
    Ref<Object_12> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct PhysicalDirectory {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(PhysicalDirectory) == 0x8);
struct Object_16 {
    Ref<PhysicalDirectory> physicalDirectory_0;
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    Ref<PhysicalDirectory> physicalDirectory_0;
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct PhysicalReadRequest {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 field_1C;
    String field_20;
    String field_28;
    s32 field_30;
};
static_assert(sizeof(PhysicalReadRequest) == 0x34);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 field_1C;
    String field_20;
    String field_28;
    s32 field_30;
};
static_assert(sizeof(Object_20) == 0x34);
struct PhysicalPendingRecord {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 field_1C;
    String field_20;
    String field_28;
    s32 field_30;
};
static_assert(sizeof(PhysicalPendingRecord) == 0x34);
struct Object_22 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 field_1C;
    String field_20;
    String field_28;
    s32 field_30;
};
static_assert(sizeof(Object_22) == 0x34);
#pragma pack(pop)
}
