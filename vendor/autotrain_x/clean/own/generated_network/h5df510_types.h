#pragma once
#include "../auto/auto_support.h"

namespace game::h5df510 {
#pragma pack(push, 1)
struct PooledStringList;
struct LuaObject {
    u8 unknown_0[0x14];
};
static_assert(sizeof(LuaObject) == 0x14);
struct NameNode {
    Ref<NameNode> next, previous;
    String name;
};
struct PooledStringList {
    u8 unknown_0[0x4];
    Ref<NameNode> head;
    s32 count;
};
static_assert(sizeof(PooledStringList) == 0xC);
struct ClassNumbers {                                                     // std::vector of numbers as text
    u8 unknown_0[0x4];
    Ref<String> begin, end, storageEnd;
};
struct MissionSide {
    ClassNumbers modes[8];                                                // the first four for one mode of play each
    u8 unknown_80[0xD4];
};
static_assert(sizeof(MissionSide) == 0x154);
struct Mission {
    u8 unknown_0[0x18C];
    MissionSide sides[2];
};
static_assert(sizeof(Mission) == 0x434);
struct MissionList {
    u8 unknown_0[0x28];
    Ref<Mission> begin, end;
};
struct Missions {
    u8 unknown_0[0x5C];
    Ref<MissionList> missions;
};
struct Game {
    u8 unknown_0[0x1A0C];
    u8 luaOwner;
};
#pragma pack(pop)
}
