// xrenderb34080_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb34080 {
#pragma pack(push, 1)
struct ShaderInterpolatorWordArray;
struct ShaderBinaryCacheRecord;

struct ShaderInterpolatorWordArray {
    Ref<u16> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ShaderInterpolatorWordArray) == 0xC);
struct ShaderBinaryCacheRecord {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ShaderBinaryCacheRecord) == 0xC);
#pragma pack(pop)
}
