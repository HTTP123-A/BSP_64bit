// xscene7b0ba0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene7b0ba0e {
#pragma pack(push, 1)
struct Point3PtrArray;
struct PathOwner;
struct Object_3;
struct EntityPathSource;
struct Object_6;
struct ScenePath;
struct Object_7;
struct Object_8;
struct OwnedPointsPathSource;
struct Vector2f;
struct Object_11;
struct PathCursor;
struct Object_13;
struct Object_14;
struct Object_15;

struct Point3PtrArray {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Point3PtrArray) == 0x4);
struct PathOwner {
    u8 unknown_0[0x310];
    Point3PtrArray field_310;
};
static_assert(sizeof(PathOwner) == 0x314);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct EntityPathSource {
    u8 unknown_0[0x8];
    Ref<ScenePath> scenePath_8;
};
static_assert(sizeof(EntityPathSource) == 0xC);
struct Object_6 {
    Ref<Object_7> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct ScenePath {
    u8 unknown_0[0x4];
    Object_6 pointers;
    u8 unknown_10[0x4];
    s32 field_14;
};
static_assert(sizeof(ScenePath) == 0x18);
struct Object_7 {
    u8 items_0[4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct OwnedPointsPathSource {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OwnedPointsPathSource) == 0x4);
struct Vector2f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Vector2f) == 0x18);
struct Object_11 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct PathCursor {
    u8 unknown_0[0x4];
    Ref<Object_14> index08;
    u8 unknown_8[0x4];
    s32 forward10;
};
static_assert(sizeof(PathCursor) == 0x10);
struct Object_13 {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    float field_0;
    float field_4;
    float field_8;
    u32 field_C;
};
static_assert(sizeof(Object_15) == 0x10);
#pragma pack(pop)
}
