// xrenderb24840_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb24840 {
#pragma pack(push, 1)
struct BSP;
struct Object_2;
struct D3D9Renderer;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct QueryPointerArray;
struct Object_10;

struct BSP {
    Ref<Object_4> model;
};
static_assert(sizeof(BSP) == 0x4);
struct Object_2 {
    u8 unknown_0[0x1774];
    BSP field_1774;
    s32 field_1778;
    s32 field_177C;
};
static_assert(sizeof(Object_2) == 0x1780);
struct D3D9Renderer {
    u8 items_0[16];
    u8 unknown_10[0x17A8];
    Ref<Object_8> field_17B8;
    Ref<BSP> bsp_17BC;
    u8 unknown_17C0[0x250];
    Ref<Object_7> field_1A10;
    u8 unknown_1A14[0x1A0];
    s32 field_1BB4;
    s32 field_1BB8;
};
static_assert(sizeof(D3D9Renderer) == 0x1BBC);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0xCC];
    s32 field_CC;
};
static_assert(sizeof(Object_5) == 0xD0);
struct Object_6 {
    u8 unknown_0[0xCC];
    s32 field_CC;
};
static_assert(sizeof(Object_6) == 0xD0);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct QueryPointerArray {
    Ref<Object_10> field_0;
    s32 field_4;
};
static_assert(sizeof(QueryPointerArray) == 0x8);
struct Object_10 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
#pragma pack(pop)
}
