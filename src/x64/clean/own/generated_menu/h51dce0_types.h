#pragma once
#include "../auto/auto_support.h"

namespace game::h51dce0 {
#pragma pack(push, 1)
struct StringVector;
struct BriefingScreen;
struct Object_5;
struct Object_4;

struct StringVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StringVector) == 0x4);
struct BriefingScreen {
    u8 unknown_0[0xC4];
    String mission;
    s32 word0;
    s32 word1;
    s32 word2;
    String key;
    StringVector field_E0;
    u8 unknown_E4[0xC];
    StringVector field_F0;
};
static_assert(sizeof(BriefingScreen) == 0xF4);
struct Object_5 {
    u8 unknown_0[0x4];
    String field_4;
    u8 unknown_C[0x8];
    u32 field_14;
    u8 unknown_18[0xC];
    u32 field_24;
    u8 unknown_28[0x12C];
};
static_assert(sizeof(Object_5) == 0x154);
struct Object_4 {
    u8 unknown_0[0x60];
    s32 field_60;
    s32 field_64;
    s32 field_68;
    u8 unknown_6C[0x4C];
    Object_5 items_B8[1];
};
static_assert(sizeof(Object_4) == 0x20C);
#pragma pack(pop)
}
