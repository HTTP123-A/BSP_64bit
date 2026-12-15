#pragma once
#include "../auto/auto_support.h"

namespace game::h9f89f0 {
#pragma pack(push, 1)
struct LuaState { u32 words[306]; };
struct LuaObject { u32 words[5]; };
static_assert(sizeof(LuaState) == 0x4C8);
struct ClassList { u32 unknown_0, first, last, end; };                    // numbers of unit classes
struct SquadronFreeAttackTargets {
    u8 unknown_0[0x4];
    ClassList depthCharge, diveBomb, levelBomb, torpedoBomb, fighterGun, nonFighterGun, kamikaze, strike;
};
static_assert(sizeof(SquadronFreeAttackTargets) == 0x84);
struct Scratch {                                                          // in the order of the exe's stack
    char number[4];
    String script;
    LuaObject found;
    u32 self;
    LuaObject entry, list, all;
    char name[64];
    LuaObject globals;
    LuaState lua;
};
#pragma pack(pop)
}
