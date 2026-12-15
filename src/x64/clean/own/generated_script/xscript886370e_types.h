// xscript886370e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript886370e {
#pragma pack(push, 1)
struct MissionLua;
struct Object_3;
struct PooledStringList;
struct Object_5;
struct SizedStoragePool;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Vfs;

struct MissionLua {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLua) == 0x4);
struct Object_3 {
    Ref<Object_5> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct PooledStringList {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x4];
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(PooledStringList) == 0x18);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<String> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    float field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<String> field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Vfs {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vfs) == 0x4);
#pragma pack(pop)
}
