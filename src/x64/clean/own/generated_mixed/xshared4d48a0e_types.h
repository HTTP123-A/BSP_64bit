// xshared4d48a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared4d48a0e {
#pragma pack(push, 1)
struct PooledStringList;
struct Object_2;
struct Object_4;
struct Object_5;
struct Object_6;
struct GameRecord;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_12;
struct ParticipantRecord;
struct Object_13;
struct PromptResult;
struct Session;
struct Game;

struct PooledStringList {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(PooledStringList) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct GameRecord {
    s32 field_0;
    Object_4 field_4;
    Object_5 field_14;
    Object_6 field_24;
    u8 unknown_34[0x4];
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    u8 unknown_44[0x4];
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    u8 unknown_54[0x4];
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    u8 unknown_64[0x4];
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    u8 unknown_74[0x4];
    s32 field_78;
    s32 field_7C;
    s32 field_80;
};
static_assert(sizeof(GameRecord) == 0x84);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    s32 field_0;
    float field_4;
    u32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    Ref<Object_9> field_0;
    Ref<Object_9> field_4;
    Ref<Object_9> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_9) == 0x18);
struct Object_10 {
    Ref<Object_7> field_0;
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct ParticipantRecord {
    s32 field_0;
    u8 unknown_4[0xC];
    u16 field_10;
    u8 unknown_12[0x2];
    s32 field_14;
    u8 unknown_18[0x2];
    u8 field_1A;
    u8 unknown_1B[0xD];
    s32 field_28;
    s32 field_2C;
    u8 unknown_30[0x8];
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    u8 field_48;
    u8 unknown_49[0x3];
    s32 field_4C;
    s32 field_50;
    u8 unknown_54[0x24];
    u8 field_78;
    u8 unknown_79[0xF];
    u8 field_88;
    u8 field_89;
    u8 unknown_8A[0x2];
    float field_8C;
    u8 field_90;
    u8 unknown_91[0x3];
    s32 field_94;
    Object_12 field_98;
    s32 field_A4;
    s32 field_A8;
    u8 unknown_AC[0x1C];
    u8 field_C8;
    u8 unknown_C9[0x17];
    s32 field_E0;
    s32 field_E4;
    s32 field_E8;
    u32 field_EC;
    u8 unknown_F0[0x14];
    s32 field_104;
    s32 field_108;
    s32 field_10C;
    s32 field_110;
};
static_assert(sizeof(ParticipantRecord) == 0x114);
struct Object_13 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct PromptResult {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PromptResult) == 0x4);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Game {
    u8 unknown_0[0x1EF0];
    Session session;
    u8 unknown_1EF4[0xF0];
    s32 sessionMode;
};
static_assert(sizeof(Game) == 0x1FE8);
#pragma pack(pop)
}
