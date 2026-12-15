// xmission90abb0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission90abb0f {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct MissionScoreRecord;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_8;
struct SessionMessage;
struct Object_9;
struct Object_10;
struct Object_11;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct MissionScoreRecord {
    s32 missionCompleted00;
    s32 field_4;
    s32 field_8;
    float field_C;
    float field_10;
    float field_14;
    Object_2 field_18;
    u8 unknown_20[0x4];
    Object_2 field_24;
    u8 unknown_2C[0x4];
    Object_2 field_30;
    u8 unknown_38[0x4];
    Object_2 field_3C;
    u8 unknown_44[0x4];
    Object_2 field_48;
    u8 unknown_50[0x4];
    Object_2 field_54;
    u8 unknown_5C[0x4];
    Object_2 field_60;
    u8 unknown_68[0x4];
    Object_2 field_6C;
    u8 unknown_74[0x28];
    Object_2 field_9C;
    u8 unknown_A4[0x4];
    Object_2 field_A8;
    u8 unknown_B0[0x4];
    Object_2 field_B4;
    u8 unknown_BC[0x4];
    Object_2 field_C0;
    u8 unknown_C8[0x4];
    Object_2 field_CC;
    u8 unknown_D4[0x4];
    Object_3 field_D8;
    u8 unknown_E0[0x34];
    Object_2 field_114;
    u8 unknown_11C[0x5C];
    s32 field_178;
    s32 field_17C;
    s32 field_180;
    s32 field_184;
    s32 field_188;
    s32 field_18C;
    u8 unknown_190[0x4];
    s32 field_194;
    u8 unknown_198[0x30];
    s32 field_1C8;
    s32 field_1CC;
    s32 field_1D0;
    s32 field_1D4;
    s32 field_1D8;
    s32 field_1DC;
    s32 field_1E0;
    s32 field_1E4;
    s32 field_1E8;
    Object_2 field_1EC;
    u8 unknown_1F4[0x4];
    Object_2 field_1F8;
    u8 unknown_200[0x50];
    s32 field_250;
};
static_assert(sizeof(MissionScoreRecord) == 0x254);
struct Object_4 {
    Ref<Object_2> field_0;
    Ref<Object_10> field_4;
    Ref<MissionScoreRecord> missionScoreRecord_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    Ref<Object_3> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    Ref<Object_3> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_8 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_8) == 0x8);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 name;
    s32 direction;
    float entries;
    float field_24;
    float field_28;
    s32 position;
    s32 field_30;
    s32 field_34;
    s32 field_38;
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
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    s32 field_74;
    s32 field_78;
    u8 items_7C[5];
    u8 unknown_81[0xFB];
    s32 field_17C;
    s32 field_180;
    s32 field_184;
    s32 field_188;
    float field_18C;
};
static_assert(sizeof(SessionMessage) == 0x190);
struct Object_9 {
    u8 unknown_0[0x1EF0];
    u32 field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
    u8 unknown_1FE8[0x1A4];
    u8 field_218C;
    u8 unknown_218D[0x3];
};
static_assert(sizeof(Object_9) == 0x2190);
struct Object_10 {
    Ref<Object_10> field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    Object_3 field_10;
};
static_assert(sizeof(Object_10) == 0x18);
struct Object_11 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x7];
    s32 field_C;
    Object_3 field_10;
};
static_assert(sizeof(Object_11) == 0x18);
#pragma pack(pop)
}
