// xshared7aba30_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared7aba30 {
#pragma pack(push, 1)
struct MParatrooper;
struct BombProjectile;
struct Object_3;
struct SessionMessage;
struct BitCursor;
struct PathComponent;
struct Object_7;
struct Point3PtrArray;
struct PathEntity;
struct EntityPathSource;
struct OwnedPointsPathSource;
struct NetPath;
struct Object_13;

struct MParatrooper {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MParatrooper) == 0x4);
struct BombProjectile {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BombProjectile) == 0x4);
struct Object_3 {
    u8 unknown_0[0x8];
    Ref<s32> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct SessionMessage {
    u8 unknown_0[0x1C];
    u8 direction;
    u8 unknown_1D[0x3];
    s32 entries;
    u32 field_24;
    u8 unknown_28[0xEC];
    u32 field_114;
    s32 field_118;
};
static_assert(sizeof(SessionMessage) == 0x11C);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct PathComponent {
    s32 vtable00;
};
static_assert(sizeof(PathComponent) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Point3PtrArray {
    s32 field_0;
};
static_assert(sizeof(Point3PtrArray) == 0x4);
struct PathEntity {
    u8 unknown_0[0x1E4];
    Point3PtrArray field_1E4;
};
static_assert(sizeof(PathEntity) == 0x1E8);
struct EntityPathSource {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(EntityPathSource) == 0xC);
struct OwnedPointsPathSource {
    u8 unknown_0[0xC];
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(OwnedPointsPathSource) == 0x14);
struct NetPath {
    u8 unknown_0[0x14];
    Ref<Object_13> field_14;
};
static_assert(sizeof(NetPath) == 0x18);
struct Object_13 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_13) == 0x178);
#pragma pack(pop)
}
