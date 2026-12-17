#pragma once
#include "../auto/auto_support.h"

namespace game::save_air_field_serialize {
#pragma pack(push, 1)
struct AirOpsBlock;
struct AirField;
struct Archive;
struct Runway;
struct Hangar;
struct WeaponDirector;
struct PathObject;

struct AirOpsBlock {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirOpsBlock) == 0x4);
struct AirField {
    u8 unknown_0[0x72C];
    AirOpsBlock airBase;
    u8 unknown_730[0x7C];
    Ref<Runway> runway;
    u8 unknown_7B0[0x80];
    Ref<Hangar> hangars;
    u32 hangarCount;
    u8 unknown_838[0x90];
    Ref<WeaponDirector> weaponDirector;
};
static_assert(sizeof(AirField) == 0x8CC);
struct Archive {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Archive) == 0x4);
struct Runway {
    u8 unknown_0[0xB0];
    float width;
    float length;
};
static_assert(sizeof(Runway) == 0xB8);
struct Hangar {
    s32 entity;
    Ref<PathObject> entryPath;
    Ref<PathObject> exitPath;
};
static_assert(sizeof(Hangar) == 0xC);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct PathObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PathObject) == 0x4);
#pragma pack(pop)
}
