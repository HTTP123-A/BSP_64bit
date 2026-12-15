// xsceneb92440e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneb92440e {
#pragma pack(push, 1)
struct ReserveNativeAnimationValues_2;
struct AssignNativeAnimationValues_2;
struct Object_3;
struct DestroyNativeAnimationRecord_2;
struct ConstructNativeAnimationRecord_2;
struct SizedStoragePool;
struct CopyNativeAnimationRecord_2;
struct Object_9;
struct ReserveNativeAnimationRecords_2;
struct ResizeNativeAnimationRecords_2;
struct Object_12;
struct AppendNativeAnimationRecord_2;
struct Vector14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Vector20;
struct Object_19;
struct Object_20;
struct Object_21;

struct ReserveNativeAnimationValues_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ReserveNativeAnimationValues_2) == 0xC);
struct AssignNativeAnimationValues_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(AssignNativeAnimationValues_2) == 0xC);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct DestroyNativeAnimationRecord_2 {
    u8 unknown_0[0x4];
    String field_4;
    ReserveNativeAnimationValues_2 field_C;
};
static_assert(sizeof(DestroyNativeAnimationRecord_2) == 0x18);
struct ConstructNativeAnimationRecord_2 {
    float field_0;
    String field_4;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(ConstructNativeAnimationRecord_2) == 0x18);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct CopyNativeAnimationRecord_2 {
    float field_0;
    String field_4;
    AssignNativeAnimationValues_2 field_C;
};
static_assert(sizeof(CopyNativeAnimationRecord_2) == 0x18);
struct Object_9 {
    float field_0;
    String field_4;
    Object_3 field_C;
};
static_assert(sizeof(Object_9) == 0x14);
struct ReserveNativeAnimationRecords_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ReserveNativeAnimationRecords_2) == 0xC);
struct ResizeNativeAnimationRecords_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ResizeNativeAnimationRecords_2) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_12) == 0x18);
struct AppendNativeAnimationRecord_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(AppendNativeAnimationRecord_2) == 0xC);
struct Vector14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Vector14) == 0xC);
struct Object_15 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_16) == 0x14);
struct Object_17 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_17) == 0x14);
struct Vector20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Vector20) == 0xC);
struct Object_19 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    Vector14 field_14;
};
static_assert(sizeof(Object_19) == 0x20);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    Object_15 field_14;
};
static_assert(sizeof(Object_20) == 0x1C);
struct Object_21 {
    u8 unknown_0[0x14];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_21) == 0x20);
#pragma pack(pop)
}
