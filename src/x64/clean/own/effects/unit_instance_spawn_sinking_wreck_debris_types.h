#pragma once
#include "../auto/auto_support.h"

namespace game::effects_unit_instance_spawn_sinking_wreck_debris {
#pragma pack(push, 1)
struct UnitInstance;
struct Object_2;
struct CharacterString;
struct Matrix;
struct Object_5;
struct Object_6;
struct ResourceInstance;
struct Node;
struct Object_9;
struct Object_10;
struct Object_11;
struct GameDynamicsList;

struct UnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitInstance) == 0x4);
struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x4];
    float field_10;
    float field_14;
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
    float field_24;
    float field_28;
    u8 unknown_2C[0x4];
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(Object_2) == 0x3C);
struct CharacterString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CharacterString) == 0x4);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    float up;
    float field_14;
    float field_18;
    float w1;
    float forward;
    float field_24;
    float field_28;
    float w2;
    float place;
    float field_34;
    float field_38;
    float one;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    s32 field_58;
    float field_5C;
    Ref<Node> field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    Ref<float> field_80;
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
    s32 field_94;
    CharacterString field_98;
    u8 field_9C;
    u8 unknown_9D[0xF];
    s32 field_AC;
    u32 field_B0;
    float field_B4;
    float field_B8;
    float field_BC;
    s32 field_C0;
    s32 field_C4;
    s32 field_C8;
    Ref<void> field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    float field_E4;
    float field_E8;
    float field_EC;
    float field_F0;
    float field_F4;
    float field_F8;
    float field_FC;
    u32 field_100;
};
static_assert(sizeof(Matrix) == 0x104);
struct Object_5 {
    u8 unknown_0[0x664];
    Ref<Ref<Object_10>> field_664;
    u8 unknown_668[0xC];
    Ref<float> field_674;
    s32 field_678;
    u8 unknown_67C[0x8];
    float field_684;
};
static_assert(sizeof(Object_5) == 0x688);
struct Object_6 {
    s32 field_0;
    u8 unknown_4[0x8];
    u32 field_C;
    u8 unknown_10[0x4];
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(Object_6) == 0x20);
struct ResourceInstance {
    u8 unknown_0[0x4];
    u32 users;
    u8 unknown_8[0x4];
    Ref<Object_11> unused;
};
static_assert(sizeof(ResourceInstance) == 0x10);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Object_9 {
    u8 unknown_0[0x30];
    Ref<GameDynamicsList> gameDynamicsList_30;
    u8 unknown_34[0x19B8];
    s32 field_19EC;
};
static_assert(sizeof(Object_9) == 0x19F0);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct GameDynamicsList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameDynamicsList) == 0x4);
#pragma pack(pop)
}
