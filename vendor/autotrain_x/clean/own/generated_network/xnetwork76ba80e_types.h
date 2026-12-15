// xnetwork76ba80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork76ba80e {
#pragma pack(push, 1)
struct SessionMessage28;
struct SessionMessage23;
struct SessionMessage11;
struct SessionMessage2D;
struct Object_5;
struct Object_6;
struct SessionMessage40;
struct Session;
struct SessionMessage;
struct SessionTransport;
struct GameEmbeddedState;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;

struct SessionMessage28 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(SessionMessage28) == 0x20);
struct SessionMessage23 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(SessionMessage23) == 0x1C);
struct SessionMessage11 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 field_18;
};
static_assert(sizeof(SessionMessage11) == 0x1C);
struct SessionMessage2D {
    u8 unknown_0[0x18];
    u16 field_18;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(SessionMessage2D) == 0x1C);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct SessionMessage40 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(SessionMessage40) == 0x2C);
struct Session {
    u8 unknown_0[0x4];
    u8 serverTransport;
    u8 unknown_5[0xEF];
    s32 role;
    u8 unknown_F8[0x90];
    Ref<SessionTransport> transport;
    Ref<SessionTransport> fallbackTransport;
    u8 unknown_190[0xCC];
    Ref<Ref<Object_17>> field_25C;
    s32 field_260;
    u8 unknown_264[0x18];
    u8 field_27C;
    u8 unknown_27D[0x3];
};
static_assert(sizeof(Session) == 0x280);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u8 name;
    u8 unknown_19[0x3];
};
static_assert(sizeof(SessionMessage) == 0x1C);
struct SessionTransport {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionTransport) == 0x4);
struct GameEmbeddedState {
    u8 unknown_0[0x100];
    u32 field_100;
    u8 unknown_104[0x23];
    u8 field_127;
    u8 field_128;
    u8 field_129;
    u8 field_12A;
    u8 field_12B;
    u8 field_12C;
    u8 field_12D;
    u8 unknown_12E[0x42];
    u32 field_170;
    u32 field_174;
    u8 unknown_178[0x10];
    Ref<Object_13> field_188;
};
static_assert(sizeof(GameEmbeddedState) == 0x18C);
struct Object_12 {
    u8 unknown_0[0x26];
    u8 field_26;
    u8 unknown_27[0x1];
};
static_assert(sizeof(Object_12) == 0x28);
struct Object_13 {
    u8 unknown_0[0x9C];
    u8 field_9C;
    u8 unknown_9D[0x3];
};
static_assert(sizeof(Object_13) == 0xA0);
struct Object_14 {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0xE19520];
    s32 field_E1952C;
    s32 field_E19530;
};
static_assert(sizeof(Object_14) == 0xE19534);
struct Object_15 {
    u8 unknown_0[0x31];
    u8 field_31;
    u8 unknown_32[0x16];
    u32 field_48;
    u32 field_4C;
    u8 unknown_50[0x8];
    u8 field_58;
    u8 unknown_59[0x3];
};
static_assert(sizeof(Object_15) == 0x5C);
struct Object_16 {
    s32 field_0;
    u8 unknown_4[0x114];
    u32 field_118;
};
static_assert(sizeof(Object_16) == 0x11C);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
#pragma pack(pop)
}
