// xsounda77730e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda77730e {
#pragma pack(push, 1)
struct Object_2;
struct StreamedDialogManager;
struct Object_3;
struct Object_4;
struct Object_5;
struct SoundStream;
struct LogicalDialogConfiguration;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;

struct Object_2 {
    Ref<Object_5> field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct StreamedDialogManager {
    u8 unknown_0[0x4];
    Ref<Ref<Object_12>> field_4;
    Object_2 field_8;
    u8 unknown_10[0x1F8];
    s32 field_208;
    u8 unknown_20C[0x9];
    u8 field_215;
    u8 unknown_216[0xA];
    float field_220;
    float field_224;
    float field_228;
};
static_assert(sizeof(StreamedDialogManager) == 0x22C);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    u8 unknown_8[0x44];
    u8 field_4C;
    u8 unknown_4D[0x3];
};
static_assert(sizeof(Object_3) == 0x50);
struct Object_4 {
    u8 unknown_0[0x20];
    s32 field_20;
};
static_assert(sizeof(Object_4) == 0x24);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<SoundStream> field_4;
    u8 unknown_8[0x18];
    Ref<Object_10> field_20;
    u8 unknown_24[0x4];
    Ref<Object_11> field_28;
    u8 unknown_2C[0x20];
    u8 field_4C;
    u8 field_4D;
    u8 unknown_4E[0x2];
};
static_assert(sizeof(Object_5) == 0x50);
struct SoundStream {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(SoundStream) == 0x8);
struct LogicalDialogConfiguration {
    u8 unknown_0[0x10];
    Ref<Object_8> field_10;
    u8 unknown_14[0x4];
    Ref<Object_9> field_18;
};
static_assert(sizeof(LogicalDialogConfiguration) == 0x1C);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
#pragma pack(pop)
}
