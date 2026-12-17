#pragma once
#include "../auto/auto_support.h"

namespace game::net_multi_chat_screen_add_message {
#pragma pack(push, 1)
struct Length_error_std;
struct MultiChatScreen;
struct LuaObject;
struct LuaStateOwner;
struct Object_5;
struct WarningManager;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Localization;

struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct MultiChatScreen {
    u8 unknown_0[0x68];
    Length_error_std field_68;
    u32 field_70;
    Length_error_std field_74;
    u32 field_7C;
    Length_error_std field_80;
    u32 field_88;
    u8 unknown_8C[0x1];
    u8 field_8D;
    u8 unknown_8E[0x2];
};
static_assert(sizeof(MultiChatScreen) == 0x90);
struct LuaObject {
    s32 words;
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    s32 tracked;
};
static_assert(sizeof(LuaObject) == 0x14);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_5 {
    u8 unknown_0[0x1A0C];
    LuaStateOwner field_1A0C;
    u8 unknown_1A10[0x5D4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_5) == 0x1FE8);
struct WarningManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WarningManager) == 0x4);
struct Object_8 {
    Ref<Object_10> field_0;
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_9>> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    String field_8;
    u8 unknown_10[0xC];
    s32 field_1C;
};
static_assert(sizeof(Object_10) == 0x20);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_11>> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Localization {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Localization) == 0x4);
#pragma pack(pop)
}
