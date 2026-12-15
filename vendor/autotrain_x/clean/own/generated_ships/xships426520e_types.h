// xships426520e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships426520e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct DYN;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct StreamedDialogRecord;

struct Object_1 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Object_2 {
    u8 items_0[4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x8];
    Ref<Vec3> field_14;
    double field_18;
};
static_assert(sizeof(Object_3) == 0x20);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct DYN {
    Ref<DYN> dyn_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(DYN) == 0x18);
struct Object_7 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_8) == 0x1C);
struct Object_9 {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_9) == 0x18);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    float field_10;
    float field_14;
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_10) == 0x20);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct StreamedDialogRecord {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    float field_14;
};
static_assert(sizeof(StreamedDialogRecord) == 0x18);
#pragma pack(pop)
}
