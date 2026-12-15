// xnetwork772020e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork772020e {
#pragma pack(push, 1)
struct Session;
struct Object_3;
struct SessionMessage;
struct MenuManager;
struct MultiChatScreen;
struct Game;
struct SessionMessage33;
struct Object_8;
struct Object_9;
struct SessionMessage09;
struct SessionMessage18;
struct Object_12;
struct Object_13;
struct Object_15;
struct SessionTransport;
struct Object_16;
struct Object_17;
struct Object_18;
struct MultiGameLobby;
struct Object_20;
struct HudCounters;
struct TacticalLibraryScreen;
struct Object_23;

struct Session {
    u8 unknown_0[0x4];
    u8 serverTransport;
    u8 unknown_5[0xEF];
    s32 role;
    u8 unknown_F8[0x90];
    Ref<SessionTransport> transport;
    Ref<SessionTransport> fallbackTransport;
    u8 unknown_190[0xE4];
    u8 field_274;
    u8 unknown_275[0x1B];
    u8 field_290;
    u8 unknown_291[0x3];
};
static_assert(sizeof(Session) == 0x294);
struct Object_3 {
    s32 field_0;
};
static_assert(sizeof(Object_3) == 0x4);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    Object_3 name;
    s32 direction;
    s32 entries;
    s32 field_24;
    float field_28;
    u8 unknown_2C[0x4];
    u32 field_30;
    u8 unknown_34[0x4];
    s32 field_38;
    s32 field_3C;
};
static_assert(sizeof(SessionMessage) == 0x40);
struct MenuManager {
    u8 unknown_0[0x48];
    Ref<MultiGameLobby> multiGameLobby_48;
    u8 unknown_4C[0x8];
    Ref<MultiChatScreen> multiChatScreen_54;
};
static_assert(sizeof(MenuManager) == 0x58);
struct MultiChatScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiChatScreen) == 0x4);
struct Game {
    u8 unknown_0[0x5FC];
    s32 mission;
    u8 unknown_600[0xC];
    s32 field_60C;
    u8 unknown_610[0x12B8];
    s32 localSlot;
    Ref<Object_20> players[1];
    u8 unknown_18D0[0x1C];
    s32 localPlayer;
    u8 unknown_18F0[0x5F3];
    u8 field_1EE3;
    u8 field_1EE4;
    u8 field_1EE5;
    u8 unknown_1EE6[0xFE];
    s32 sessionMode;
    u8 unknown_1FE8[0x78];
    s32 field_2060;
    s32 field_2064;
    u8 unknown_2068[0x138];
    Ref<Object_18> scoring;
};
static_assert(sizeof(Game) == 0x21A4);
struct SessionMessage33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage33) == 0x4);
struct Object_8 {
    u8 unknown_0[0xC8];
    Ref<HudCounters> hudCounters_C8;
};
static_assert(sizeof(Object_8) == 0xCC);
struct Object_9 {
    u8 unknown_0[0xD50];
    Ref<Object_17> field_D50;
};
static_assert(sizeof(Object_9) == 0xD54);
struct SessionMessage09 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage09) == 0x4);
struct SessionMessage18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage18) == 0x4);
struct Object_12 {
    u8 unknown_0[0x18];
    u32 field_18;
    u8 unknown_1C[0x4];
    s32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_12) == 0x30);
struct Object_13 {
    u8 unknown_0[0x70];
    Ref<TacticalLibraryScreen> tacticalLibraryScreen_70;
};
static_assert(sizeof(Object_13) == 0x74);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct SessionTransport {
    u8 unknown_0[0x8];
    Object_15 field_8;
    u8 unknown_10[0x8C];
    s32 field_9C;
    u8 unknown_A0[0x24];
    u8 field_C4;
    u8 unknown_C5[0x3];
};
static_assert(sizeof(SessionTransport) == 0xC8);
struct Object_16 {
    Ref<Object_16> field_0;
    u8 unknown_4[0x4];
    Ref<Object_9> field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    u8 unknown_0[0x1A];
    u8 field_1A;
    u8 unknown_1B[0x1];
};
static_assert(sizeof(Object_17) == 0x1C);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct MultiGameLobby {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiGameLobby) == 0x4);
struct Object_20 {
    u8 unknown_0[0x28];
    s32 field_28;
    u8 unknown_2C[0x24];
    Ref<Object_9> field_50;
};
static_assert(sizeof(Object_20) == 0x54);
struct HudCounters {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudCounters) == 0x4);
struct TacticalLibraryScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TacticalLibraryScreen) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
#pragma pack(pop)
}
