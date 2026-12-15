// xshared8f7d00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared8f7d00e {
#pragma pack(push, 1)
struct Startup;
struct Object_4;
struct SceneTokenizer;
struct SizedStoragePool;
struct MemoryBacking;
struct MemoryStream;
struct Object_8;
struct CString;
struct LuaObjectVector;
struct LuaObjectHolder;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct PooledStringList;
struct WatchList;
struct BSP;
struct Object_29;

struct Startup {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Startup) == 0x4);
struct Object_4 {
    u8 field_0;
};
static_assert(sizeof(Object_4) == 0x1);
struct SceneTokenizer {
    u8 unknown_0[0x4];
    u8 reported;
    Object_4 field_5;
    Object_4 field_6;
    u8 unknown_7[0x803];
    u8 field_80A;
    u8 unknown_80B[0x1];
};
static_assert(sizeof(SceneTokenizer) == 0x80C);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct MemoryBacking {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MemoryBacking) == 0x4);
struct MemoryStream {
    u8 unknown_0[0x4];
    u32 retainedMemory;
    s32 imports;
};
static_assert(sizeof(MemoryStream) == 0xC);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct CString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CString) == 0x4);
struct LuaObjectVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObjectVector) == 0x4);
struct LuaObjectHolder {
    s32 field_0;
    LuaObjectVector field_4;
};
static_assert(sizeof(LuaObjectHolder) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    s32 field_0;
    float field_4;
    u32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    Ref<Object_14> field_0;
    Ref<Object_14> field_4;
    Ref<Object_14> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_14) == 0x18);
struct Object_15 {
    Ref<Object_12> field_0;
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    Ref<s32> field_14;
    s32 field_18;
};
static_assert(sizeof(Object_17) == 0x1C);
struct Object_18 {
    Ref<Object_18> field_0;
    Ref<Object_18> field_4;
    Ref<Object_18> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x9];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_18) == 0x20);
struct Object_19 {
    Ref<Object_19> field_0;
    Ref<Object_19> field_4;
    Ref<Object_19> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_19) == 0x18);
struct Object_20 {
    Ref<Object_16> field_0;
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    Ref<s32> field_14;
    s32 field_18;
};
static_assert(sizeof(Object_22) == 0x1C);
struct Object_23 {
    Ref<Object_23> field_0;
    Ref<Object_23> field_4;
    Ref<Object_23> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x9];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_23) == 0x20);
struct Object_24 {
    Ref<Object_24> field_0;
    Ref<Object_24> field_4;
    Ref<Object_24> field_8;
    u8 unknown_C[0x11];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_24) == 0x20);
struct Object_25 {
    Ref<Object_21> field_0;
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct PooledStringList {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(PooledStringList) == 0x8);
struct WatchList {
    s32 field_0;
    PooledStringList field_4;
};
static_assert(sizeof(WatchList) == 0xC);
struct BSP {
    s32 model;
};
static_assert(sizeof(BSP) == 0x4);
struct Object_29 {
    u8 unknown_0[0x374];
    s32 field_374;
};
static_assert(sizeof(Object_29) == 0x378);
#pragma pack(pop)
}
