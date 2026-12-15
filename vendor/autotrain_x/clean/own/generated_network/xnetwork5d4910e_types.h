// xnetwork5d4910e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork5d4910e {
#pragma pack(push, 1)
struct LobbySlotSwap;
struct LobbySettings;
struct Object_3;
struct Object_4;
struct SessionRecord;
struct Object_6;
struct Object_8;
struct Session;
struct Game;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct MultiGameLobby;
struct Object_15;
struct Object_16;
struct MultiGameLobbyScreen;
struct Object_18;

struct LobbySlotSwap {
    u8 unknown_0[0x2F0];
    s32 field_2F0;
    s32 field_2F4;
};
static_assert(sizeof(LobbySlotSwap) == 0x2F8);
struct LobbySettings {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(LobbySettings) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct SessionRecord {
    u8 unknown_0[0x274];
    u8 field_274;
    u8 unknown_275[0x3];
};
static_assert(sizeof(SessionRecord) == 0x278);
struct Object_6 {
    u8 unknown_0[0x2E4];
    s32 field_2E4;
    u8 unknown_2E8[0x8];
    s32 field_2F0;
};
static_assert(sizeof(Object_6) == 0x2F4);
struct Object_8 {
    u8 field_0;
    u8 unknown_1[0x2];
    u8 field_3;
    u8 unknown_4[0x1B];
    s32 field_1F;
    u8 unknown_23[0xF4];
    u8 field_117;
    u8 field_118;
    u8 unknown_119[0x1E];
    s32 field_137;
    u8 unknown_13B[0xF4];
    u8 field_22F;
    u8 field_230;
    u8 unknown_231[0x1E];
    s32 field_24F;
    u8 unknown_253[0xF4];
    u8 field_347;
    u8 field_348;
    u8 unknown_349[0x1E];
    s32 field_367;
    u8 unknown_36B[0xF5];
    u32 field_460;
};
static_assert(sizeof(Object_8) == 0x464);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Game {
    u8 unknown_0[0x751];
    Object_8 field_751;
    u8 unknown_BB5[0xD13];
    s32 localSlot;
    Ref<Object_10> players[393];
    Session session;
    u8 unknown_1EF4[0xF0];
    s32 sessionMode;
    u8 unknown_1FE8[0x1A4];
    u8 paused;
    u8 unknown_218D[0x3];
};
static_assert(sizeof(Game) == 0x2190);
struct Object_10 {
    u8 unknown_0[0xC];
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    u8 items_0[1];
    u8 unknown_1[0x1];
    u8 field_2;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4D];
    u8 field_4D;
    u8 unknown_4E[0x2];
};
static_assert(sizeof(Object_12) == 0x50);
struct Object_13 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_13) == 0x2C);
struct MultiGameLobby {
    u8 unknown_0[0x18];
    Ref<Object_18> field_18;
    u8 unknown_1C[0x20C];
    Ref<Object_15> field_228;
};
static_assert(sizeof(MultiGameLobby) == 0x22C);
struct Object_15 {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x2];
};
static_assert(sizeof(Object_15) == 0x88);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct MultiGameLobbyScreen {
    u8 unknown_0[0x280];
    u8 field_280;
    u8 field_281;
    u8 unknown_282[0x2];
};
static_assert(sizeof(MultiGameLobbyScreen) == 0x284);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
#pragma pack(pop)
}
