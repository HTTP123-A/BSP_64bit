// xscene8dc210y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene8dc210y {
#pragma pack(push, 1)
struct Object_2;
struct MapPingEntry;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct CommandTarget;
struct GunBot;
struct Math;
struct Object_11;
struct EntityPose;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Vector3f;
struct Object_19;
struct Object_18;
struct Object_20;
struct Party;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct MapPingEntry {
    u8 unknown_0[0x8];
    Ref<void> field_8;
    u8 unknown_C[0x4];
    Ref<void> field_10;
    u8 field_14;
    u8 unknown_15[0x3];
    s32 field_18;
    s32 field_1C;
    Object_2 field_20;
};
static_assert(sizeof(MapPingEntry) == 0x28);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    s32 field_0;
    Ref<void> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    Ref<Object_6> field_0;
    u8 unknown_4[0x4];
    Ref<Object_7> field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    Ref<void> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct GunBot {
    u8 unknown_0[0x34];
    s32 field_34;
    CommandTarget field_38;
    u8 unknown_3C[0x14];
    Ref<EntityPose> entityPose_50;
    u8 unknown_54[0x4];
    Ref<Object_14> field_58;
    float field_5C;
    float field_60;
};
static_assert(sizeof(GunBot) == 0x64);
struct Math {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Math) == 0x18);
struct Object_11 {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x5];
    u8 field_5D;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Object_11) == 0x60);
struct EntityPose {
    u8 unknown_0[0x3C];
    Ref<Object_13> parent;
    u8 unknown_40[0x14];
    Ref<Party> party_54;
    u8 unknown_58[0x70];
    u8 worldValid;
    u8 unknown_C9[0x13];
    float field_DC;
    u8 unknown_E0[0x1C];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0xA4];
    s32 field_1AC;
};
static_assert(sizeof(EntityPose) == 0x1B0);
struct Object_13 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Object_13) == 0x60);
struct Object_14 {
    u8 unknown_0[0x3F0];
    Ref<Object_20> field_3F0;
    u8 unknown_3F4[0x4];
    Ref<Object_15> field_3F8;
};
static_assert(sizeof(Object_14) == 0x3FC);
struct Object_15 {
    u8 unknown_0[0x34];
    Ref<EntityPose> entityPose_34;
};
static_assert(sizeof(Object_15) == 0x38);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct Object_19 {
    u8 unknown_0[0x18];
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_19) == 0x20);
struct Object_18 {
    u8 items_0[4];
    u8 unknown_4[0x8];
    float items_C[1];
    u8 unknown_10[0x4];
    float items_14[1];
};
static_assert(sizeof(Object_18) == 0x18);
struct Object_20 {
    u8 unknown_0[0x634];
    s32 field_634;
};
static_assert(sizeof(Object_20) == 0x638);
struct Party {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Party) == 0x4);
#pragma pack(pop)
}
