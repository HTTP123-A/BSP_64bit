#pragma once
#include "../auto/auto_support.h"

namespace game::net_session_receive_add_player {
#pragma pack(push, 1)
struct VoiceMuteTable;
struct Session;
struct Object_4;
struct Object_3;
struct Object_5;
struct Object_6;
struct Object_7;
struct CharacterString;
struct Object_8;
struct SessionTarget;
struct Object_12;
struct Game;
struct Object_13;
struct Object_14;
struct Object_15;

struct VoiceMuteTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VoiceMuteTable) == 0x4);
struct Session {
    u8 unknown_0[0x18C];
    Ref<Object_13> fallbackTransport;
    VoiceMuteTable field_190;
};
static_assert(sizeof(Session) == 0x194);
struct Object_4 {
    u8 field_0;
};
static_assert(sizeof(Object_4) == 0x1);
struct Object_3 {
    u8 unknown_0[0x18];
    s32 field_18;
    u8 unknown_1C[0x4];
    s32 field_20;
    s32 field_24;
    Object_4 field_28;
    u8 unknown_29[0x1F];
    u32 field_48;
    u8 unknown_4C[0x8];
    u8 field_54;
    u8 unknown_55[0x3];
    u8 field_58;
    u8 unknown_59[0x3];
    s32 field_5C;
    u8 field_60;
    u8 field_61;
    u32 field_62;
    u8 unknown_66[0x38];
    u8 field_9E;
    u8 unknown_9F[0x11];
    s32 field_B0;
    s32 field_B4;
    s32 field_B8;
    s32 field_BC;
};
static_assert(sizeof(Object_3) == 0xC0);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u16 field_0;
    u16 field_2;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct CharacterString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CharacterString) == 0x4);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    CharacterString field_8;
    u8 field_C;
    u8 unknown_D[0xF];
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(Object_8) == 0x24);
struct SessionTarget {
    s32 field_0;
    u8 unknown_4[0xD4C];
    Ref<Object_12> field_D50;
    u8 unknown_D54[0x18];
    Ref<SessionTarget> sessionTarget_D6C;
    u8 unknown_D70[0x4];
    s32 field_D74;
    s32 field_D78;
    s32 field_D7C;
    s32 field_D80;
};
static_assert(sizeof(SessionTarget) == 0xD84);
struct Object_12 {
    u8 unknown_0[0x50];
    Ref<SessionTarget> sessionTarget_50;
    u8 unknown_54[0x3C];
    u8 field_90;
    u8 unknown_91[0x3];
    s32 field_94;
    u8 unknown_98[0x80];
};
static_assert(sizeof(Object_12) == 0x118);
struct Game {
    u8 unknown_0[0x730];
    s32 field_730;
    s32 field_734;
    u8 unknown_738[0x10];
    Object_12 items_748[1];
    u8 unknown_860[0x1068];
    s32 localSlot;
    u8 unknown_18CC[0x7B0];
    s32 field_207C;
};
static_assert(sizeof(Game) == 0x2080);
struct Object_13 {
    u8 unknown_0[0xC];
    Ref<Ref<Object_14>> field_C;
    s32 field_10;
};
static_assert(sizeof(Object_13) == 0x14);
struct Object_14 {
    u8 unknown_0[0x8];
    Ref<SessionTarget> sessionTarget_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
#pragma pack(pop)
}
