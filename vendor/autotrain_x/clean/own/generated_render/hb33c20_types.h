#pragma once
#include "../auto/auto_support.h"

namespace game::hb33c20 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct D3D9Renderer;
struct Object_6;

struct Object_1 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x6];
    Ref<Object_3> field_C;
    Ref<Object_4> field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(Object_1) == 0x24);
struct Object_2 {
    u64 field_0;
    u64 field_8;
    s32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct D3D9Renderer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9Renderer) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
#pragma pack(pop)
}
