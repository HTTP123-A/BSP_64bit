#pragma once
#include "../auto/auto_support.h"

namespace game::menu_hardware_query_display_driver_version {
#pragma pack(push, 1)
struct AdapterIdentifier;
struct Object_2;
struct Hardware;
struct DisplaySize;
struct DisplayMode;
struct Object_4;
struct Object_5;
struct Object_7;
struct KnownCard;
struct Object_9;

struct AdapterIdentifier {   // D3DADAPTER_IDENTIFIER9
    char driver[512];
    char description[512];
    char deviceName[32];
    u32 driverVersionLow;
    u32 driverVersionHigh;
    u32 vendorId;
    s32 deviceId;
    u32 subSysId;
    u32 revision;
    u8 deviceIdentifier[16];
    u32 whqlLevel;
};
static_assert(sizeof(AdapterIdentifier) == 0x44C);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_9> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Hardware {
    u8 unknown_0[0x10];
    Object_2 field_10;
    u8 unknown_20[0x4];
    s32 field_24;
    s32 field_28;
    u8 unknown_2C[0xA08];
    u32 field_A34;
    u8 unknown_A38[0xFC];
    u32 field_B34;
};
static_assert(sizeof(Hardware) == 0xB38);
struct DisplaySize {
    u32 width;
    u32 height;
};
static_assert(sizeof(DisplaySize) == 0x8);
struct DisplayMode {   // D3DDISPLAYMODE
    u32 width;
    u32 height;
    u32 refreshRate;
    u32 format;
};
static_assert(sizeof(DisplayMode) == 0x10);
struct Object_4 {
    s32 items_0[16];
};
static_assert(sizeof(Object_4) == 0x40);
struct Object_5 {
    u8 unknown_0[0xCC];
    s32 field_CC;
};
static_assert(sizeof(Object_5) == 0xD0);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct KnownCard {
    s32 deviceId;
    u32 name;
    u32 unknown_8;
};
static_assert(sizeof(KnownCard) == 0xC);
struct Object_9 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
#pragma pack(pop)
}
