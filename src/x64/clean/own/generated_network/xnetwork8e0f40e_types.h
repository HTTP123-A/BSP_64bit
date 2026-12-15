// xnetwork8e0f40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork8e0f40e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_4;
struct Object_5;
struct SessionMessage55;
struct Object_7;
struct Object_6;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_12;
struct SessionMessage;
struct SessionMessage56;
struct SessionMessage57;
struct SessionMessage58;
struct SessionMessage59;
struct SessionMessage60;
struct SessionMessage61;
struct SessionMessage62;
struct Thread;
struct Object_21;
struct BitCursor;
struct SessionMessage69;

struct Object_1 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct SessionMessage55 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    Object_4 field_18;
    Object_5 field_24;
};
static_assert(sizeof(SessionMessage55) == 0x34);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_6 {
    u8 unknown_0[0x1C];
    s32 field_1C;
    u8 unknown_20[0x4];
    Object_7 field_24;
};
static_assert(sizeof(Object_6) == 0x2C);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    Ref<Object_9> field_0;
    u8 unknown_4[0x4];
    Ref<Object_6> field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_10>> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_12 {
    s32 field_0;
};
static_assert(sizeof(Object_12) == 0x4);
struct SessionMessage {
    u8 unknown_0[0x10];
    u8 kind;
    u8 unknown_11[0x7];
    Object_12 name;
    Object_12 direction;
    s32 entries;
    Object_12 field_24;
    Object_12 field_28;
    Object_12 position;
    Object_12 field_30;
    s32 field_34;
    Object_12 field_38;
    Object_12 field_3C;
};
static_assert(sizeof(SessionMessage) == 0x40);
struct SessionMessage56 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage56) == 0x4);
struct SessionMessage57 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage57) == 0x4);
struct SessionMessage58 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage58) == 0x4);
struct SessionMessage59 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage59) == 0x4);
struct SessionMessage60 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage60) == 0x4);
struct SessionMessage61 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage61) == 0x4);
struct SessionMessage62 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage62) == 0x4);
struct Thread {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Thread) == 0x4);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    Ref<Thread> thread_8;
    s32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(Object_21) == 0x28);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage69 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0xB];
    Ref<u16> field_1C;
    s32 field_20;
    u8 unknown_24[0x8];
    s32 field_2C;
};
static_assert(sizeof(SessionMessage69) == 0x30);
#pragma pack(pop)
}
