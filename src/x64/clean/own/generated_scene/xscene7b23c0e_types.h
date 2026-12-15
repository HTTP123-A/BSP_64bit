// xscene7b23c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene7b23c0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_4;
struct Point3PtrArray;
struct Object_5;
struct PathComponent;
struct MSVC;
struct OwnedPointsPathSource;
struct Object_9;
struct Object_10;
struct Object_11;
struct Path;
struct Object_13;
struct Object_14;
struct LuaReader;
struct Object_15;
struct Object_18;
struct Object_17;
struct ScenePropertyBag;
struct ScenePathEntity;
struct SEntity;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Object_2 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Point3PtrArray {
    u8 unknown_0[0x4];
    Object_4 field_4;
};
static_assert(sizeof(Point3PtrArray) == 0xC);
struct Object_5 {
    Ref<Vec3> field_0;
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct PathComponent {
    s32 vtable00;
    u8 unknown_4[0x4];
    s32 entity14;
    s32 knotsDirty18;
    s32 cachedLength1c;
    s32 extra20;
    u8 field_18;
    u8 unknown_19[0x3];
    float field_1C;
    s32 field_20;
};
static_assert(sizeof(PathComponent) == 0x24);
struct MSVC {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MSVC) == 0x4);
struct OwnedPointsPathSource {
    s32 vtable00;
    s32 field_4;
    MSVC field_8;
    Ref<Object_9> field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(OwnedPointsPathSource) == 0x18);
struct Object_9 {
    u8 items_0[4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Path {
    u8 unknown_0[0x14];
    Ref<SEntity> sEntity_14;
    u8 place;
    u8 unknown_19[0x7];
    float next;
};
static_assert(sizeof(Path) == 0x24);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    float field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_14) == 0x14);
struct LuaReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReader) == 0x4);
struct Object_15 {
    float field_0;
    float field_4;
    float field_8;
    LuaReader field_C;
    u8 unknown_10[0x10];
    u32 field_20;
};
static_assert(sizeof(Object_15) == 0x24);
struct Object_18 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    Object_18 field_C;
};
static_assert(sizeof(Object_17) == 0x18);
struct ScenePropertyBag {
    u8 unknown_0[0x114];
    s32 field_114;
    s32 field_118;
};
static_assert(sizeof(ScenePropertyBag) == 0x11C);
struct ScenePathEntity {
    u8 unknown_0[0x54];
    float field_54;
    u8 unknown_58[0x68];
    Ref<Object_13> field_C0;
    u8 unknown_C4[0x120];
    Path field_1E4;
};
static_assert(sizeof(ScenePathEntity) == 0x208);
struct SEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SEntity) == 0x4);
#pragma pack(pop)
}
