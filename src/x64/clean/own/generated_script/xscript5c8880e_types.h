// xscript5c8880e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript5c8880e {
#pragma pack(push, 1)
struct MissionRecord;
struct MissionTree;
struct Object_3;
struct Object_4;

struct MissionRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionRecord) == 0x4);
struct MissionTree {
    s32 field_0;
    Ref<MissionRecord> missionRecord_4;
    Ref<MissionRecord> field_8;
    Ref<Vec3> field_C;
    u32 field_10;
    u8 unknown_14[0x4];
    s32 groups;
    s32 field_1C;
    s32 field_20;
    u8 unknown_24[0x8];
    Ref<MissionRecord> missionRecord_2C;
};
static_assert(sizeof(MissionTree) == 0x30);
struct Object_3 {
    Ref<MissionTree> missionTree_0;
    Ref<MissionRecord> missionRecord_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
#pragma pack(pop)
}
