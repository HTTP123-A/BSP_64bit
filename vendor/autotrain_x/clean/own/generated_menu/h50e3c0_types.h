#pragma once
#include "../auto/auto_support.h"

namespace game::h50e3c0 {
#pragma pack(push, 1)
struct Object_2;
struct TacticalLibraryScreen;
struct LuaObject;
struct StringVector;
struct SizedStoragePool;
struct LuaStateOwner;
struct Game;
struct Object_8;
struct Object_9;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct TacticalLibraryScreen {
    u8 unknown_0[0x46C];
    Object_2 unlockGroups;
    s32 field_474;
};
static_assert(sizeof(TacticalLibraryScreen) == 0x478);
struct LuaObject {
    u8 unknown_0[0x14];
};
static_assert(sizeof(LuaObject) == 0x14);
struct StringVector {
    u8 unknown_0[0x4];
    Ref<String> field_4;
    Ref<String> field_8;
    s32 field_C;
    String field_10;
    String field_18;
    Ref<TacticalLibraryScreen> tacticalLibraryScreen_20;
    String field_24;
    String field_2C;
    u32 field_34;
    Ref<s32> field_38;
    s32 field_3C;
    s32 field_40;
    u32 field_44;
    Ref<SizedStoragePool> sizedStoragePool_48;
    Ref<SizedStoragePool> sizedStoragePool_4C;
    s32 field_50;
    u32 field_54;
    Ref<s32> field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    u8 unknown_68[0x4];
    s32 field_6C;
    u8 field_70;
    u8 field_71;
    u8 unknown_72[0x2];
    String field_74;
    u32 field_7C;
    s32 field_80;
    Ref<Object_8> field_84;
    s32 field_88;
    s32 field_8C;
    Ref<Object_2> field_90;
    LuaObject field_94;
    LuaObject field_A8;
    u32 field_BC;
    s32 field_C0;
    s32 field_C4;
    s32 field_C8;
    LuaObject field_CC;
    u32 field_E0;
    u8 unknown_E4[0x4];
    LuaObject field_E8;
    LuaObject field_FC;
};
static_assert(sizeof(StringVector) == 0x110);
struct SizedStoragePool {
    String config;
    u32 field_8;
};
static_assert(sizeof(SizedStoragePool) == 0xC);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Game {
    u8 unknown_0[0x1A0C];
    LuaStateOwner lua;
};
static_assert(sizeof(Game) == 0x1A10);
struct Object_8 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
#pragma pack(pop)
}
