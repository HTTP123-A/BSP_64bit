// xshared4e6590e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared4e6590e {
#pragma pack(push, 1)
struct UnitPartCollisionShape;
struct NavPoint;
struct GameEntity;
struct CameraPath;
struct MovieCamPos;
struct SimpleArray;
struct OwnedBuffer;
struct Object_8;
struct Landscape;

struct UnitPartCollisionShape {
    s32 vtable;
    u8 unknown_4[0xF8];
    s32 field_FC;
};
static_assert(sizeof(UnitPartCollisionShape) == 0x100);
struct NavPoint {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NavPoint) == 0x4);
struct GameEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameEntity) == 0x4);
struct CameraPath {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CameraPath) == 0x4);
struct MovieCamPos {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovieCamPos) == 0x4);
struct SimpleArray {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(SimpleArray) == 0x10);
struct OwnedBuffer {
    s32 field_0;
};
static_assert(sizeof(OwnedBuffer) == 0x4);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Landscape {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Landscape) == 0x4);
#pragma pack(pop)
}
