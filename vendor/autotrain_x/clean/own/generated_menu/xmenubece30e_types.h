// xmenubece30e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenubece30e {
#pragma pack(push, 1)
struct TextQueue;
struct Win32Platform;
struct Platform;
struct Object_4;
struct Object_5;
struct Object_6;
struct Vector4;
struct Object_8;
struct Object_10;
struct TextScanner;
struct Object_11;
struct Object_12;
struct Object_13;
struct ErrorContextList;

struct TextQueue {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(TextQueue) == 0x8);
struct Win32Platform {
    s32 field_0;
    u8 unknown_4[0x170];
    TextQueue field_174;
};
static_assert(sizeof(Win32Platform) == 0x17C);
struct Platform {
    u8 unknown_0[0x174];
    TextQueue field_174;
};
static_assert(sizeof(Platform) == 0x17C);
struct Object_4 {
    Ref<Object_5> field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_6>> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Vector4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Vector4) == 0x10);
struct Object_8 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_10 {
    u8 field_0;
};
static_assert(sizeof(Object_10) == 0x1);
struct TextScanner {
    u8 peekedIsQuoted;
    Object_10 peekedToken;
    u8 unknown_2[0x7FF];
    u8 tokenPeeked;
    u8 field_802;
    u8 field_803;
    u8 field_804;
    u8 field_805;
    u8 field_806;
    u8 unknown_807[0xD];
    s32 delimiters;
    s32 line;
    u8 unknown_81C[0x8];
    Ref<Object_12> file;
};
static_assert(sizeof(TextScanner) == 0x828);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct ErrorContextList {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(ErrorContextList) == 0x8);
#pragma pack(pop)
}
