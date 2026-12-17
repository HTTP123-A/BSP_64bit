#pragma once
#include "../auto/auto_support.h"

namespace game::net_session_client_apply_select_player {
#pragma pack(push, 1)
struct Game;
struct MenuManager;
struct Object_4;
struct SizedStoragePool;
struct MultiGameLobby;
struct TacticalLibraryScreen;

struct Game {
    u8 unknown_0[0x5D4];
    s32 state;
    u8 unknown_5D8[0x170];
    u8 items_748[280];
    u8 unknown_860[0x1068];
    s32 localSlot;
    s32 players[1];
    u8 unknown_18D0[0x1C];
    s32 localPlayer;
};
static_assert(sizeof(Game) == 0x18F0);
struct MenuManager {
    u8 unknown_0[0x48];
    Ref<MultiGameLobby> multiGameLobby_48;
};
static_assert(sizeof(MenuManager) == 0x4C);
struct Object_4 {
    u8 unknown_0[0x70];
    Ref<TacticalLibraryScreen> tacticalLibraryScreen_70;
};
static_assert(sizeof(Object_4) == 0x74);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct MultiGameLobby {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiGameLobby) == 0x4);
struct TacticalLibraryScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TacticalLibraryScreen) == 0x4);
#pragma pack(pop)
}
