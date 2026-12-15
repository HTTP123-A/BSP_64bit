#pragma once
#include "../auto/auto_support.h"

namespace game::h743e90 {
#pragma pack(push, 1)
struct LandFort;
struct WeaponDirectorBase;
struct Object_3;

struct LandFort {
    u8 unknown_0[0xC0];
    Ref<Object_3> field_C0;
    u8 unknown_C4[0x24C];
    u32 field_310;
    u8 unknown_314[0x438];
    s32 field_74C;
};
static_assert(sizeof(LandFort) == 0x750);
struct WeaponDirectorBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirectorBase) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
#pragma pack(pop)
}
