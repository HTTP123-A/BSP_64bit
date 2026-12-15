// xscene7ac9d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene7ac9d0e {
#pragma pack(push, 1)
struct Entity;
struct PathPoints;
struct Vector4f;
struct Object_3;
struct Matrix;
struct EntityPose;
struct Object_7;
struct NetPath;
struct SessionMessage;
struct BitCursor;

struct Entity {
    u8 unknown_0[0x170];
    u32 field_170;
    u8 unknown_174[0x70];
    u32 field_1E4;
    u8 unknown_1E8[0x128];
    u32 field_310;
};
static_assert(sizeof(Entity) == 0x314);
struct PathPoints {
    u8 unknown_0[0x14];
    Ref<EntityPose> entityPose_14;
};
static_assert(sizeof(PathPoints) == 0x18);
struct Vector4f {
    float field_0;
};
static_assert(sizeof(Vector4f) == 0x4);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    Vector4f field_1C;
    float field_20;
    float field_24;
    float field_28;
    u32 field_2C;
};
static_assert(sizeof(Object_3) == 0x30);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct EntityPose {
    u8 unknown_0[0xCC];
    u32 world;
    u8 unknown_D0[0x3C];
    u8 clearedOnRefresh;
    u8 unknown_10D[0x3];
    Matrix field_110;
};
static_assert(sizeof(EntityPose) == 0x114);
struct Object_7 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct NetPath {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NetPath) == 0x4);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    float entries;
    float field_24;
    float field_28;
    float position;
};
static_assert(sizeof(SessionMessage) == 0x30);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
#pragma pack(pop)
}
