#pragma once
#include "../auto/auto_support.h"

namespace game::h6d0c80 {
#pragma pack(push, 1)
struct AirField;
struct WeaponDirectorBase;
struct Object_3;

struct AirField {
    u8 unknown_0[0xC0];
    Ref<Object_3> field_C0;
    u8 unknown_C4[0x24C];
    u32 field_310;
    u8 unknown_314[0x5B4];
    s32 field_8C8;
};
static_assert(sizeof(AirField) == 0x8CC);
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
