#pragma once
#include "../auto/auto_containers.h"

namespace game::hc58eb0 {
#pragma pack(push, 1)
struct Contact { Vec3 onFirst, onSecond, normal; };
struct ContactList { s32 count; Contact items[8]; };
static_assert(sizeof(ContactList) == 0x124);
struct ShapeSource { u32 words[4]; s32 kind; };
struct Shape {
    u32 functions;
    s32 owner;
    s32 kind;                                                             // 5: a height field
    Vec3 lowest, highest;
    u32 source[4];
    Pose local;
    u8 unknown_64[0x1A0];
    s32 field_204, field_208, field_20C;
};
struct HeightField : Shape {
    Ref<void> heights;
    s32 width, depth;                                                     // number of points
    float cellX, cellZ;
    float scale, offset;
    s32 format;                                                           // 0: float, 1: u16
};
static_assert(sizeof(HeightField) == 0x230);
struct Triangle : Shape { Vec3 corners[3]; };
static_assert(sizeof(Triangle) == 0x234);
struct Workspace { u8 unknown_0[0x1F0]; u32 bufferA, bufferB; };
#pragma pack(pop)
}
