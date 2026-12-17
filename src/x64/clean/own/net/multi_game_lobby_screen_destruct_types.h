#pragma once
#include "../auto/auto_support.h"

namespace game::net_multi_game_lobby_screen_destruct {
#pragma pack(push, 1)
struct GuiScroller;
struct MultiGameLobbyScreen;
struct Object_3;
struct Object_4;
struct Object_5;
struct GuiManager;
struct LobbyMapEntry;
struct MultiChatScreen;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct Widget {
    u32 table;
};
struct Widgets {
    Ref<Ref<Widget>> first;
    Ref<Ref<Widget>> last;
    u32 end;
};
static_assert(sizeof(Widgets) == 0xC);
struct MultiGameLobbyScreen {
    s32 base;
    u8 unknown_4[0x4];
    s32 lobbyPage;
    s32 lobbySettingsPage;
    u8 unknown_10[0x4];
    s32 field_14;
    s32 field_18;
    u8 unknown_1C[0x98];
    s32 field_B4;
    u8 unknown_B8[0x14];
    GuiScroller field_CC;
    u8 unknown_D0[0x64];
    s32 field_134;
    u8 unknown_138[0x20];
    GuiScroller field_158;
    u8 unknown_15C[0x9C];
    Widgets maps;
    u8 unknown_204[0x30];
    Widgets field_234;
    u8 unknown_240[0x4];
    Widgets players;
    u8 unknown_250[0x94];
    Ref<LobbyMapEntry> firstMapEntry;
    Ref<LobbyMapEntry> lastMapEntry;
    s32 field_2EC;
};
static_assert(sizeof(MultiGameLobbyScreen) == 0x2F0);
struct Object_3 {
    u8 unknown_0[0x54];
    Ref<MultiChatScreen> multiChatScreen_54;
};
static_assert(sizeof(Object_3) == 0x58);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct LobbyMapEntry {
    u8 unknown_0[0x24];
};
static_assert(sizeof(LobbyMapEntry) == 0x24);
struct MultiChatScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiChatScreen) == 0x4);
#pragma pack(pop)
}
