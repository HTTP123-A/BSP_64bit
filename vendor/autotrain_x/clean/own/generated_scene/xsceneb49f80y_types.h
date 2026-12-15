// xsceneb49f80y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneb49f80y {
#pragma pack(push, 1)
struct LogicalIndexBuffer;
struct PhysicalIndexBuffer;
struct Object_3;
struct Object_4;
struct D3D9;
struct Object_5;
struct Object_7;
struct Object_8;
struct D3D9Renderer;

struct LogicalIndexBuffer {
    u8 unknown_0[0x8];
    Ref<PhysicalIndexBuffer> physicalIndexBuffer_8;
    u8 unknown_C[0x4];
    u32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(LogicalIndexBuffer) == 0x20);
struct PhysicalIndexBuffer {
    u32 table;
};
static_assert(sizeof(PhysicalIndexBuffer) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct D3D9 {
    s32 field_0;
};
static_assert(sizeof(D3D9) == 0x4);
struct Object_5 {
    Ref<Object_8> field_0;
    s32 field_4;
    D3D9 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct D3D9Renderer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9Renderer) == 0x4);
#pragma pack(pop)
}
