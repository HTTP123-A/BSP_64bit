// xscript8ab850e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript8ab850e {
#pragma pack(push, 1)
struct LuaBinding;
struct LuaObject;
struct LuaStateOwner;
struct RepairTask;
struct Session;
struct LuaTable;
struct Game;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaObject {
    s32 words;
    s32 kind;
    u8 unknown_8[0x10];
    u16 accuracy50percentRange;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 accuracy60percentRange;
    u8 unknown_1D[0x3];
    Ref<Session> accuracy70percentRange;
    Ref<Session> accuracy80percentRange;
};
static_assert(sizeof(LuaObject) == 0x28);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct RepairTask {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RepairTask) == 0x4);
struct Session {
    u8 unknown_0[0xA20];
    RepairTask field_A20;
};
static_assert(sizeof(Session) == 0xA24);
struct LuaTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaTable) == 0x4);
struct Game {
    u8 unknown_0[0x1FE4];
    s32 sessionMode;
};
static_assert(sizeof(Game) == 0x1FE8);
#pragma pack(pop)
}
