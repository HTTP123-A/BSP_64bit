// xscript8c8390e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript8c8390e {
#pragma pack(push, 1)
struct LuaBinding;
struct MissionLuaResultSink;
struct LuaObject;
struct Object_3;
struct LuaStateOwner;
struct Game;
struct SizedStoragePool;
struct Object_9;
struct Object_10;
struct MissionLuaHost;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct MissionLuaResultSink {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLuaResultSink) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_3 {
    s32 field_0;
    Ref<char> field_4;
    MissionLuaResultSink field_8;
    u8 unknown_C[0x10];
    LuaObject field_1C;
};
static_assert(sizeof(Object_3) == 0x20);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Game {
    u8 unknown_0[0x18CC];
    Ref<Object_10> players[1];
    u8 unknown_18D0[0x1C];
    s32 localPlayer;
    u8 unknown_18F0[0x118];
    Ref<MissionLuaHost> scriptHost;
};
static_assert(sizeof(Game) == 0x1A0C);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_10) == 0x2C);
struct MissionLuaHost {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLuaHost) == 0x4);
#pragma pack(pop)
}
