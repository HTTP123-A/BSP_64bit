#pragma once
#include "../auto/auto_support.h"

namespace game::net_multi_session_browser_screen_join_session {
#pragma pack(push, 1)
struct MultiSessionBrowserScreen;
struct Object_3;
struct Object_2;
struct LuaObject;
struct SessionSearchResult;
struct Session;
struct Object_7;
struct NetworkClient;
struct Object_9;
struct MultiMenu;
struct MultiErrorScreen;
struct Object_13;

struct MultiSessionBrowserScreen {
    u8 unknown_0[0x24];
    s32 sessionPanel;
    u8 unknown_28[0x25C];
    float field_284;
    u8 unknown_288[0x4];
    s32 field_28C;
};
static_assert(sizeof(MultiSessionBrowserScreen) == 0x290);
struct Object_3 {
    Ref<Object_3> field_0;
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_2 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x7];
    Object_3 field_C;
    u8 unknown_10[0x10];
    u32 field_20;
};
static_assert(sizeof(Object_2) == 0x24);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct SessionSearchResult {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 key0c;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 hostAddress1c;
    u32 options[9];
    u8 unknown_40[0x2C];
};
static_assert(sizeof(SessionSearchResult) == 0x6C);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Object_7 {
    u8 unknown_0[0x1EF0];
    Session field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
    u8 unknown_1FE8[0x94];
    Ref<Object_9> field_207C;
};
static_assert(sizeof(Object_7) == 0x2080);
struct NetworkClient {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NetworkClient) == 0x4);
struct Object_9 {
    u8 unknown_0[0x9C];
    s32 field_9C;
    u8 unknown_A0[0x28];
    NetworkClient field_C8;
    u8 unknown_CC[0x8A0];
    s32 field_96C;
    s32 field_970;
    u32 field_974;
    u8 unknown_978[0x20];
    s32 field_998;
    s32 field_99C;
    s32 field_9A0;
    s32 field_9A4;
};
static_assert(sizeof(Object_9) == 0x9A8);
struct MultiMenu {
    u8 unknown_0[0x50];
    Ref<MultiErrorScreen> multiErrorScreen_50;
};
static_assert(sizeof(MultiMenu) == 0x54);
struct MultiErrorScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiErrorScreen) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
#pragma pack(pop)
}
