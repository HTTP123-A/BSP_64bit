#pragma once
#include "../auto/auto_support.h"

namespace game::effects_game_grid_initialize_buffers {
#pragma pack(push, 1)
struct GameGrid;
struct Object_2;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_13;
struct Object_12;
struct Object_11;
struct Object_10;
struct Object_9;
struct Object_15;
struct Object_14;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;

struct GameGrid {
    s32 field_0;
    s32 field_4;
    Ref<Object_4> field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0x20];
    s32 field_40;
    float field_44;
    float field_48;
    u8 unknown_4C[0x10];
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    u8 unknown_74[0x4];
    Ref<Object_6> field_78;
    Ref<Object_8> field_7C;
    s32 field_80;
};
static_assert(sizeof(GameGrid) == 0x84);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x14];
    s32 field_28;
    u8 unknown_2C[0x8];
    s32 field_34;
    Ref<Object_18> field_38;
    Ref<Object_19> field_3C;
    Ref<Object_20> field_40;
    Ref<Object_21> field_44;
};
static_assert(sizeof(Object_6) == 0x48);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_13 {
    u16 field_0;
};
static_assert(sizeof(Object_13) == 0x2);
struct Object_12 {
    u16 field_0;
    Object_13 field_2;
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_11 {
    u16 field_0;
    u16 field_2;
    Object_12 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_10 {
    u16 field_0;
    Object_11 field_2;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_9 {
    u16 field_0;
    u8 items_2[10];
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_15 {
    u16 field_0;
};
static_assert(sizeof(Object_15) == 0x2);
struct Object_14 {
    u16 field_0;
    u16 field_2;
    Object_15 field_4;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_16 {
    u16 field_0;
    u8 items_2[6];
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_22) == 0x8);
#pragma pack(pop)
}
