#pragma once
#include "../auto/auto_support.h"

namespace game::h7752d0 {
#pragma pack(push, 1)
struct Session;
struct SessionInfo;
struct MMultiPlayer;
struct Object_4;
struct Object_5;
struct Object_8;
struct SessionMessage04;
struct SessionMessage;
struct SessionTransport;
struct Object_11;
struct SessionFilter;
struct Object_14;
struct Game;
struct Object_15;
struct Object_16;
struct Object_17;

struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct SessionInfo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionInfo) == 0x4);
struct MMultiPlayer {
    u8 unknown_0[0x8];
    Session field_8;
    u8 unknown_C[0xE8];
    s32 field_F4;
    u8 unknown_F8[0x8];
    SessionInfo field_100;
    u8 unknown_104[0x23];
    u8 field_127;
    u8 field_128;
    u8 field_129;
    u8 field_12A;
    u8 field_12B;
    u8 field_12C;
    u8 field_12D;
    u8 unknown_12E[0x2];
    u32 field_130;
    u8 unknown_134[0x34];
    u8 field_168;
    u8 field_169;
    u8 unknown_16A[0x6];
    s32 field_170;
    s32 field_174;
    u8 unknown_178[0x10];
    Ref<SessionTransport> sessionTransport_188;
    u8 unknown_18C[0xDC];
    u64 field_268;
};
static_assert(sizeof(MMultiPlayer) == 0x270);
struct Object_4 {
    u8 unknown_0[0x8];
    Ref<Object_15> field_8;
    u8 unknown_C[0xD44];
    Ref<Object_11> field_D50;
    u8 unknown_D54[0x24];
    u32 field_D78;
};
static_assert(sizeof(Object_4) == 0xD7C);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    Ref<char> field_3C;
    Ref<s32> field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
};
static_assert(sizeof(Object_5) == 0x54);
struct Object_8 {
    u8 field_0;
    s32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_8) == 0x8);
struct SessionMessage04 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage04) == 0x4);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    String name;
    s32 entries;
    u8 field_24;
    u8 unknown_25[0x3];
    Ref<char> field_28;
    u8 position[5];
    s32 field_31;
    s32 field_35;
    s32 field_39;
    s32 field_3D;
    s32 field_41;
    s32 field_45;
    s32 field_49;
    u16 field_4D;
    u8 field_4F;
    s32 field_50;
    s32 field_54;
    u8 unknown_58[0x10];
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    Ref<char> field_74;
    s32 field_78;
    s32 field_7C;
    u8 unknown_80[0x10];
    s32 field_90;
    s32 field_94;
    SessionMessage04 field_98;
    s32 field_9C;
    u8 unknown_A0[0x10];
    u32 field_B0;
};
static_assert(sizeof(SessionMessage) == 0xB4);
struct SessionTransport {
    u8 unknown_0[0xC];
    Ref<char> field_C;
    s32 field_10;
};
static_assert(sizeof(SessionTransport) == 0x14);
struct Object_11 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 unknown_9[0x3];
    u8 field_C;
    u8 unknown_D[0xF];
    Ref<char> field_1C;
    Ref<char> field_20;
    u8 unknown_24[0x2C];
    Ref<Object_4> field_50;
    u8 unknown_54[0x4];
    u32 field_58;
    u8 unknown_5C[0x1C];
    u32 field_78;
    u8 unknown_7C[0x4];
    Ref<char> field_80;
    Ref<char> field_84;
    u8 field_88;
    u8 field_89;
    u8 unknown_8A[0x6];
    u8 field_90;
    u8 unknown_91[0x3];
    Ref<char> field_94;
    u8 unknown_98[0x38];
    s32 field_D0;
    s32 field_D4;
    s32 field_D8;
    s32 field_DC;
    s32 field_E0;
    s32 field_E4;
    s32 field_E8;
};
static_assert(sizeof(Object_11) == 0xEC);
struct SessionFilter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionFilter) == 0x4);
struct Object_14 {
    s32 field_0;
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Game {
    u8 unknown_0[0x5FC];
    Ref<Object_16> mission;
    u8 unknown_600[0x50];
    SessionFilter profile;
    u8 unknown_654[0x38];
    Object_14 field_68C;
    u8 unknown_694[0x4];
    Ref<char> field_698;
    Ref<char> field_69C;
    Object_14 field_6A0;
    u8 field_6A8;
    u8 field_6A9;
    u8 unknown_6AA[0x86];
    Ref<char> field_730;
    Ref<char> field_734;
    u8 unknown_738[0x10];
    u8 items_748[1];
    u8 unknown_749[0x117F];
    Ref<char> localSlot;
};
static_assert(sizeof(Game) == 0x18CC);
struct Object_15 {
    u8 unknown_0[0x20];
    u32 field_20;
    u8 unknown_24[0x4];
    Ref<char> field_28;
    Ref<char> field_2C;
    u8 field_30;
    u8 field_31;
    u8 unknown_32[0x26];
    u8 field_58;
    u8 field_59;
    u32 field_5A;
    u8 unknown_5E[0x20];
    s32 field_7E;
    s32 field_82;
    s32 field_86;
    s32 field_8A;
    s32 field_8E;
    s32 field_92;
    u8 unknown_96[0x2];
};
static_assert(sizeof(Object_15) == 0x98);
struct Object_16 {
    u8 unknown_0[0x1098];
    s32 field_1098;
};
static_assert(sizeof(Object_16) == 0x109C);
struct Object_17 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 field_A;
    u8 unknown_B[0x1D];
    s32 field_28;
    Ref<char> field_2C;
};
static_assert(sizeof(Object_17) == 0x30);
#pragma pack(pop)
}
