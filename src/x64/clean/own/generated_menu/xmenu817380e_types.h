// xmenu817380e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu817380e {
#pragma pack(push, 1)
struct Unit;
struct EffectGroup;
struct Object_3;
struct ShipyardSlot;
struct FixedStringBuilder;
struct BSP;
struct Object_7;
struct Object_8;
struct Object_10;
struct Object_12;
struct Object_11;
struct SizedStoragePool;
struct Game;

struct Unit {
    u8 unknown_0[0xFFC];
    Ref<Ref<EffectGroup>> field_FFC;
    s32 field_1000;
    u8 unknown_1004[0x4];
    u8 field_1008;
    u8 unknown_1009[0x3];
};
static_assert(sizeof(Unit) == 0x100C);
struct EffectGroup {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EffectGroup) == 0x4);
struct Object_3 {
    u8 unknown_0[0x794];
    s32 field_794;
};
static_assert(sizeof(Object_3) == 0x798);
struct ShipyardSlot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShipyardSlot) == 0x4);
struct FixedStringBuilder {
    s32 field_0;
    s32 characters;
    u32 room;
    u32 used;                                                              // a count, not an address
};
static_assert(sizeof(FixedStringBuilder) == 0x10);
struct BSP {
    u8 unknown_0[0x4];
    Ref<u8> order;
    u32 field_8;
    s32 particles;
};
static_assert(sizeof(BSP) == 0x10);
struct Object_7 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_11> field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_12 {
    u8 unknown_0[0x3];
    Ref<char> field_3;
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_11 {
    u8 items_0[1];
    u8 items_1[7];
};
static_assert(sizeof(Object_11) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Game {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Game) == 0x4);
#pragma pack(pop)
}
