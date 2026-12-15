// xnetwork5df400e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork5df400e {
#pragma pack(push, 1)
struct Object_2;
struct LobbyMapEntry;
struct Object_3;
struct Object_4;
struct Bad_alloc_std;
struct Object_7;
struct MultiGameLobby;
struct LuaObject;
struct LuaStateOwner;
struct SizedStoragePool;
struct MultiLobbyOptionRegistry;
struct Object_12;
struct MultiGameLobbyScreen;
struct GuiManager;
struct Object_16;
struct Object_17;
struct GuiListbox;
struct GuiText;
struct MenuRecords;

struct Object_2 {
    u8 field_0;
};
static_assert(sizeof(Object_2) == 0x1);
struct LobbyMapEntry {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0xC];
    u32 field_14;
    u8 unknown_18[0xC];
    Object_2 field_24;
    u8 unknown_25[0x3];
    Ref<Object_3> field_28;
};
static_assert(sizeof(LobbyMapEntry) == 0x2C);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<LobbyMapEntry> lobbyMapEntry_4;
    Ref<LobbyMapEntry> lobbyMapEntry_8;
    Ref<LobbyMapEntry> lobbyMapEntry_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<LobbyMapEntry> lobbyMapEntry_4;
    Ref<LobbyMapEntry> lobbyMapEntry_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct MultiGameLobby {
    u8 unknown_0[0x2E0];
    Object_7 field_2E0;
};
static_assert(sizeof(MultiGameLobby) == 0x2EC);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct MultiLobbyOptionRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiLobbyOptionRegistry) == 0x4);
struct Object_12 {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0xC];
    MultiLobbyOptionRegistry field_14;
};
static_assert(sizeof(Object_12) == 0x18);
struct MultiGameLobbyScreen {
    u8 unknown_0[0x14];
    s32 field_14;
    s32 field_18;
    u8 unknown_1C[0x70];
    Ref<GuiListbox> guiListbox_8C;
    u8 unknown_90[0x124];
    Ref<MultiLobbyOptionRegistry> multiLobbyOptionRegistry_1B4[1];
    u8 unknown_1B8[0x68];
    Ref<GuiListbox> guiListbox_220;
    Ref<GuiText> guiText_224;
    u8 unknown_228[0x44];
    Ref<GuiListbox> guiListbox_26C;
    u8 unknown_270[0x4];
    s32 field_274;
    u8 unknown_278[0x48];
    s32 field_2C0;
    s32 field_2C4;
    s32 field_2C8;
    s32 field_2CC;
    u8 unknown_2D0[0xC];
    u8 field_2DC;
    u8 unknown_2DD[0x13];
    s32 field_2F0;
    s32 field_2F4;
    s32 field_2F8;
    s32 field_2FC;
};
static_assert(sizeof(MultiGameLobbyScreen) == 0x300);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_16 {
    u8 unknown_0[0x5C];
    s32 field_5C;
};
static_assert(sizeof(Object_16) == 0x60);
struct Object_17 {
    u8 unknown_0[0x424];
    u8 field_424;
    u8 unknown_425[0x3];
    u32 field_428;
};
static_assert(sizeof(Object_17) == 0x42C);
struct GuiListbox {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x2];
};
static_assert(sizeof(GuiListbox) == 0x88);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
struct MenuRecords {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuRecords) == 0x4);
#pragma pack(pop)
}
