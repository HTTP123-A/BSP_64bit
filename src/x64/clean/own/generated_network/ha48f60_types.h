#pragma once
#include "../auto/auto_support.h"

namespace game::ha48f60 {
#pragma pack(push, 1)
struct Object_2;
struct XLiveVoice;
struct Object_3;
struct Object_4;

struct Object_2 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct XLiveVoice {
    u8 unknown_0[0x78];
    Ref<Object_4> field_78;
    u8 unknown_7C[0x8C];
    Object_2 field_108;
};
static_assert(sizeof(XLiveVoice) == 0x110);
struct Object_3 {
    u32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
#pragma pack(pop)
}
