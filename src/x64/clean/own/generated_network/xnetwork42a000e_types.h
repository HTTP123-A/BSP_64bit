// xnetwork42a000e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork42a000e {
#pragma pack(push, 1)
struct CharacterString;
struct Logic_error_std;
struct SessionMessageRoot;
struct Object_5;
struct SessionMessage;
struct BitCursor;
struct SessionMessageE1;
struct LuaObject;
struct StringBuilder;
struct SizedStoragePool;

struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct SessionMessageRoot {
    s32 slots;
};
static_assert(sizeof(SessionMessageRoot) == 0x4);
struct Object_5 {
    u8 field_0;
};
static_assert(sizeof(Object_5) == 0x1);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x8];
    Object_5 kind;
    u8 unknown_11[0x3];
};
static_assert(sizeof(SessionMessage) == 0x14);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessageE1 {
    s32 word04;
    s32 field_4;
    u8 unknown_8[0x8];
    Object_5 field_10;
    u8 unknown_11[0x7];
    String field_18;
    Object_5 field_20;
    u8 unknown_21[0x3];
    String field_24;
};
static_assert(sizeof(SessionMessageE1) == 0x2C);
struct LuaObject {
    s32 words;
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    s32 tracked;
    s32 owned;
};
static_assert(sizeof(LuaObject) == 0x18);
struct StringBuilder {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(StringBuilder) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
#pragma pack(pop)
}
