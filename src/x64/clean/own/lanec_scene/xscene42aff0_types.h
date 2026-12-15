// xscene42aff0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene42aff0 {
#pragma pack(push, 1)
struct Transform;
struct Matrix;
struct LargeReconPlaneUnitInstance;

struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    u32 world;
};
static_assert(sizeof(Transform) == 0xF4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct LargeReconPlaneUnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LargeReconPlaneUnitInstance) == 0x4);
#pragma pack(pop)
}
