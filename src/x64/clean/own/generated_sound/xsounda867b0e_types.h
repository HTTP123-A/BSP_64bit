// xsounda867b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda867b0e {
#pragma pack(push, 1)
struct SoundStreamControls;
struct SoundStream;
struct Object_4;
struct DialogTable;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct StringBuilder;
struct SoundStreamTable;
struct SizedStoragePool;
struct Object_15;
struct SoundSystem;
struct VFS;

struct SoundStreamControls {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SoundStreamControls) == 0xC);
struct SoundStream {
    s32 field_0;
    s32 field_4;
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 field_B;
    float field_C;
    u8 unknown_10[0x4];
    float field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    String field_24;
    String field_2C;
    s32 field_34;
    s32 field_38;
    Ref<DialogTable> dialogTable_3C;
    s32 field_40;
    s32 field_44;
    SoundStreamControls field_48;
};
static_assert(sizeof(SoundStream) == 0x54);
struct Object_4 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct DialogTable {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    u8 unknown_10[0xC];
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(DialogTable) == 0x20);
struct Object_6 {
    u8 unknown_0[0x44];
    s32 field_44;
};
static_assert(sizeof(Object_6) == 0x48);
struct Object_7 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct StringBuilder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StringBuilder) == 0x4);
struct SoundStreamTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundStreamTable) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_15 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct SoundSystem {
    u8 unknown_0[0x170];
    s32 field_170;
};
static_assert(sizeof(SoundSystem) == 0x174);
struct VFS {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VFS) == 0x4);
#pragma pack(pop)
}
