// xnetwork4c5f10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork4c5f10e {
#pragma pack(push, 1)
struct Object_2;
struct SessionMessageE4;
struct Object_3;
struct BitCursor;
struct Object_5;
struct Session;
struct OnlineStats;
struct Object_8;
struct Object_10;
struct Object_9;
struct Object_11;
struct Object_12;
struct WideString;
struct LocalisedEntry;
struct Object_15;
struct Game;
struct Object_17;
struct Object_18;
struct Object_19;
struct AwardRegistry;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct SingletonLifetime;
struct Object_27;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct SessionMessageE4 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x8];
    u8 field_10;
    u8 unknown_11[0x7];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
    Object_2 field_1C;
};
static_assert(sizeof(SessionMessageE4) == 0x28);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_5 {
    Ref<Object_5> field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
};
static_assert(sizeof(Object_5) == 0x3C);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct OnlineStats {
    u8 unknown_0[0x1EF0];
    Session field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
    u8 unknown_1FE8[0x2F5];
    u8 field_22DD;
    u8 unknown_22DE[0x4D5A];
    s32 field_7038;
};
static_assert(sizeof(OnlineStats) == 0x703C);
struct Object_8 {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0x4];
    SessionMessageE4 field_C;
    s32 field_34;
    u8 unknown_38[0x4];
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
};
static_assert(sizeof(Object_8) == 0x68);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_9 {
    u8 unknown_0[0x2200];
    Object_10 field_2200;
    s32 field_2208;
};
static_assert(sizeof(Object_9) == 0x220C);
struct Object_11 {
    Ref<Object_11> field_0;
    u8 unknown_4[0x4];
    u32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 unknown_0[0x18C8];
    s32 field_18C8;
};
static_assert(sizeof(Object_12) == 0x18CC);
struct WideString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WideString) == 0x4);
struct LocalisedEntry {
    u8 flag00;
    u8 unknown_1[0x3];
    s32 field_4;
    WideString length;
    u8 unknown_C[0x4];
    s32 values;
    s32 field_14;
    u32 field_18;
    u8 unknown_1C[0x1C];
    u32 field_38;
    u8 unknown_3C[0x1C];
    s32 field_58;
    s32 field_5C;
};
static_assert(sizeof(LocalisedEntry) == 0x60);
struct Object_15 {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    u32 field_8;
    u8 unknown_C[0x4];
    s32 field_10;
    s32 field_14;
    u32 field_18;
    u8 unknown_1C[0x1C];
    u32 field_38;
    u8 unknown_3C[0x1C];
    s32 field_58;
    s32 field_5C;
};
static_assert(sizeof(Object_15) == 0x60);
struct Game {
    u8 unknown_0[0x19C8];
    Ref<Object_19> field_19C8;
    u8 unknown_19CC[0x524];
    Session session;
    u8 unknown_1EF4[0xF0];
    s32 sessionMode;
    u8 unknown_1FE8[0x1B8];
    Ref<Object_24> scoring;
    u8 unknown_21A4[0x34];
    Ref<Object_25> field_21D8;
    u8 unknown_21DC[0x4FAC];
    s32 field_7188;
    u8 unknown_718C[0x10];
    u8 field_719C;
    u8 unknown_719D[0x3];
};
static_assert(sizeof(Game) == 0x71A0);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct AwardRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardRegistry) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct SingletonLifetime {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SingletonLifetime) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
#pragma pack(pop)
}
