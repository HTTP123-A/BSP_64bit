// xnetwork6ebb90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork6ebb90e {
#pragma pack(push, 1)
struct WordArray;
struct SessionMessage;
struct Object_3;
struct Object_5;
struct CommandBuilding;
struct BitCursor;
struct Object_7;
struct Object_8;
struct Object_9;

struct WordArray {
    Ref<u16> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(WordArray) == 0xC);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    WordArray direction;
};
static_assert(sizeof(SessionMessage) == 0x28);
struct Object_3 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_3) == 0x178);
struct Object_5 {
    s32 field_0;
};
static_assert(sizeof(Object_5) == 0x4);
struct CommandBuilding {
    u8 unknown_0[0x1C];
    Object_5 field_1C;
    Object_5 field_20;
};
static_assert(sizeof(CommandBuilding) == 0x24);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_7 {
    Ref<Object_8> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_9) == 0x178);
#pragma pack(pop)
}
