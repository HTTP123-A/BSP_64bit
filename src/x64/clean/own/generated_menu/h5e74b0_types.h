#pragma once
#include "../auto/auto_support.h"

namespace game::h5e74b0 {
#pragma pack(push, 1)
struct MenuPromptScreen;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct PlayerProfile;
struct Game;
struct Object_9;

struct MenuPromptScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuPromptScreen) == 0x4);
struct Object_3 {
    u32 table;
    u8 unknown_4[0x49];
    u8 field_4D;
    u8 unknown_4E[0x2];
};
static_assert(sizeof(Object_3) == 0x50);
struct Object_4 {
    u8 unknown_0[0xE0];
    s32 field_E0;
};
static_assert(sizeof(Object_4) == 0xE4);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_6>> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x28];
    s32 field_28;
    s32 field_2C;
    u8 unknown_30[0x8];
    u8 field_38;
    u8 unknown_39[0x3];
};
static_assert(sizeof(Object_6) == 0x3C);
struct PlayerProfile {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlayerProfile) == 0x4);
struct Game {
    u8 unknown_0[0x650];
    PlayerProfile profile;
    u8 unknown_654[0x54];
    u8 field_6A8;
    u8 field_6A9;
    u8 unknown_6AA[0x2];
};
static_assert(sizeof(Game) == 0x6AC);
struct Object_9 {
    u8 unknown_0[0x48];
    s32 field_48;
    s32 field_4C;
};
static_assert(sizeof(Object_9) == 0x50);
#pragma pack(pop)
}
