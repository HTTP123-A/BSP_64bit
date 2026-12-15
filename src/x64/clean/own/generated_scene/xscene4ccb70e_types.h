// xscene4ccb70e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene4ccb70e {
#pragma pack(push, 1)
struct Unknown;
struct Scene;
struct SizedStoragePool;
struct Object_5;
struct GameSmallStringNodeList;
struct Object_7;
struct CharacterString;
struct Logic_error_std;
struct Object_11;
struct GameReferenceSlots;
struct Game;
struct PooledStringList;
struct Object_14;
struct StringAliasRecord;
struct Object_16;

struct Unknown {
    u8 unknown_0[0x3C];
    u32 field_3C;
};
static_assert(sizeof(Unknown) == 0x40);
struct Scene {
    u32 field_0;
    s32 field_4;
};
static_assert(sizeof(Scene) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_5 {
    u8 unknown_0[0x614];
    s32 field_614;
    u8 unknown_618[0x4];
    u8 field_61C;
    u8 unknown_61D[0x19C7];
    s32 field_1FE4;
};
static_assert(sizeof(Object_5) == 0x1FE8);
struct GameSmallStringNodeList {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    s32 field_8;
};
static_assert(sizeof(GameSmallStringNodeList) == 0xC);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(Object_7) == 0x24);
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
struct Object_11 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct GameReferenceSlots {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameReferenceSlots) == 0x4);
struct Game {
    u8 unknown_0[0x4];
    Object_11 field_4;
    u32 field_C;
    u8 unknown_10[0x5C8];
    u32 field_5D8;
    u8 unknown_5DC[0xC];
    s32 field_5E8;
    u8 unknown_5EC[0x6B8C];
    GameReferenceSlots field_7178;
};
static_assert(sizeof(Game) == 0x717C);
struct PooledStringList {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(PooledStringList) == 0x8);
struct Object_14 {
    u32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct StringAliasRecord {
    u8 unknown_0[0x8];
    PooledStringList field_8;
};
static_assert(sizeof(StringAliasRecord) == 0x10);
struct Object_16 {
    u8 unknown_0[0x58];
    u32 field_58;
};
static_assert(sizeof(Object_16) == 0x5C);
#pragma pack(pop)
}
