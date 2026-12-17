#pragma once
#include "../auto/auto_support.h"

namespace game::scene_soldier_s_entity_init {
#pragma pack(push, 1)
struct SoldierGlobals {
    u8 unknown_0[0x4];
    float fireEfxClipDistance;
};
struct Node {
    u8 unknown_0[0x34];
    Ref<Node> node_34;
};
struct Object_4 {
    u8 unknown_0[0xC];
    Ref<Node> node;
};
struct Object_3 {
    u8 unknown_0[0x160];
    Ref<Object_4> field_160;
};
struct Object_2 {
    u8 unknown_0[0x30];
    s32 field_30;
};
struct Soldier {
    u8 unknown_0[0x178];
    Ref<Object_3> model;
    u8 unknown_17C[0xC];
    Ref<Object_2> soldierClass;
    u8 animated;
    u8 unknown_18D[0x3];
    s32 animation;
};
#pragma pack(pop)
}
