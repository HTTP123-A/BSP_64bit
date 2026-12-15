// xscript887d90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript887d90e {
#pragma pack(push, 1)
struct MissionLuaCallQueue;
struct MissionLuaDeferredCall;
struct Object_2;
struct Length_error_std;
struct MissionLuaHost;
struct Object_6;
struct Object_8;
struct VfsFileBlockScope;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct MissionLua;
struct Object_18;
struct Object_19;
struct Object_20;
struct LuaMachine;

struct MissionLuaCallQueue {
    u8 unknown_0[0x4];
    Ref<Object_2> prev;
    s32 size;
};
static_assert(sizeof(MissionLuaCallQueue) == 0xC);
struct MissionLuaDeferredCall {
    s32 table;
    s32 field_4;
    s32 function;
    s32 field_C;
    s32 arguments;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(MissionLuaDeferredCall) == 0x1C);
struct Object_2 {
    Ref<Object_2> field_0;
    Ref<Object_2> field_4;
    MissionLuaDeferredCall field_8;
};
static_assert(sizeof(Object_2) == 0x24);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct MissionLuaHost {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine;
    Length_error_std deferredCalls;
};
static_assert(sizeof(MissionLuaHost) == 0x10);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_8 {
    Ref<MissionLua> missionLua_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct VfsFileBlockScope {
    s32 vptr;
    Ref<Object_15> savedDepth;
};
static_assert(sizeof(VfsFileBlockScope) == 0x8);
struct Object_10 {
    Ref<Object_16> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x1A18];
    s32 field_1A18;
    u8 unknown_1A1C[0x5C8];
    s32 field_1FE4;
};
static_assert(sizeof(Object_11) == 0x1FE8);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(Object_13) == 0x14);
struct Object_14 {
    u8 unknown_0[0x14];
    Ref<Object_15> field_14;
};
static_assert(sizeof(Object_14) == 0x18);
struct Object_15 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_15) == 0x1C);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct MissionLua {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLua) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_20>> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
#pragma pack(pop)
}
