// xrenderb21b40_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb21b40 {
#pragma pack(push, 1)
struct D3D9Renderer;
struct Object_2;
struct PhysicalVertexBuffer;
struct Object_4;
struct BSP;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Viewport;

struct D3D9Renderer {
    u8 unknown_0[0x504];
    u8 items_504[1];
    u8 unknown_505[0x126F];
    Ref<Object_10> field_1774;
    u8 unknown_1778[0x3C];
    Ref<Object_7> field_17B4;
    u8 unknown_17B8[0x4];
    s32 field_17BC;
    u8 unknown_17C0[0x144];
    Ref<Viewport> viewport_1904;
    u8 unknown_1908[0x108];
    Ref<Object_8> field_1A10;
    u8 unknown_1A14[0x198];
    s32 field_1BAC;
    u8 unknown_1BB0[0x14];
    s32 field_1BC4;
    u8 unknown_1BC8[0x1C2];
    u8 field_1D8A;
    u8 unknown_1D8B[0x5];
    s32 field_1D90;
};
static_assert(sizeof(D3D9Renderer) == 0x1D94);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct PhysicalVertexBuffer {
    u8 unknown_0[0x28];
    Ref<Object_4> field_28;
};
static_assert(sizeof(PhysicalVertexBuffer) == 0x2C);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct BSP {
    Ref<Object_6> model;
};
static_assert(sizeof(BSP) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u32 table;
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x15C];
    s32 field_15C;
};
static_assert(sizeof(Object_9) == 0x160);
struct Object_10 {
    u8 unknown_0[0x54];
    s32 field_54;
};
static_assert(sizeof(Object_10) == 0x58);
struct Viewport {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Viewport) == 0x4);
#pragma pack(pop)
}
