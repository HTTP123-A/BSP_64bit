// xrenderb5b650_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb5b650 {
#pragma pack(push, 1)
struct ShaderStateList;
struct PointerArrayMinSix;
struct MshdLayer;
struct Object_5;
struct ShaderConstantRows;
struct ShaderConstant;

struct ShaderStateList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShaderStateList) == 0x4);
struct PointerArrayMinSix {
    Ref<Ref<Object_5>> field_0;
};
static_assert(sizeof(PointerArrayMinSix) == 0x4);
struct MshdLayer {
    s32 field_0;
    String name;
    ShaderStateList hasRenderStates;
    u8 unknown_10[0x14];
    PointerArrayMinSix samplerCount;
    u32 field_28;
    u8 unknown_2C[0x4];
    String vsTarget;
    String vsBody;
    String psTarget;
    String psBody;
    u8 unknown_50[0x14];
    Ref<ShaderConstantRows> vsConstants;
    Ref<ShaderConstantRows> psConstants;
    u8 unknown_6C[0x4];
    String vertexFormat;
};
static_assert(sizeof(MshdLayer) == 0x78);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct ShaderConstantRows {
    s32 field_0;
};
static_assert(sizeof(ShaderConstantRows) == 0x4);
struct ShaderConstant {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(ShaderConstant) == 0xC);
#pragma pack(pop)
}
