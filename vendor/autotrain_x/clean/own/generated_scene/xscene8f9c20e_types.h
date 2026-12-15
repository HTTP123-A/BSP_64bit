// xscene8f9c20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene8f9c20e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Entity;
struct Object_16;
struct Object_17;
struct SceneNode;
struct World;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Party;
struct Object_27;

struct Object_1 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Entity {
    u8 unknown_0[0x3C];
    Ref<Object_17> parent;
    u8 unknown_40[0x14];
    Ref<Party> side;
};
static_assert(sizeof(Entity) == 0x58);
struct Object_16 {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x5];
    u8 field_5D;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Object_16) == 0x60);
struct Object_17 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Object_17) == 0x60);
struct SceneNode {
    u8 unknown_0[0x48];
    Ref<SceneNode> mask;
    u8 unknown_4C[0x4];
    s32 sizeLimit;
};
static_assert(sizeof(SceneNode) == 0x54);
struct World {
    u8 unknown_0[0x4];
    Ref<Object_20> gravity;
    Ref<Object_21> field_8;
    u8 unknown_C[0x340];
    Ref<Object_24> field_34C;
    u8 unknown_350[0x154];
    u8 field_4A4;
    u8 unknown_4A5[0x3];
    s32 field_4A8;
};
static_assert(sizeof(World) == 0x4AC);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    float field_0;
    s32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
    Ref<Object_25> field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    u8 unknown_0[0x3D0];
    Ref<Object_27> field_3D0;
};
static_assert(sizeof(Object_25) == 0x3D4);
struct Party {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Party) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
#pragma pack(pop)
}
