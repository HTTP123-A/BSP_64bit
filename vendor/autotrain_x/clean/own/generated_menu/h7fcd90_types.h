#pragma once
#include "../auto/auto_support.h"

namespace game::h7fcd90 {
#pragma pack(push, 1)
struct Rewards;
struct Object_3;
struct MissionScoreRecord;
struct Object_5;
struct SizedStoragePool;
struct MissionScoring;

struct Rewards {
    u8 unknown_0[0xA0];
    u32 field_A0;
};
static_assert(sizeof(Rewards) == 0xA4);
struct Object_3 {
    Ref<void> field_0;
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct MissionScoreRecord {
    u8 unknown_0[0x6C];
    u32 field_6C;
    Ref<Object_5> field_70;
};
static_assert(sizeof(MissionScoreRecord) == 0x74);
struct Object_5 {
    Ref<Object_5> field_0;
    u8 unknown_4[0x8];
    String name;
    s32 value;
};
static_assert(sizeof(Object_5) == 0x18);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct MissionScoring {
    u8 unknown_0[0x21A0];
    u32 scoreTable;
};
static_assert(sizeof(MissionScoring) == 0x21A4);
#pragma pack(pop)
}
