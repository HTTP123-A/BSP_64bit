// xsceneb98770e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneb98770e {
#pragma pack(push, 1)
struct Vector20;
struct Object_2;
struct Vector14;
struct Object_3;
struct Object_5;
struct Vector0C;
struct Object_7;
struct MpakProvider;
struct Object_9;
struct Object_11;
struct Object_10;
struct MpakDirectoryVector;
struct FileProviderBase;
struct MpakFileRecord;
struct MpakCursor;
struct Object_17;

struct Vector20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Vector20) == 0xC);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_2) == 0x18);
struct Vector14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Vector14) == 0xC);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    Vector14 field_14;
};
static_assert(sizeof(Object_3) == 0x20);
struct Object_5 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Vector0C {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Vector0C) == 0xC);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct MpakProvider {
    u8 unknown_0[0x20];
    Ref<Object_10> field_20;
    s32 field_24;
};
static_assert(sizeof(MpakProvider) == 0x28);
struct Object_9 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_10 {
    u8 items_0[1];
};
static_assert(sizeof(Object_10) == 0x1);
struct MpakDirectoryVector {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x8];
    u32 field_14;
};
static_assert(sizeof(MpakDirectoryVector) == 0x18);
struct FileProviderBase {
    s32 field_0;
    s32 field_4;
    String field_8;
    s32 field_10;
};
static_assert(sizeof(FileProviderBase) == 0x14);
struct MpakFileRecord {
    u8 unknown_0[0x18];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(MpakFileRecord) == 0x24);
struct MpakCursor {
    Ref<Object_17> field_0;
};
static_assert(sizeof(MpakCursor) == 0x4);
struct Object_17 {
    u8 field_0;
};
static_assert(sizeof(Object_17) == 0x1);
#pragma pack(pop)
}
