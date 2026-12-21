#pragma once
#include "../auto/auto_support.h"

namespace game::h4db290 {
#pragma pack(push, 1)
struct Game;
struct Object_3;
struct XLiveSystem;
struct MenuPromptScreen;
struct StorageOperation;
struct Object_7;
struct Object_8;
struct Object_9;

struct Game {
    u8 unknown_0[0x5D4];
    s32 state;
    u8 unknown_5D8[0x38];
    u8 field_610;
    u8 unknown_611[0xE];
    u8 hudOff;
    u8 field_620;
    u8 unknown_621[0x19C3];
    s32 sessionMode;
    u8 unknown_1FE8[0x198];
    u8 field_2180;
    u8 unknown_2181[0x3];
};
static_assert(sizeof(Game) == 0x2184);
struct Object_3 {
    s32 field_0;
    Ref<String> field_4;
    String field_8;
};
static_assert(sizeof(Object_3) == 0x10);
struct XLiveSystem {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveSystem) == 0x4);
struct MenuPromptScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuPromptScreen) == 0x4);
struct StorageOperation {
    u8 unknown_0[0x4];
    s32 updateGuard00e194b8;
};
static_assert(sizeof(StorageOperation) == 0x8);
struct Object_7 {
    u8 unknown_0[0x10];
    s32 field_10;
    u8 unknown_14[0x8];
    u32 field_1C;
    u8 unknown_20[0x30];
    s32 field_50;
};
static_assert(sizeof(Object_7) == 0x54);
struct Object_8 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
#pragma pack(pop)
}
