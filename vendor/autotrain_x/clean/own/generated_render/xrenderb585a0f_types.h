// xrenderb585a0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb585a0f {
#pragma pack(push, 1)
struct ShaderStateDefinitions;
struct SizedStoragePool;

struct ShaderStateDefinitions {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x4];
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(ShaderStateDefinitions) == 0x1C);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
#pragma pack(pop)
}
