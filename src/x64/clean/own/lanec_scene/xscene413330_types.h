// xscene413330_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene413330 {
#pragma pack(push, 1)
struct ResourceParserMap;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Bad_alloc_std;
struct Exception_std;
struct Object_12;
struct TrafficRecord;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct CharacterString;
struct Logic_error_std;
struct Object_21;
struct SettingsRecord30;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct SizedStoragePool;
struct Object_33;
struct Object_34;
struct Object_35;
struct BotTask;
struct BotTaskRocket;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_43;
struct GamePayloadLists;
struct Object_44;
struct SoundStreamControls;
struct Object_46;
struct Object_47;
struct Object_48;
struct Object_49;

struct ResourceParserMap {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(ResourceParserMap) == 0x8);
struct Object_2 {
    Ref<ResourceParserMap> resourceParserMap_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    Ref<ResourceParserMap> resourceParserMap_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    Ref<Object_5> field_0;
    Ref<Object_5> field_4;
    Ref<Object_5> field_8;
    u32 field_C;
    u8 unknown_10[0x9];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_5) == 0x1C);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    Ref<Object_6> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    Ref<Object_6> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_12 {
    u8 field_0;
};
static_assert(sizeof(Object_12) == 0x1);
struct TrafficRecord {
    u8 unknown_0[0x4C];
    s32 field_4C;
    Object_12 field_50;
    u8 unknown_51[0x3];
    Ref<Object_15> field_54;
};
static_assert(sizeof(TrafficRecord) == 0x58);
struct Object_13 {
    u8 unknown_0[0x4C];
    s32 field_4C;
};
static_assert(sizeof(Object_13) == 0x50);
struct Object_14 {
    u8 unknown_0[0x4C];
    s32 field_4C;
    u32 field_50;
};
static_assert(sizeof(Object_14) == 0x54);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_15) == 0x10);
struct Object_16 {
    s32 field_0;
    u8 unknown_4[0x8];
    float field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    u32 field_14;
};
static_assert(sizeof(Object_16) == 0x18);
struct Object_17 {
    s32 field_0;
    u8 unknown_4[0x8];
    float field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    u32 field_14;
};
static_assert(sizeof(Object_17) == 0x18);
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
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct SettingsRecord30 {
    u8 unknown_0[0x30];
    u8 field_30;
    u8 unknown_31[0x3];
    Ref<Object_21> field_34;
};
static_assert(sizeof(SettingsRecord30) == 0x38);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    s32 field_0;
    Ref<Object_26> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    Ref<Object_26> field_0;
    Ref<Ref<Object_26>> field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_26>> field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_29) == 0x14);
struct Object_30 {
    s32 field_0;
    Ref<SizedStoragePool> sizedStoragePool_4;
    s32 field_8;
    u8 unknown_C[0x4];
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_30) == 0x1C);
struct Object_31 {
    Ref<Object_28> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_33 {
    s32 field_0;
    Ref<Object_35> field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    s32 field_0;
    Ref<Object_35> field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    u8 unknown_0[0x4];
    Ref<Object_35> field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct BotTask {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTask) == 0x4);
struct BotTaskRocket {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTaskRocket) == 0x4);
struct Object_38 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct Object_39 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_39) == 0xC);
struct Object_40 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_40) == 0x8);
struct Object_41 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_41) == 0x4);
struct Object_43 {
    Ref<Object_44> field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    u32 field_C;
};
static_assert(sizeof(Object_43) == 0x10);
struct GamePayloadLists {
    u8 unknown_0[0x7138];
    Object_43 field_7138;
};
static_assert(sizeof(GamePayloadLists) == 0x7148);
struct Object_44 {
    Ref<Object_44> field_0;
    Ref<Object_44> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_44) == 0xC);
struct SoundStreamControls {
    Ref<Object_46> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SoundStreamControls) == 0xC);
struct Object_46 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_46) == 0x4);
struct Object_47 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_47) == 0xC);
struct Object_48 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_48) == 0x8);
struct Object_49 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_49) == 0x8);
#pragma pack(pop)
}
