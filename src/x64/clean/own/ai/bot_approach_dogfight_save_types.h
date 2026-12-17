#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_approach_dogfight_save {
#pragma pack(push, 1)
struct BotApproachTargetRef;
struct BotApproachDogfight;
struct ArchiveWriterRef;
struct Object_4;

struct BotApproachTargetRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproachTargetRef) == 0x4);
struct BotApproachDogfight {
    u8 unknown_0[0x2C];
    BotApproachTargetRef field_2C;
    u8 unknown_30[0x9C];
    s32 field_CC;
    u8 field_D0;
    u8 unknown_D1[0xB];
    float field_DC;
    float field_E0;
    u8 unknown_E4[0x4];
    float field_E8;
};
static_assert(sizeof(BotApproachDogfight) == 0xEC);
struct ArchiveWriterRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveWriterRef) == 0x4);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
#pragma pack(pop)
}
