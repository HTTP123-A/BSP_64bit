// xscript791c90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript791c90e {
#pragma pack(push, 1)
struct PodPointerArray;
struct Object_2;
struct TargetObserver;
struct KeyframeEventKilled;
struct KeyframeEventSunk;
struct LuaObject;
struct SizedStoragePool;

struct PodPointerArray {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(PodPointerArray) == 0xC);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct TargetObserver {
    s32 vtable;
};
static_assert(sizeof(TargetObserver) == 0x4);
struct KeyframeEventKilled {
    s32 field_0;
    String field_4;
    u8 field_C;
    u8 unknown_D[0x3];
    TargetObserver field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    s32 field_24;
};
static_assert(sizeof(KeyframeEventKilled) == 0x28);
struct KeyframeEventSunk {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    s32 field_24;
    float field_28;
};
static_assert(sizeof(KeyframeEventSunk) == 0x2C);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
#pragma pack(pop)
}
