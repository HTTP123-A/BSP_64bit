// xmenu624550_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu624550 {
#pragma pack(push, 1)
struct Object_2;
struct Object_1;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Bad_alloc_std;
struct Object_12;
struct RewardsScoreRow;
struct ProfileBonusRecord;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct RewardsRecord10;
struct Object_21;
struct HudSceneInitScreen;
struct Object_23;
struct HudSpectatorScreen;
struct Exception_std;

struct Object_2 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_2) == 0x54);
struct Object_1 {
    u8 items_0[1];
    u8 unknown_1[0x4F];
    s32 field_50;
};
static_assert(sizeof(Object_1) == 0x54);
struct Object_3 {
    u8 items_0[1];
    u8 unknown_1[0x4F];
    s32 field_50;
};
static_assert(sizeof(Object_3) == 0x54);
struct Object_4 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_4) == 0x54);
struct Object_5 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_5) == 0x54);
struct Object_6 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_6) == 0x54);
struct Object_7 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_7) == 0x54);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_9 {
    Ref<Object_9> field_0;
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    Ref<Object_9> field_0;
};
static_assert(sizeof(Object_10) == 0x4);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_12 {
    Ref<RewardsScoreRow> rewardsScoreRow_0;
    Ref<RewardsScoreRow> rewardsScoreRow_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct RewardsScoreRow {
    u8 id0[1];
    u8 unknown_1[0x3];
    s32 id4;
    s32 name;
    s32 field_C;
    s32 clan;
    s32 field_14;
    s32 side;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 score;
    s32 field_54;
    s32 rank;
    s32 field_5C;
    s32 field_60;
    Ref<Object_18> field_64;
};
static_assert(sizeof(RewardsScoreRow) == 0x68);
struct ProfileBonusRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ProfileBonusRecord) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_15) == 0x10);
struct Object_16 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct RewardsRecord10 {
    u8 unknown_0[0x8];
    String field_8;
    s32 field_10;
    Ref<Object_15> field_14;
};
static_assert(sizeof(RewardsRecord10) == 0x18);
struct Object_21 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_21) == 0x8);
struct HudSceneInitScreen {
    u8 unknown_0[0x1C];
    u32 page;
};
static_assert(sizeof(HudSceneInitScreen) == 0x20);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct HudSpectatorScreen {
    u8 unknown_0[0x8];
    u32 root;
};
static_assert(sizeof(HudSpectatorScreen) == 0xC);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
#pragma pack(pop)
}
