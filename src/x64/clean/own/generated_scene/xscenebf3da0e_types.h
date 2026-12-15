// xscenebf3da0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebf3da0e {
#pragma pack(push, 1)
struct PhysicalPendingQueue;
struct PhysicalReadRequest;
struct Object_3;
struct PhysicalReadQueue;
struct PhysicalPendingRecord;
struct Object_6;
struct SingletonLifetime;
struct Object_8;
struct PhysicalStreamPool;
struct Object_12;
struct PhysicalDirectory;
struct Object_13;
struct Object_14;
struct Object_15;
struct PhysicalStream;

struct PhysicalPendingQueue {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PhysicalPendingQueue) == 0xC);
struct PhysicalReadRequest {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PhysicalReadRequest) == 0x4);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
};
static_assert(sizeof(Object_3) == 0x34);
struct PhysicalReadQueue {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PhysicalReadQueue) == 0xC);
struct PhysicalPendingRecord {
    u8 unknown_0[0x38];
    u32 field_38;
};
static_assert(sizeof(PhysicalPendingRecord) == 0x3C);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_8> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_8 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_8) == 0x1C);
struct PhysicalStreamPool {
    s32 physical;
};
static_assert(sizeof(PhysicalStreamPool) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct PhysicalDirectory {
    s32 field_0;
    u8 unknown_4[0x10];
    PhysicalPendingQueue field_14;
    String field_20;
    u8 field_28;
    u8 unknown_29[0x3];
    Object_12 field_2C;
};
static_assert(sizeof(PhysicalDirectory) == 0x38);
struct Object_13 {
    Ref<Object_13> field_0;
    Ref<Object_13> field_4;
    Ref<Object_13> field_8;
    u8 unknown_C[0x11];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_13) == 0x20);
struct Object_14 {
    s32 field_0;
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct PhysicalStream {
    u8 unknown_0[0x8];
    s32 physical;
    u8 unknown_C[0x4];
    u64 adoptedSubstreams;
};
static_assert(sizeof(PhysicalStream) == 0x18);
#pragma pack(pop)
}
