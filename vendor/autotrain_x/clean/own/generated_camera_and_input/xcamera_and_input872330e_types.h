// xcamera_and_input872330e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input872330e {
#pragma pack(push, 1)
struct GamepadForce;
struct Object_2;
struct HackInputPress;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct HackInput;
struct SingletonLifetime;
struct Object_12;
struct Object_13;
struct InputSubscription;
struct ArchiveWriter;
struct Object_16;
struct ArchiveReader;

struct GamepadForce {
    s32 field_0;
    u8 unknown_4[0x8];
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(GamepadForce) == 0x28);
struct Object_2 {
    float field_0;
    float field_4;
    String field_8;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_2) == 0x14);
struct HackInputPress {
    float duration00;
    float field_4;
    String field_8;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(HackInputPress) == 0x14);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    Ref<String> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    float field_0;
    float field_4;
    String field_8;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    u32 field_18;
    u8 unknown_1C[0x4];
    String field_20;
};
static_assert(sizeof(Object_7) == 0x28);
struct Object_8 {
    Ref<Object_8> field_0;
    Ref<Object_8> field_4;
    Ref<Object_8> field_8;
    s32 field_C;
    u8 items_10[17];
    u8 unknown_21[0x4];
    u8 field_25;
    u8 unknown_26[0x2];
};
static_assert(sizeof(Object_8) == 0x28);
struct Object_9 {
    Ref<Object_5> field_0;
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct HackInput {
    u8 unknown_0[0x5BC];
    Object_5 field_5BC;
};
static_assert(sizeof(HackInput) == 0x5C4);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_12> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_12 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_12) == 0x1C);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct InputSubscription {
    u8 unknown_0[0x4];
    u32 values;
    s32 field_8;
    u32 inputId;
};
static_assert(sizeof(InputSubscription) == 0x10);
struct ArchiveWriter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveWriter) == 0x4);
struct Object_16 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct ArchiveReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveReader) == 0x4);
#pragma pack(pop)
}
