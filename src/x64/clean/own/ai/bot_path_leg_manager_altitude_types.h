#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_path_leg_manager_altitude {
#pragma pack(push, 1)
struct PlaneClass;
struct Plane;
struct Entry;
struct BotPathLegManager;
struct CriticalSection;
struct LegLock;
struct GameTuning;
struct PlaneClass {
    u8 unknown_0[0x268];
    float radius;
};
static_assert(sizeof(PlaneClass) == 0x26C);
struct Plane {
    u8 unknown_0[0x538];
    Ref<PlaneClass> planeClass;
};
static_assert(sizeof(Plane) == 0x53C);
struct Entry {
    Ref<Plane> plane;
    Vec3 place;
};
static_assert(sizeof(Entry) == 0x10);
struct BotPathLegManager {
    u8 unknown_0[0x4];
    Ref<Entry> entries;
    s32 count;
};
static_assert(sizeof(BotPathLegManager) == 0xC);
struct CriticalSection {
    u8 unknown_0[0x18];
    s32 users;
};
static_assert(sizeof(CriticalSection) == 0x1C);
struct LegLock {
    u8 unknown_0[0x4];
    Ref<CriticalSection> section;
};
static_assert(sizeof(LegLock) == 0x8);
struct GameTuning {
    u8 unknown_0[0x210];
    float field_210;
    u8 unknown_214[0x164];
    float field_378;
};
static_assert(sizeof(GameTuning) == 0x37C);
#pragma pack(pop)
}
