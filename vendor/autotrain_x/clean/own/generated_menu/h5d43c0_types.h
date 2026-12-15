#pragma once
#include "../auto/auto_support.h"

namespace game::h5d43c0 {
#pragma pack(push, 1)
struct HudPauseMultiScreen;
struct Object_2;
struct Object_4;
struct HudPauseScreen;
struct MenuPromptScreen;
struct Session;
struct Game;
struct Object_9;
struct Object_10;
struct MultiMenu;
struct Object_12;

struct HudPauseMultiScreen {
    u8 unknown_0[0xC];
    Ref<Object_9> field_C;
    Ref<Object_10> page;
};
static_assert(sizeof(HudPauseMultiScreen) == 0x14);
struct Object_2 {
    u8 unknown_0[0xF4];
    String field_F4;
};
static_assert(sizeof(Object_2) == 0xFC);
struct Object_4 {
    u8 unknown_0[0xD8];
    Ref<HudPauseScreen> hudPauseScreen_D8;
};
static_assert(sizeof(Object_4) == 0xDC);
struct HudPauseScreen {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(HudPauseScreen) == 0x14);
struct MenuPromptScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuPromptScreen) == 0x4);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Game {
    u8 unknown_0[0x18C8];
    s32 localSlot;
    u8 unknown_18CC[0x624];
    Session session;
    u8 unknown_1EF4[0x298];
    u8 paused;
    u8 unknown_218D[0x3];
};
static_assert(sizeof(Game) == 0x2190);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct MultiMenu {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiMenu) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
#pragma pack(pop)
}
