#pragma once
#include "../auto/auto_support.h"

namespace game::h5021e0 {
#pragma pack(push, 1)
struct TacticalLibraryScreen;
struct LuaObject;
struct Object_4;
struct SizedStoragePool;

struct TacticalLibraryScreen {
    u8 unknown_0[0x3F8];
    Ref<SizedStoragePool> sizedStoragePool_3F8;
    s32 field_3FC;
};
static_assert(sizeof(TacticalLibraryScreen) == 0x400);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_4 {
    u8 unknown_0[0x2060];
    u32 field_2060;
    u32 field_2064;
};
static_assert(sizeof(Object_4) == 0x2068);
struct SizedStoragePool {
    u8 unknown_0[0x46];
    u8 items_46[1];
    u8 unknown_47[0x1];
};
static_assert(sizeof(SizedStoragePool) == 0x48);
#pragma pack(pop)
}
