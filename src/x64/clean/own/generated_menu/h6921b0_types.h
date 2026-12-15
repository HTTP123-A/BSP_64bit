#pragma once
#include "../auto/auto_support.h"

namespace game::h6921b0 {
#pragma pack(push, 1)
struct Object_3;
struct Object_4;
struct AwardTracker;
struct LuaObject;
struct HintArguments;
struct LuaState;
struct Object_7;
struct Object_8;

struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct AwardTracker {
    u8 unknown_0[0x4];
    u8 blocks;
    u8 unknown_5[0x13];
    s32 lastClass;
    String field_1C;
    float field_24;
    u8 unknown_28[0x8];
    Object_3 field_30;
    u8 unknown_3C[0x24];
    String activeHint;
    u8 unknown_68[0x14];
    Object_4 field_7C;
};
static_assert(sizeof(AwardTracker) == 0x88);
struct LuaObject {
    u8 unknown_0[0x14];
};
static_assert(sizeof(LuaObject) == 0x14);
struct HintArguments {
    LuaObject table;
    s32 onlyOther;
};
static_assert(sizeof(HintArguments) == 0x18);
struct LuaState {
    u8 unknown_0[0x4C8];
};
static_assert(sizeof(LuaState) == 0x4C8);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
    Ref<Object_7> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    Ref<Object_8> field_0;
    Ref<Object_8> field_4;
    Ref<Object_8> field_8;
};
static_assert(sizeof(Object_8) == 0xC);
#pragma pack(pop)
}
