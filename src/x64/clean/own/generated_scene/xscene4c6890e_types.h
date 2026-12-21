// xscene4c6890e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene4c6890e {
#pragma pack(push, 1)
struct SceneRecordList;
struct Object_4;
struct Game;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_13;
struct Object_14;
struct World;
struct Object_15;
struct Object_16;
struct Object_17;
struct SizedStoragePool;
struct SceneRecordPlayerSlot;
struct GameReferenceSlots;
struct Object_21;
struct SceneDatabase;
struct Object_23;

struct SceneRecordList {
    s32 field_0;
};
static_assert(sizeof(SceneRecordList) == 0x4);
struct Object_4 {
    u8 field_0;
    u8 unknown_1[0x117];
    u32 field_118;
};
static_assert(sizeof(Object_4) == 0x11C);
struct Game {
    u8 unknown_0[0x5F0];
    SceneRecordList field_5F0;
    Ref<Object_5> field_5F4;
    u8 unknown_5F8[0x4];
    Ref<Object_6> mission;
    String field_600;
    u8 unknown_608[0x4];
    s32 field_60C;
    u8 unknown_610[0x4];
    s32 gameMode;
    u8 unknown_618[0x9F8];
    u8 items_1010[3920];
    u8 unknown_1F60[0x84];
    s32 sessionMode;
    u8 unknown_1FE8[0x2D];
    u8 field_2015;
    u8 unknown_2016[0x6];
    u8 field_201C;
    u8 field_201D;
    u8 unknown_201E[0x2];
    u32 field_2020;
    u8 unknown_2024[0x4];
    s32 field_2028;
    u8 unknown_202C[0x34];
    s32 field_2060;
    s32 field_2064;
    s32 field_2068;
    s32 field_206C;
};
static_assert(sizeof(Game) == 0x2070);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    Ref<Object_6> field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x988];
    s32 field_988;
};
static_assert(sizeof(Object_6) == 0x98C);
struct Object_7 {
    u8 unknown_0[0x5FC];
    Ref<Object_8> field_5FC;
    u8 unknown_600[0x14];
    s32 field_614;
    u8 unknown_618[0x4];
    u8 field_61C;
    u8 unknown_61D[0x19C7];
    s32 field_1FE4;
};
static_assert(sizeof(Object_7) == 0x1FE8);
struct Object_8 {
    u8 unknown_0[0x1098];
    u8 field_1098;
    u8 unknown_1099[0x3];
};
static_assert(sizeof(Object_8) == 0x109C);
struct Object_9 {
    u8 items_0[280];
    u32 field_118;
    u8 unknown_11C[0xCE3880];
    u8 field_CE399C;
    u8 unknown_CE399D[0x1B];
    s32 field_CE39B8;
    s32 field_CE39BC;
};
static_assert(sizeof(Object_9) == 0xCE39C0);
struct Object_10 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct World {
    u32 table;
    u8 chains[8];
    u32 size, last, first, headers;
    u8 unknown_1C[0x490];
    u8 movedActive;
    u8 unknown_4AD[0x3];
    Object_13 field_4B0;
};
static_assert(sizeof(World) == 0x4BC);
struct Object_15 {
    Ref<Object_15> field_0;
    u8 unknown_4[0x4];
    Ref<Object_16> field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    u32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct SceneRecordPlayerSlot {
    u8 unknown_0[0x8];
    u32 field_8;
};
static_assert(sizeof(SceneRecordPlayerSlot) == 0xC);
struct GameReferenceSlots {
    Ref<Ref<Object_21>> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(GameReferenceSlots) == 0xC);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct SceneDatabase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneDatabase) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
#pragma pack(pop)
}
