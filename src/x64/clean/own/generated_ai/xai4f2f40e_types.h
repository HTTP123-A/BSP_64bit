// xai4f2f40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai4f2f40e {
#pragma pack(push, 1)
struct Geometry;
struct Math;
struct Vector2f;
struct Object_4;
struct Object_5;
struct Object_6;
struct Circle2f;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Circle2D;
struct Segment2f;
struct Object_17;
struct Object_18;
struct Unit;

struct Geometry {
    float field_0;
    float field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct Math {
    float field_0;
    float field_4;
};
static_assert(sizeof(Math) == 0x8);
struct Vector2f {
    float field_0;
    float field_4;
};
static_assert(sizeof(Vector2f) == 0x8);
struct Object_4 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    float field_0;
    float field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Circle2f {
    float centre;
    float field_4;
    float radius;
};
static_assert(sizeof(Circle2f) == 0xC);
struct Object_8 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    float field_0;
    float field_4;
    u32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x48];
    s32 field_48;
    s32 field_4C;
};
static_assert(sizeof(Object_13) == 0x50);
struct Object_14 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Circle2D {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Circle2D) == 0xC);
struct Segment2f {
    float field_0;
    float field_4;
};
static_assert(sizeof(Segment2f) == 0x8);
struct Object_17 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x48];
    s32 field_48;
};
static_assert(sizeof(Object_18) == 0x4C);
struct Unit {
    u8 unknown_0[0x1AC];
    s32 controllingPlayer[1];
};
static_assert(sizeof(Unit) == 0x1B0);
#pragma pack(pop)
}
