#pragma once
#include "../auto/auto_support.h"

namespace game::h498790 {
#pragma pack(push, 1)
struct Object_8;

template <class T> struct List {
    u32 proxy;
    Ref<T> first;
    Ref<T> last;
    Ref<T> end;
};
static_assert(sizeof(List<s32>) == 0x10);
using NumberList = List<s32>;
struct Matrix {
    float row[4][4];
};
static_assert(sizeof(Matrix) == 0x40);
struct TrafficMember {
    u8 unknown_0[0x74];
    Matrix place;
};
static_assert(sizeof(TrafficMember) == 0xB4);
struct TrafficKind {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TrafficKind) == 0x4);
struct TrafficCellTree {
    u8 unknown_0[0x20];
    List<Ref<TrafficKind>> kinds;
    List<float> weights;        // how often each kind is taken
    float cellSize;
    float spread;        // how far from the middle of its cell a member may stand
    List<List<Ref<TrafficMember>>> rows;
    float originX;
    u8 unknown_5C[0x4];
    float originZ;
};
static_assert(sizeof(TrafficCellTree) == 0x64);
struct Object_8 {
    u8 unknown_0[0x19CC];
    s32 field_19CC;
};
static_assert(sizeof(Object_8) == 0x19D0);
#pragma pack(pop)
}
