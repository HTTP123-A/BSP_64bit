// xnetwork76cd20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork76cd20e {
#pragma pack(push, 1)
struct SmoothedRemainderTriplet;
struct Session;
struct Object_3;
struct SessionMessage33;
struct BitCursor;
struct Object_6;
struct SessionMessage4D;
struct Object_8;
struct SessionMessage;
struct Object_10;
struct Game;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct SessionTransport;
struct Object_20;
struct Object_21;
struct MMultiPlayer;
struct HudCounters;
struct Object_24;

struct SmoothedRemainderTriplet {
    u8 unknown_0[0x1C];
    u32 field_1C;
};
static_assert(sizeof(SmoothedRemainderTriplet) == 0x20);
struct Session {
    u8 unknown_0[0xC];
    SmoothedRemainderTriplet clientSceneMatchC4;
    u8 unknown_2C[0xC8];
    s32 role;
    u8 unknown_F8[0x90];
    Ref<SessionTransport> transport;
    Ref<Object_21> fallbackTransport;
};
static_assert(sizeof(Session) == 0x190);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    u32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct SessionMessage33 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x7];
    u32 field_18;
    u8 unknown_1C[0x4];
    s32 field_20;
    s32 field_24;
    u32 field_28;
    u8 unknown_2C[0x4];
    u32 field_30;
    u8 unknown_34[0x4];
    s32 field_38;
    s32 field_3C;
};
static_assert(sizeof(SessionMessage33) == 0x40);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_6 {
    u8 unknown_0[0x40];
    Ref<Object_12> field_40;
    u8 unknown_44[0x84];
    Ref<HudCounters> hudCounters_C8;
};
static_assert(sizeof(Object_6) == 0xCC);
struct SessionMessage4D {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage4D) == 0x4);
struct Object_8 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_8) == 0x178);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 name;
    u16 direction;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(SessionMessage) == 0x20);
struct Object_10 {
    u8 unknown_0[0x18];
    s32 field_18;
    u16 field_1C;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_10) == 0x20);
struct Game {
    u8 unknown_0[0x624];
    s32 field_624;
    u8 unknown_628[0x12C4];
    s32 localPlayer;
    u8 unknown_18F0[0x5F3];
    u8 field_1EE3;
    u8 field_1EE4;
    u8 unknown_1EE5[0xFF];
    s32 sessionMode;
    u8 unknown_1FE8[0x1B8];
    s32 scoring;
};
static_assert(sizeof(Game) == 0x21A4);
struct Object_12 {
    u8 unknown_0[0x78];
    s32 field_78;
};
static_assert(sizeof(Object_12) == 0x7C);
struct Object_13 {
    u8 unknown_0[0x14];
    Ref<Object_14> field_14;
};
static_assert(sizeof(Object_13) == 0x18);
struct Object_14 {
    u8 unknown_0[0xE];
    u8 field_E;
    u8 unknown_F[0x1];
    u16 field_10;
    u8 unknown_12[0x6];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_14) == 0x1C);
struct Object_15 {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_15) == 0x1C);
struct Object_16 {
    u8 unknown_0[0x60];
    Ref<Object_17> field_60;
};
static_assert(sizeof(Object_16) == 0x64);
struct Object_17 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct SessionTransport {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionTransport) == 0x4);
struct Object_20 {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_20) == 0x1C);
struct Object_21 {
    u8 unknown_0[0x9C];
    s32 field_9C;
};
static_assert(sizeof(Object_21) == 0xA0);
struct MMultiPlayer {
    u8 unknown_0[0x188];
    Ref<SessionTransport> sessionTransport_188;
    Ref<SessionTransport> sessionTransport_18C;
};
static_assert(sizeof(MMultiPlayer) == 0x190);
struct HudCounters {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudCounters) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
#pragma pack(pop)
}
