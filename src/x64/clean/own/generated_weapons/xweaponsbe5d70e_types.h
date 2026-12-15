// xweaponsbe5d70e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweaponsbe5d70e {
#pragma pack(push, 1)
struct FileStorePayload;
struct Object_2;
struct Object_4;
struct Object_3;
struct Object_5;
struct Object_6;

struct FileStorePayload {
    u8 unknown_0[0x8];
    Ref<Object_2> field_8;
};
static_assert(sizeof(FileStorePayload) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_4 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_3 {
    u8 unknown_0[0x20];
    u8 items_20[6];
    u8 unknown_26[0x2];
};
static_assert(sizeof(Object_3) == 0x28);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_6) == 0x8);
#pragma pack(pop)
}
