#pragma once
#include "../auto/auto_support.h"

namespace game::h773420 {
#pragma pack(push, 1)
struct VoiceMuteTable;
struct Session;
struct Object_3;
struct CharacterString;
struct Object_4;
struct Object_7;
struct Object_6;
struct Game;
struct Object_9;
struct Object_10;
struct Object_11;

struct VoiceMuteTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VoiceMuteTable) == 0x4);
struct Session {
    u8 unknown_0[0x190];
    VoiceMuteTable field_190;
};
static_assert(sizeof(Session) == 0x194);
struct Object_3 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_3) == 0x1C);
struct CharacterString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CharacterString) == 0x4);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    CharacterString field_8;
    u8 field_C;
    u8 unknown_D[0xF];
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(Object_4) == 0x24);
struct Object_7 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_6 {
    u8 unknown_0[0x20];
    s32 field_20;
    u8 unknown_24[0x2C];
    Ref<Object_10> field_50;
    u8 unknown_54[0x4];
    u8 items_58[5];
    u8 unknown_5D[0x23];
    s32 field_80;
    s32 field_84;
};
static_assert(sizeof(Object_6) == 0x88);
struct Game {
    u8 unknown_0[0x5D4];
    s32 state;
    u8 unknown_5D8[0x12F4];
    s32 players[1];
};
static_assert(sizeof(Game) == 0x18D0);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0xA];
    u8 field_A;
    u8 unknown_B[0x1];
};
static_assert(sizeof(Object_11) == 0xC);
#pragma pack(pop)
}
