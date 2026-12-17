#pragma once
#include "../auto/auto_support.h"

namespace game::menu_mission_tree_screen_load_tables {
#pragma pack(push, 1)
struct MissionTreeScreen;
struct Records;
struct LuaObject;
struct LuaObjects;
struct LuaReader;
struct LuaStateOwner;
struct MissionGroup;
struct MissionRecord;
struct MissionPlace;

struct MissionGroup {
    u32 field_0[6];
    u32 unknown_18[4];
    u32 field_28[3];
};
static_assert(sizeof(MissionGroup) == 0x34);
struct MissionRecord {
    u8 unknown_0[0x434];
};
static_assert(sizeof(MissionRecord) == 0x434);
struct Records {
    u8 unknown_0[0x8];
    u32 last;
    u8 unknown_C[0x4];
};
static_assert(sizeof(Records) == 0x10);
struct MissionTreeScreen {
    u8 unknown_0[0xC];
    s32 selectedMission;
    s32 kind;
    Records groups;
    Records multiMissions;
};
static_assert(sizeof(MissionTreeScreen) == 0x34);
struct LuaObject {
    u32 words[5];
};
static_assert(sizeof(LuaObject) == 0x14);
struct LuaObjects {
    u32 unknown_0;
    Ref<LuaObject> first;
    Ref<LuaObject> last;
    Ref<LuaObject> end;
};
static_assert(sizeof(LuaObjects) == 0x10);
struct LuaReader {
    u32 table;
    LuaObjects objects;
};
static_assert(sizeof(LuaReader) == 0x14);
struct LuaStateOwner {
    u8 unknown_0[0x4C8];
};
static_assert(sizeof(LuaStateOwner) == 0x4C8);
struct MissionPlace {
    s32 mission;
    s32 kind;
};
static_assert(sizeof(MissionPlace) == 0x8);
#pragma pack(pop)
}
