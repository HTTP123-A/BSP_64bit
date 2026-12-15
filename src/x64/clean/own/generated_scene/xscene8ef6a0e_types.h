// xscene8ef6a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene8ef6a0e {
#pragma pack(push, 1)
struct HexDigit;
struct SceneProperty;
struct ByteBuffer;
struct ScenePropertyRecord;
struct Object_5;
struct Object_6;
struct ScenePropertyDecl;
struct Object_8;
struct Object_10;

struct HexDigit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HexDigit) == 0x4);
struct SceneProperty {
    s32 field_0;
    s32 type;
    s32 field_8;
    Ref<Object_10> field_C;
    u8 unknown_10[0x8];
    s32 bytes;
    Ref<Object_10> enumDeclaration;
    s32 field_20;
    u32 field_24;
    s32 field_28;
};
static_assert(sizeof(SceneProperty) == 0x2C);
struct ByteBuffer {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(ByteBuffer) == 0x8);
struct ScenePropertyRecord {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    Ref<Object_5> field_C;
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
struct Object_5 {
    u8 unknown_0[0x110];
    Ref<ScenePropertyRecord> scenePropertyRecord_110;
};
static_assert(sizeof(Object_5) == 0x114);
struct Object_6 {
    s32 items_0[1];
};
static_assert(sizeof(Object_6) == 0x4);
struct ScenePropertyDecl {
    u8 unknown_0[0x118];
    s32 field_118;
};
static_assert(sizeof(ScenePropertyDecl) == 0x11C);
struct Object_8 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_10 {
    u8 unknown_0[0x8F06F4];
    u8 field_8F06F4;
    u8 unknown_8F06F5[0x3];
};
static_assert(sizeof(Object_10) == 0x8F06F8);
#pragma pack(pop)
}
