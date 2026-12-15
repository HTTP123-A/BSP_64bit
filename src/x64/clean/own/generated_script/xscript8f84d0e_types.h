// xscript8f84d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript8f84d0e {
#pragma pack(push, 1)
struct Matrix;
struct SpawnRefFrame;

struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct SpawnRefFrame {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    Matrix field_18;
};
static_assert(sizeof(SpawnRefFrame) == 0x1C);
#pragma pack(pop)
}
