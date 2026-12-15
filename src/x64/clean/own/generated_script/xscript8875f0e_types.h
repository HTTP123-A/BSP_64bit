// xscript8875f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript8875f0e {
#pragma pack(push, 1)
struct LuaVariantVector;
struct LuaScriptOverrideList;
struct MissionLuaHost;
struct Object_4;
struct Object_6;
struct MissionLua;
struct VfsFileBlockScope;
struct Object_9;
struct Object_10;
struct Object_11;
struct LuaMachine;
struct Object_13;
struct MissionLuaDeferredCall;
struct MissionLuaResultSink;

struct LuaVariantVector {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(LuaVariantVector) == 0xC);
struct LuaScriptOverrideList {
    s32 field_0;
    s32 field_4;
    LuaVariantVector field_8;
};
static_assert(sizeof(LuaScriptOverrideList) == 0x14);
struct MissionLuaHost {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine;
};
static_assert(sizeof(MissionLuaHost) == 0x8);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_6 {
    Ref<MissionLua> missionLua_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct MissionLua {
    u8 unknown_0[0x4];
    Ref<LuaMachine> tag;
    LuaVariantVector numVal;
};
static_assert(sizeof(MissionLua) == 0x14);
struct VfsFileBlockScope {
    s32 vptr;
    s32 savedDepth;
};
static_assert(sizeof(VfsFileBlockScope) == 0x8);
struct Object_9 {
    Ref<Object_13> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_10) == 0x18);
struct Object_11 {
    u8 unknown_0[0x1A18];
    s32 field_1A18;
    u8 unknown_1A1C[0x5C8];
    s32 field_1FE4;
};
static_assert(sizeof(Object_11) == 0x1FE8);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct MissionLuaDeferredCall {
    s32 table;
    s32 field_4;
    s32 function;
};
static_assert(sizeof(MissionLuaDeferredCall) == 0xC);
struct MissionLuaResultSink {
    s32 vtable;
    u8 unknown_4[0x4];
    LuaVariantVector variants;
};
static_assert(sizeof(MissionLuaResultSink) == 0x14);
#pragma pack(pop)
}
