// xscript972a20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript972a20e {
#pragma pack(push, 1)
struct ZoneSubscription;
struct ArchiveReader;
struct StockSubscription;
struct GenerateSubscription;
struct PlayerSubscription;
struct ChatSubscription;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;

struct ZoneSubscription {
    u8 unknown_0[0x4];
    u32 count;
    u8 unknown_8[0x4];
    u32 entity;
    u8 unknown_10[0xC];
    u32 zoneName;
    u8 unknown_20[0xC];
    u32 enter;
};
static_assert(sizeof(ZoneSubscription) == 0x30);
struct ArchiveReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveReader) == 0x4);
struct StockSubscription {
    u8 unknown_0[0x4];
    u32 values;
    u8 unknown_8[0x4];
    u32 entity;
    u8 unknown_10[0xC];
    u32 vehicleClass;
    u8 unknown_20[0xC];
    u32 stock;
};
static_assert(sizeof(StockSubscription) == 0x30);
struct GenerateSubscription {
    u8 unknown_0[0x4];
    u32 values;
    u8 unknown_8[0x4];
    u32 entityName;
    u8 unknown_10[0xC];
    u32 entityType;
};
static_assert(sizeof(GenerateSubscription) == 0x20);
struct PlayerSubscription {
    u8 unknown_0[0x4];
    u32 values;
    u8 unknown_8[0x4];
    u32 playerIndex;
    u8 unknown_10[0xC];
    u32 event;
};
static_assert(sizeof(PlayerSubscription) == 0x20);
struct ChatSubscription {
    u8 unknown_0[0x4];
    u32 values;
    u8 unknown_8[0x4];
    u32 playerIndex;
    u8 unknown_10[0xC];
    u32 message;
    u8 unknown_20[0xC];
    u32 messageType;
};
static_assert(sizeof(ChatSubscription) == 0x30);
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
    u16 field_C;
    u8 unknown_E[0x1];
    u8 field_F;
};
static_assert(sizeof(Object_10) == 0x10);
#pragma pack(pop)
}
