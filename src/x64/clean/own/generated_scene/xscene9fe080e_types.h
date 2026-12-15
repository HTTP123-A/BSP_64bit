// xscene9fe080e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene9fe080e {
#pragma pack(push, 1)
struct Entity;
struct CharacterString;
struct Logic_error_std;
struct DialogChannelRecord;
struct DialogChannelRecords;
struct Object_7;
struct SizedStoragePool;
struct DialogStreamTable;
struct KeyCharMap;
struct Node;
struct Object_13;
struct StringMapNodePool;
struct Object_14;
struct Object_15;
struct Object_16;

struct Entity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity) == 0x4);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct DialogChannelRecord {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(DialogChannelRecord) == 0x14);
struct DialogChannelRecords {
    Ref<Object_7> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(DialogChannelRecords) == 0xC);
struct Object_7 {
    u8 items_0[20];
};
static_assert(sizeof(Object_7) == 0x14);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct DialogStreamTable {
    u8 unknown_0[0x8];
    DialogChannelRecords channels;
};
static_assert(sizeof(DialogStreamTable) == 0x14);
struct KeyCharMap {
    u8 unknown_0[0x8];
    u32 field_8;
    Ref<u8> field_C;
    u8 unknown_10[0x4];
    Ref<u8> field_14;
};
static_assert(sizeof(KeyCharMap) == 0x18);
struct Node {
    u8 unknown_0[0x30];
    Ref<Node> parent;
    u8 unknown_34[0x78];
    float opacity;
};
static_assert(sizeof(Node) == 0xB0);
struct Object_13 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_13) == 0x1C);
struct StringMapNodePool {
    u8 unknown_0[0xC];
    Object_13 field_C;
    Ref<Ref<Object_15>> field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
};
static_assert(sizeof(StringMapNodePool) == 0x38);
struct Object_14 {
    u8 unknown_0[0x7800];
    u16 field_7800;
    u8 unknown_7802[0x2];
};
static_assert(sizeof(Object_14) == 0x7804);
struct Object_15 {
    u8 items_0[28];
    u8 unknown_1C[0x6FE4];
    u16 items_7000[1];
    u8 unknown_7002[0x7FE];
    u16 field_7800;
    u8 unknown_7802[0x2];
};
static_assert(sizeof(Object_15) == 0x7804);
struct Object_16 {
    Ref<Object_14> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
#pragma pack(pop)
}
