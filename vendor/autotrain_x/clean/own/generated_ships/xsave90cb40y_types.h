// xsave90cb40y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsave90cb40y {
#pragma pack(push, 1)
struct MissionProgress;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct MissionScoreRecord;
struct Object_6;
struct RepairTask;
struct UnitInstance;
struct Object_10;
struct MissionScoring;

struct MissionProgress {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    u8 unknown_8[0x8];
    Ref<Ref<Object_6>> field_10;
    u8 unknown_14[0x8];
    Ref<Ref<Object_6>> field_1C;
};
static_assert(sizeof(MissionProgress) == 0x20);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    Ref<MissionProgress> missionProgress_0;
    Ref<Object_6> field_4;
    u8 unknown_8[0x4];
    Ref<Object_6> field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct MissionScoreRecord {
    s32 missionCompleted00;
    u8 unknown_4[0x280];
    s32 field_284;
};
static_assert(sizeof(MissionScoreRecord) == 0x288);
struct Object_6 {
    Ref<Object_6> field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    MissionScoreRecord field_14;
};
static_assert(sizeof(Object_6) == 0x29C);
struct RepairTask {
    Ref<UnitInstance> waterTick2c;
    u8 unknown_4[0x20];
    s32 priority;
    u8 unknown_28[0xC];
    float fireSeconds;
    float waterSeconds;
    u8 unknown_3C[0x8];
    u8 reportedRepaired;
    u8 unknown_45[0x3];
};
static_assert(sizeof(RepairTask) == 0x48);
struct UnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitInstance) == 0x4);
struct Object_10 {
    u8 unknown_0[0x21A0];
    Ref<MissionScoring> missionScoring_21A0;
};
static_assert(sizeof(Object_10) == 0x21A4);
struct MissionScoring {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionScoring) == 0x4);
#pragma pack(pop)
}
