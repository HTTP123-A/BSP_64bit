#pragma once
#include "../auto/auto_support.h"

namespace game::menu_rewards_screen_continue {
#pragma pack(push, 1)
struct Object_2;
struct RewardsScreen;
struct Session;
struct Object_3;
struct FrontEndManager;
struct Object_6;
struct Object_7;
struct Object_8;
struct MultiMenu;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct RewardsScreen {
    u8 unknown_0[0x58];
    s32 field_58;
    u8 unknown_5C[0x78];
    Ref<Object_7> field_D4;
    u8 unknown_D8[0x160];
    Object_2 field_238;
    u8 unknown_244[0x14];
    u8 field_258;
    u8 unknown_259[0x3];
    Ref<Object_8> field_25C;
};
static_assert(sizeof(RewardsScreen) == 0x260);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Object_3 {
    u8 unknown_0[0x610];
    u8 field_610;
    u8 unknown_611[0x18DF];
    Session field_1EF0;
    u8 unknown_1EF4[0xF4];
    s32 field_1FE8;
};
static_assert(sizeof(Object_3) == 0x1FEC);
struct FrontEndManager {
    u8 unknown_0[0x3C];
    u8 active;
    u8 unknown_3D[0x3];
};
static_assert(sizeof(FrontEndManager) == 0x40);
struct Object_6 {
    u8 unknown_0[0x4D];
    u8 field_4D;
    u8 unknown_4E[0x2];
};
static_assert(sizeof(Object_6) == 0x50);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct MultiMenu {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiMenu) == 0x4);
#pragma pack(pop)
}
