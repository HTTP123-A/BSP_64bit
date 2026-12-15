// xmission5942a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission5942a0e {
#pragma pack(push, 1)
struct MissionScoreRecord;
struct MissionScorePair;
struct Object_4;
struct Object_5;
struct MissionRecord;
struct Object_7;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct MissionSideBlock;
struct Object_29;
struct StringVector;
struct MissionRecordHeader;
struct Object_32;
struct Object_33;
struct Object_34;
struct MissionProgress;

struct MissionScoreRecord {
    u8 unknown_0[0x284];
    s32 field_284;
};
static_assert(sizeof(MissionScoreRecord) == 0x288);
struct MissionScorePair {
    s32 field_0;
    s32 field_4;
    MissionScoreRecord field_8;
};
static_assert(sizeof(MissionScorePair) == 0x290);
struct Object_4 {
    u8 unknown_0[0x284];
    s32 field_284;
};
static_assert(sizeof(Object_4) == 0x288);
struct Object_5 {
    u8 unknown_0[0x168];
    u8 field_168;
    u8 unknown_169[0x3];
};
static_assert(sizeof(Object_5) == 0x16C);
struct MissionRecord {
    u8 unknown_0[0xB8];
    u8 sides;
    u8 unknown_B9[0x3];
};
static_assert(sizeof(MissionRecord) == 0xBC);
struct Object_7 {
    u8 unknown_0[0x6B4];
    Ref<MissionProgress> missionProgress_6B4;
};
static_assert(sizeof(Object_7) == 0x6B8);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_15) == 0x10);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct Object_24 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_24) == 0x10);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_25) == 0x10);
struct Object_26 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_26) == 0x10);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_27) == 0x10);
struct Object_28 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_28) == 0x10);
struct MissionSideBlock {
    u8 enabled;
    u8 unknown_1[0x3];
    String briefingKey;
    s32 field_C;
    s32 field_10;
    Object_9 objectivesA;
    Object_10 objectivesB;
    Object_11 field_34;
    Object_12 field_44;
    Object_13 field_54;
    Object_14 loadingText;
    Object_15 field_74;
    Object_16 field_84;
    Object_17 field_94;
    Object_18 field_A4;
    Object_19 field_B4;
    Object_20 field_C4;
    Object_21 field_D4;
    Object_22 field_E4;
    Object_23 field_F4;
    Object_24 field_104;
    Object_25 field_114;
    Object_26 field_124;
    Object_27 field_134;
    Object_28 field_144;
};
static_assert(sizeof(MissionSideBlock) == 0x154);
struct Object_29 {
    u8 field_0;
    u8 unknown_1[0xB];
    s32 field_C;
    s32 field_10;
    u32 field_14;
    u8 unknown_18[0xC];
    u32 field_24;
    u8 unknown_28[0xC];
    u32 field_34;
    u8 unknown_38[0xC];
    u32 field_44;
    u8 unknown_48[0xC];
    u32 field_54;
    u8 unknown_58[0xC];
    u32 field_64;
    u8 unknown_68[0xC];
    u32 field_74;
    u8 unknown_78[0xC];
    u32 field_84;
    u8 unknown_88[0xC];
    u32 field_94;
    u8 unknown_98[0xC];
    u32 field_A4;
    u8 unknown_A8[0xC];
    u32 field_B4;
    u8 unknown_B8[0xC];
    u32 field_C4;
    u8 unknown_C8[0xC];
    u32 field_D4;
    u8 unknown_D8[0xC];
    u32 field_E4;
    u8 unknown_E8[0xC];
    u32 field_F4;
    u8 unknown_F8[0xC];
    u32 field_104;
    u8 unknown_108[0xC];
    u32 field_114;
    u8 unknown_118[0xC];
    u32 field_124;
    u8 unknown_128[0xC];
    u32 field_134;
    u8 unknown_138[0xC];
    u32 field_144;
};
static_assert(sizeof(Object_29) == 0x148);
struct StringVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StringVector) == 0x4);
struct MissionRecordHeader {
    u8 field_0;
    u8 unknown_1[0x3];
    String field_4;
    s32 field_C;
    s32 field_10;
    StringVector field_14;
    u8 unknown_18[0xC];
    StringVector field_24;
    u8 unknown_28[0xC];
    StringVector field_34;
    u8 unknown_38[0xC];
    StringVector field_44;
    u8 unknown_48[0xC];
    StringVector field_54;
    u8 unknown_58[0xC];
    StringVector field_64;
    u8 unknown_68[0xC];
    StringVector field_74;
    u8 unknown_78[0xC];
    StringVector field_84;
    u8 unknown_88[0xC];
    StringVector field_94;
    u8 unknown_98[0xC];
    StringVector field_A4;
    u8 unknown_A8[0xC];
    StringVector field_B4;
    u8 unknown_B8[0xC];
    StringVector field_C4;
    u8 unknown_C8[0xC];
    StringVector field_D4;
    u8 unknown_D8[0xC];
    StringVector field_E4;
    u8 unknown_E8[0xC];
    StringVector field_F4;
    u8 unknown_F8[0xC];
    StringVector field_104;
    u8 unknown_108[0xC];
    StringVector field_114;
    u8 unknown_118[0xC];
    StringVector field_124;
    u8 unknown_128[0xC];
    StringVector field_134;
    u8 unknown_138[0xC];
    StringVector field_144;
};
static_assert(sizeof(MissionRecordHeader) == 0x148);
struct Object_32 {
    u8 field_0;
    u8 unknown_1[0xB];
    s32 field_C;
    s32 field_10;
    u32 field_14;
    u8 unknown_18[0xC];
    u32 field_24;
    u8 unknown_28[0xC];
    u32 field_34;
    u8 unknown_38[0xC];
    u32 field_44;
    u8 unknown_48[0xC];
    u32 field_54;
    u8 unknown_58[0xC];
    u32 field_64;
    u8 unknown_68[0xC];
    u32 field_74;
    u8 unknown_78[0xC];
    u32 field_84;
    u8 unknown_88[0xC];
    u32 field_94;
    u8 unknown_98[0xC];
    u32 field_A4;
    u8 unknown_A8[0xC];
    u32 field_B4;
    u8 unknown_B8[0xC];
    u32 field_C4;
    u8 unknown_C8[0xC];
    u32 field_D4;
    u8 unknown_D8[0xC];
    u32 field_E4;
    u8 unknown_E8[0xC];
    u32 field_F4;
    u8 unknown_F8[0xC];
    u32 field_104;
    u8 unknown_108[0xC];
    u32 field_114;
    u8 unknown_118[0xC];
    u32 field_124;
    u8 unknown_128[0xC];
    u32 field_134;
    u8 unknown_138[0xC];
    u32 field_144;
};
static_assert(sizeof(Object_32) == 0x148);
struct Object_33 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x8];
    u8 field_1C;
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_34) == 0x20);
struct MissionProgress {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionProgress) == 0x4);
#pragma pack(pop)
}
