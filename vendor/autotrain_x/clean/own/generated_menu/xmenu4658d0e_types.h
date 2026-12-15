// xmenu4658d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu4658d0e {
#pragma pack(push, 1)
struct MovieTimedFlag;
struct MovieTimedBox;
struct MovieTimedRecord;
struct SizedStoragePool;
struct MovieTimedItem;
struct MovieAction;
struct Object_8;

struct MovieTimedFlag {
    u8 unknown_0[0x4];
    String field_4;
    u8 unknown_C[0xC];
    float field_18;
    u8 unknown_1C[0x18];
    s32 field_34;
};
static_assert(sizeof(MovieTimedFlag) == 0x38);
struct MovieTimedBox {
    u8 unknown_0[0x4];
    String field_4;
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
    s32 field_34;
};
static_assert(sizeof(MovieTimedBox) == 0x38);
struct MovieTimedRecord {
    u8 unknown_0[0x4];
    String field_4;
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
    s32 field_34;
};
static_assert(sizeof(MovieTimedRecord) == 0x38);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct MovieTimedItem {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovieTimedItem) == 0x4);
struct MovieAction {
    s32 vtable;
    MovieTimedItem time;
    u8 unknown_8[0x8];
    s32 type;
    s32 entity;
    String entityName;
    float num;
    float field_24;
    float field_28;
    String enumText;
    float offsetX;
    float offsetZ;
    float offsetY;
};
static_assert(sizeof(MovieAction) == 0x40);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
#pragma pack(pop)
}
