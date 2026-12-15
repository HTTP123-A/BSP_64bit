// xnetwork76c560e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork76c560e {
#pragma pack(push, 1)
struct Session;
struct Object_3;
struct Object_4;
struct Game;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct SessionMessage;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct SessionTransport;
struct Object_17;
struct MultiGameLobby;

struct Session {
    u8 unknown_0[0xF4];
    s32 role;
    u8 unknown_F8[0x90];
    Ref<SessionTransport> transport;
    u8 unknown_18C[0xC0];
    Ref<Object_5> field_24C;
    s32 field_250;
    u8 unknown_254[0x4];
    Ref<Object_5> field_258;
};
static_assert(sizeof(Session) == 0x25C);
struct Object_3 {
    u8 field_0;
    u8 field_1;
    u8 unknown_2[0x12];
    s32 field_14;
    u8 unknown_18[0x84];
    Ref<Session> session_9C;
    u8 unknown_A0[0x78];
    u32 field_118;
};
static_assert(sizeof(Object_3) == 0x11C);
struct Object_4 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x16];
    s32 field_20;
};
static_assert(sizeof(Object_4) == 0x24);
struct Game {
    u8 unknown_0[0x5D4];
    s32 state;
    u8 unknown_5D8[0x170];
    u8 items_748[8];
    Object_3 field_750;
    u8 unknown_86C[0x105C];
    s32 localSlot;
    Ref<Object_17> players[1];
    u8 unknown_18D0[0x714];
    s32 sessionMode;
};
static_assert(sizeof(Game) == 0x1FE8);
struct Object_5 {
    Ref<Object_6> field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0xC];
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_6) == 0x14);
struct Object_7 {
    u8 unknown_0[0x8];
    Ref<Object_8> field_8;
    u8 unknown_C[0x8];
    s32 field_14;
};
static_assert(sizeof(Object_7) == 0x18);
struct Object_8 {
    u8 unknown_0[0xD50];
    s32 field_D50;
};
static_assert(sizeof(Object_8) == 0xD54);
struct Object_9 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_9) == 0x54);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 name;
    s32 direction;
    s32 entries;
    s32 field_24;
    u8 unknown_28[0x10];
    s32 field_38;
    s32 field_3C;
};
static_assert(sizeof(SessionMessage) == 0x40);
struct Object_11 {
    u8 unknown_0[0x48];
    Ref<MultiGameLobby> multiGameLobby_48;
};
static_assert(sizeof(Object_11) == 0x4C);
struct Object_12 {
    u8 unknown_0[0xC];
    u8 field_C;
    u8 field_D;
    u8 unknown_E[0x2];
    u16 field_10;
    u8 unknown_12[0x6];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_12) == 0x1C);
struct Object_13 {
    u8 unknown_0[0x18];
    s32 field_18;
    u8 field_1C;
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_13) == 0x20);
struct Object_14 {
    u8 unknown_0[0x18];
    s32 field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(Object_14) == 0x20);
struct Object_15 {
    u8 unknown_0[0x18];
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_15) == 0x20);
struct SessionTransport {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionTransport) == 0x4);
struct Object_17 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_17) == 0xC);
struct MultiGameLobby {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiGameLobby) == 0x4);
#pragma pack(pop)
}
