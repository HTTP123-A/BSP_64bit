// xnetwork76f630e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork76f630e {
#pragma pack(push, 1)
struct SessionMessage2F;
struct Object_3;
struct MovCam;
struct Object_5;
struct SessionTransport;
struct Object_7;
struct Object_8;
struct SessionMessage33;
struct SessionMessage34;
struct GamePeerRows;
struct SessionInfo;
struct GamePeerPairs;
struct Session;
struct SessionMessage19;
struct Game;
struct Object_17;
struct Object_19;
struct Object_18;
struct Object_20;
struct Object_21;
struct Math;
struct Object_23;
struct Object_24;
struct Object_25;
struct XLiveSession;
struct Object_26;
struct SessionMessage;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct MultiGameLobby;

struct SessionMessage2F {
    u8 unknown_0[0x1C];
    s32 field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    s32 field_24;
};
static_assert(sizeof(SessionMessage2F) == 0x28);
struct Object_3 {
    u8 unknown_0[0x98];
    Ref<MovCam> movCam_98;
};
static_assert(sizeof(Object_3) == 0x9C);
struct MovCam {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovCam) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct SessionTransport {
    u8 unknown_0[0xC];
    Ref<Ref<Object_7>> field_C;
    s32 field_10;
    u8 unknown_14[0x88];
    s32 field_9C;
};
static_assert(sizeof(SessionTransport) == 0xA0);
struct Object_7 {
    u8 unknown_0[0x8];
    Ref<Object_8> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0xD54];
    Ref<Object_23> field_D54;
};
static_assert(sizeof(Object_8) == 0xD58);
struct SessionMessage33 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    String field_18;
    s32 field_20;
    s32 field_24;
    String field_28;
    String field_30;
    s32 field_38;
    s32 field_3C;
};
static_assert(sizeof(SessionMessage33) == 0x40);
struct SessionMessage34 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    String field_18;
};
static_assert(sizeof(SessionMessage34) == 0x20);
struct GamePeerRows {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GamePeerRows) == 0x4);
struct SessionInfo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionInfo) == 0x4);
struct GamePeerPairs {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GamePeerPairs) == 0x4);
struct Session {
    u8 unknown_0[0x8];
    GamePeerRows clientStage9c;
    u8 unknown_C[0xDD];
    u8 field_E9;
    u8 unknown_EA[0xA];
    s32 role;
    s32 field_F8;
    u8 unknown_FC[0x4];
    SessionInfo field_100;
    u8 unknown_104[0x21];
    u8 field_125;
    u8 unknown_126[0x1];
    u8 field_127;
    u8 field_128;
    u8 field_129;
    u8 field_12A;
    u8 field_12B;
    u8 field_12C;
    u8 field_12D;
    u8 unknown_12E[0x2];
    u32 field_130;
    u8 unknown_134[0x35];
    u8 field_169;
    u8 field_16A;
    u8 unknown_16B[0x5];
    s32 field_170;
    s32 field_174;
    u8 unknown_178[0x10];
    Ref<SessionTransport> transport;
    Ref<SessionTransport> fallbackTransport;
    GamePeerPairs field_190;
    u8 unknown_194[0xAC];
    float field_240;
    u8 unknown_244[0x4];
    s32 field_248;
    u8 unknown_24C[0x24];
    float field_270;
    u8 field_274;
    u8 unknown_275[0x3];
    float field_278;
    u8 field_27C;
    u8 field_27D;
    u8 unknown_27E[0x12];
    u8 field_290;
    u8 unknown_291[0x3];
};
static_assert(sizeof(Session) == 0x294);
struct SessionMessage19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage19) == 0x4);
struct Game {
    u8 unknown_0[0x5D4];
    s32 state;
    u8 unknown_5D8[0x24];
    s32 mission;
    u8 unknown_600[0x8];
    u8 field_608;
    u8 unknown_609[0x3];
    s32 field_60C;
    u8 unknown_610[0x8];
    s32 field_618;
    u8 unknown_61C[0x8D];
    u8 field_6A9;
    u8 unknown_6AA[0x1222];
    Ref<Object_32> players[1];
    u8 unknown_18D0[0x1C];
    s32 localPlayer;
    u8 unknown_18F0[0x5F5];
    u8 field_1EE5;
    u8 unknown_1EE6[0x2];
};
static_assert(sizeof(Game) == 0x1EE8);
struct Object_17 {
    u8 unknown_0[0x5C];
    Ref<Object_18> field_5C;
};
static_assert(sizeof(Object_17) == 0x60);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_18 {
    u8 unknown_0[0x24];
    Object_19 field_24;
};
static_assert(sizeof(Object_18) == 0x30);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_21) == 0x8);
struct Math {
    float field_0;
    float field_4;
};
static_assert(sizeof(Math) == 0x8);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0xC];
    float field_14;
};
static_assert(sizeof(Object_23) == 0x18);
struct Object_24 {
    u8 unknown_0[0xD50];
    Ref<Object_25> field_D50;
};
static_assert(sizeof(Object_24) == 0xD54);
struct Object_25 {
    u8 unknown_0[0x1C];
    s32 field_1C;
    s32 field_20;
    u8 unknown_24[0x5C];
    s32 field_80;
    s32 field_84;
};
static_assert(sizeof(Object_25) == 0x88);
struct XLiveSession {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveSession) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4D];
    u8 field_4D;
    u8 unknown_4E[0x204A];
    XLiveSession field_2098;
};
static_assert(sizeof(Object_26) == 0x209C);
struct SessionMessage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage) == 0x4);
struct Object_29 {
    u8 unknown_0[0x18];
    s32 field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(Object_29) == 0x20);
struct Object_30 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    u8 unknown_0[0x48];
    Ref<MultiGameLobby> multiGameLobby_48;
};
static_assert(sizeof(Object_31) == 0x4C);
struct Object_32 {
    u8 unknown_0[0x10];
    u16 field_10;
    u8 unknown_12[0x46];
    u32 field_58;
};
static_assert(sizeof(Object_32) == 0x5C);
struct MultiGameLobby {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiGameLobby) == 0x4);
#pragma pack(pop)
}
