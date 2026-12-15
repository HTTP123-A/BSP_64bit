// xscene7b3920e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene7b3920e {
#pragma pack(push, 1)
struct Path;
struct EntityPath;
struct Node;
struct Object_4;
struct Object_5;
struct Object_6;
struct Model;
struct Object_8;
struct CharacterString;
struct Object_11;
struct Object_9;
struct Object_12;
struct Object_14;
struct EntityGroup;
struct World;
struct PlayerRecord;
struct Object_17;
struct Object_18;
struct Object_20;
struct Profile;
struct Object_21;
struct Object_22;
struct Object_23;
struct MissionEntity;

struct Path {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Path) == 0x4);
struct EntityPath {
    u8 unknown_0[0xC0];
    s32 field_C0;
    u8 unknown_C4[0xAC];
    Path field_170;
};
static_assert(sizeof(EntityPath) == 0x174);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_6> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Model {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Model) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_12> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct CharacterString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CharacterString) == 0x4);
struct Object_11 {
    Ref<Object_11> field_0;
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_9 {
    s32 field_0;
    CharacterString field_4;
    Object_11 field_8;
    u8 unknown_C[0xC];
    s32 field_18;
    u32 field_1C;
    u32 field_20;
    u8 unknown_24[0x4];
    u32 field_28;
};
static_assert(sizeof(Object_9) == 0x2C);
struct Object_12 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_14 {
    Ref<MissionEntity> missionEntity_0;
};
static_assert(sizeof(Object_14) == 0x4);
struct EntityGroup {
    u8 unknown_0[0x3CC];
    s32 field_3CC;
    Object_14 items_3D0[1];
};
static_assert(sizeof(EntityGroup) == 0x3D4);
struct World {
    u8 unknown_0[0x711C];
    float field_711C;
    u8 unknown_7120[0x4];
    float field_7124;
    float field_7128;
    u8 unknown_712C[0x4];
    float field_7130;
};
static_assert(sizeof(World) == 0x7134);
struct PlayerRecord {
    u8 unknown_0[0x14];
    s32 ownerPlayer1c;
};
static_assert(sizeof(PlayerRecord) == 0x18);
struct Object_17 {
    s32 field_0;
    s32 field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<s32> field_10;
};
static_assert(sizeof(Object_18) == 0x14);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Profile {
    u8 unknown_0[0xCC];
    Object_20 field_CC;
};
static_assert(sizeof(Profile) == 0xD4);
struct Object_21 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    Ref<Object_22> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct MissionEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionEntity) == 0x4);
#pragma pack(pop)
}
