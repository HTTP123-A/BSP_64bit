#pragma once
#include "../auto/auto_support.h"

namespace game::mission_player_records_load_scoring {
#pragma pack(push, 1)
struct PointsByClass {                                                    // a map: class of the unit -> points
    u8 unknown_0[0xC];
};
struct PointsByPair {                                                     // a map: class of the unit -> PointsByClass
    u8 unknown_0[0xC];
};
struct MissionPlayerRecords {
    u8 unknown_0[0x1424];
    s32 field_1424;
    PointsByClass remaining;
    PointsByPair kill;
    PointsByPair damage;
    float allyKill, allyHit, allyDamage;
    float neutralKill, neutralHit, neutralDamage;
    float remainingMultiplier;
    float commandMapUsage;
    float suicide;
    float commandViewTimeLimit;
    float actionScore;
    float skirmishScore;
    u8 unknown_147C[0x2C];
    float updateInterval;
    float recalcInterval;
};
static_assert(offsetof(MissionPlayerRecords, allyKill) == 0x144C && sizeof(MissionPlayerRecords) == 0x14B0);
struct LuaObject {
    s32 words[5];
};
static_assert(sizeof(LuaObject) == 0x14);
struct LuaStateOwner {
    u8 unknown_0[0x4CC];
};
static_assert(sizeof(LuaStateOwner) == 0x4CC);
#pragma pack(pop)
}
