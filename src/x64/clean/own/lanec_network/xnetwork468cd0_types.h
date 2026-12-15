// xnetwork468cd0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork468cd0 {
#pragma pack(push, 1)
struct Object_1;
struct VoiceLineQueue;
struct Object_3;
struct Shipyard;
struct Object_5;
struct ShipyardStockRecord;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Record54;
struct Bad_alloc_std;
struct Out_of_range_std;
struct Object_16;
struct Object_17;
struct CharacterString;
struct Logic_error_std;
struct Object_20;
struct Object_21;
struct OwnedObjectList;
struct Object_23;
struct Object_24;
struct Object_25;
struct BotStateRegistry;
struct BotStateLevelBombMoveTo;
struct BotStateFollow;
struct BotApproachLevelBomb;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;

struct Object_1 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct VoiceLineQueue {
    s32 count00;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
};
static_assert(sizeof(VoiceLineQueue) == 0xC);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Shipyard {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Shipyard) == 0x14);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct ShipyardStockRecord {
    s32 classId;
    s32 count;
    s32 field_8;
    u32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(ShipyardStockRecord) == 0x24);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    u32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
};
static_assert(sizeof(Object_7) == 0x20);
struct Object_8 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    Ref<Object_9> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    Ref<Object_9> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Record54 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Record54) == 0x4);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Out_of_range_std {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
    s32 field_8;
};
static_assert(sizeof(Out_of_range_std) == 0xC);
struct Object_16 {
    s32 field_0;
    Ref<Object_17> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    Ref<Object_17> field_0;
    Ref<Object_17> field_4;
    Ref<Object_17> field_8;
    u8 unknown_C[0x8];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 field_20;
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_17) == 0x24);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct Object_20 {
    s32 field_0;
    Ref<Object_17> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    Ref<Object_17> field_0;
    Ref<Object_17> field_4;
    Ref<Object_17> field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct OwnedObjectList {
    s32 field_0;
    Ref<Object_23> field_4;
    Ref<Object_25> field_8;
};
static_assert(sizeof(OwnedObjectList) == 0xC);
struct Object_23 {
    Ref<Object_25> field_0;
    Ref<Object_23> field_4;
    Ref<Object_24> field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotStateLevelBombMoveTo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateLevelBombMoveTo) == 0x4);
struct BotStateFollow {
    s32 field_0;
    u8 unknown_4[0x94];
    float field_98;
    u8 unknown_9C[0x4];
    u8 field_A0;
    u8 unknown_A1[0x3];
};
static_assert(sizeof(BotStateFollow) == 0xA4);
struct BotApproachLevelBomb {
    s32 speedRatio24;
    u8 unknown_4[0x4];
    Ref<Object_31> projtime74;
    u8 unknown_C[0xA4];
    float field_B0;
    s32 field_B4;
    u8 unknown_B8[0x24];
    BotStateRegistry field_DC;
    u8 unknown_E0[0x10];
    BotStateLevelBombMoveTo field_F0;
    u8 unknown_F4[0x48];
    u8 items_13C[161];
    u8 unknown_1DD[0x1F];
    s32 field_1FC;
    Ref<BotApproachLevelBomb> botApproachLevelBomb_200;
    s32 field_204;
    s32 field_208;
    s32 field_20C;
    s32 field_210;
    u8 field_214;
    u8 field_215;
    u8 unknown_216[0x2];
    u8 items_218[161];
    u8 unknown_2B9[0x3];
    s32 field_2BC;
    Ref<BotApproachLevelBomb> botApproachLevelBomb_2C0;
    s32 field_2C4;
    s32 field_2C8;
    s32 field_2CC;
    s32 field_2D0;
    u8 unknown_2D4[0xC];
    s32 field_2E0;
    Ref<BotApproachLevelBomb> botApproachLevelBomb_2E4;
    s32 field_2E8;
    s32 field_2EC;
    s32 field_2F0;
    s32 field_2F4;
    float field_2F8;
};
static_assert(sizeof(BotApproachLevelBomb) == 0x2FC);
struct Object_30 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_30) == 0x54);
struct Object_31 {
    u8 unknown_0[0x268];
    float field_268;
};
static_assert(sizeof(Object_31) == 0x26C);
struct Object_32 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Object_33 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    u8 unknown_0[0x10];
    Ref<Object_35> field_10;
};
static_assert(sizeof(Object_34) == 0x14);
struct Object_35 {
    u8 unknown_0[0x15];
    u8 field_15;
    u8 unknown_16[0x2];
    s32 field_18;
    u32 field_1C;
    Ref<void> field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    u8 unknown_30[0x10];
    s32 field_40;
    u8 unknown_44[0x4];
    s32 field_48;
    u8 unknown_4C[0x4];
    s32 field_50;
};
static_assert(sizeof(Object_35) == 0x54);
struct Object_36 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_37) == 0x8);
struct Object_38 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_38) == 0x8);
#pragma pack(pop)
}
