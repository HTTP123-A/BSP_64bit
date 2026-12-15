#pragma once
#include "../auto/auto_support.h"

namespace game::h90ea00 {
#pragma pack(push, 1)
struct MissionScoreRecord;
struct Object_2;
struct LuaObjectVector;
struct LuaObject;
struct LuaObjectHolder;

struct MissionScoreRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionScoreRecord) == 0x4);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct LuaObjectVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObjectVector) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaObjectHolder {
    s32 field_0;
    LuaObjectVector field_4;
    u8 unknown_8[0xC];
    LuaObject field_14;
};
static_assert(sizeof(LuaObjectHolder) == 0x18);
#pragma pack(pop)
}
