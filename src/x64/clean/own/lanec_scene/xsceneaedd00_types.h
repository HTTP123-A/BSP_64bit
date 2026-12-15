// xsceneaedd00_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneaedd00 {
#pragma pack(push, 1)
struct TerrainBlock;
struct ParticleEmitter;
struct Object_3;

struct TerrainBlock {
    s32 field_0;
    u8 unknown_4[0x14];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(TerrainBlock) == 0x24);
struct ParticleEmitter {
    u8 unknown_0[0x29];
    u8 field_29;
    u8 unknown_2A[0x2];
};
static_assert(sizeof(ParticleEmitter) == 0x2C);
struct Object_3 {
    Ref<float> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
#pragma pack(pop)
}
