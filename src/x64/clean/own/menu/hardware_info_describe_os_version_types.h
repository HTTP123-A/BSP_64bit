#pragma once
#include "../auto/auto_support.h"

namespace game::menu_hardware_info_describe_os_version {
#pragma pack(push, 1)
struct HardwareInfo {
    u8 unknown_0[0x234];
    char osVersion[0xA00];
    u8 atLeastWindows2000;
};
static_assert(sizeof(HardwareInfo) == 0xC35);
struct OsVersionInfo {                                                    // OSVERSIONINFOEXA
    u32 size;
    u32 major;
    u32 minor;
    u32 build;
    u32 platform;
    char servicePack[128];
    u16 servicePackMajor;
    u16 servicePackMinor;
    u16 suite;
    u8 product;
    u8 unknown_9B;
};
static_assert(sizeof(OsVersionInfo) == 0x9C);
#pragma pack(pop)
}
