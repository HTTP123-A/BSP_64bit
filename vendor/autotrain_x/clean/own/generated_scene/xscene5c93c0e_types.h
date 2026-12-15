// xscene5c93c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene5c93c0e {
#pragma pack(push, 1)
struct Object_1;
struct Bad_alloc_std;
struct MissionRecord;
struct MissionGroup;
struct Object_6;
struct Object_7;
struct MissionTree;

struct Object_1 {
    u8 unknown_0[0x4];
    u32 field_4;
    u32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct MissionRecord {
    u8 unknown_0[0x434];
    Ref<Object_1> field_434;
    u8 field_438;
    u8 unknown_439[0x3];
};
static_assert(sizeof(MissionRecord) == 0x43C);
struct MissionGroup {
    s32 name;
    s32 field_4;
    String field_8;
    String field_10;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    Object_1 missions;
    u8 field_34;
    u8 unknown_35[0x3];
    Ref<Object_7> field_38;
};
static_assert(sizeof(MissionGroup) == 0x3C);
struct Object_6 {
    Ref<Object_1> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<MissionGroup> missionGroup_4;
    Ref<MissionGroup> missionGroup_8;
    Ref<MissionGroup> missionGroup_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct MissionTree {
    u8 items_0[52];
};
static_assert(sizeof(MissionTree) == 0x34);
#pragma pack(pop)
}
