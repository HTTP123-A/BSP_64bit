// xscene8ef030e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene8ef030e {
#pragma pack(push, 1)
struct ScenePropertyReader;
struct SceneTokenizer;
struct ScenePropertyRecord;
struct SceneFloatProperty;
struct SceneProperty;
struct Object_7;

struct ScenePropertyReader {
    s32 field_0;
};
static_assert(sizeof(ScenePropertyReader) == 0x4);
struct SceneTokenizer {
    s32 base;
};
static_assert(sizeof(SceneTokenizer) == 0x4);
struct ScenePropertyRecord {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    u8 unknown_10[0x8];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    u8 unknown_28[0x4];
    u8 field_2C;
    u8 unknown_2D[0x3];
    s32 field_30;
    s32 field_34;
};
static_assert(sizeof(ScenePropertyRecord) == 0x38);
struct SceneFloatProperty {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    float field_C;
    u8 unknown_10[0x8];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    u8 unknown_28[0x4];
    u8 field_2C;
    u8 unknown_2D[0x3];
    s32 field_30;
    s32 field_34;
};
static_assert(sizeof(SceneFloatProperty) == 0x38);
struct SceneProperty {
    s32 field_0;
    s32 type;
    s32 field_8;
    s32 field_C;
    s32 text;
    s32 field_14;
    s32 bytes;
    s32 enumDeclaration;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    u8 field_2C;
    u8 unknown_2D[0x3];
    s32 field_30;
    s32 field_34;
};
static_assert(sizeof(SceneProperty) == 0x38);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
#pragma pack(pop)
}
