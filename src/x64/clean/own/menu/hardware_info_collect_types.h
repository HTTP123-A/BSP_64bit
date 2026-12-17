#pragma once
#include "../auto/auto_support.h"

namespace game::menu_hardware_info_collect {
#pragma pack(push, 1)
struct HardwareInfo;
struct Object_2;

struct HardwareInfo {
    u8 unknown_0[0x2C];
    s32 field_2C;
    s32 field_30;
};
static_assert(sizeof(HardwareInfo) == 0x34);
struct Object_2 {
    u8 unknown_0[0x8];
    u32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
#pragma pack(pop)
}
